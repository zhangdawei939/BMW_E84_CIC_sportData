"""Load the owned E84 stock startup and IFS into an offline SH7785 VM."""
import hashlib
import json
import os
import pathlib
import subprocess
import socket
import sys
import time

work = pathlib.Path(__file__).resolve().parent
workspace = work.parent.parent
repo = workspace / 'bmw-cic-emulator'
sys.path.insert(0, str(repo / 'emulator/image'))
import ifsinfo

source = workspace / 'baseline/CICDUMP/flash/fs0p2.img'
original = source.read_bytes()
assert hashlib.sha256(original).hexdigest() == '3670a7b2bb05980ee8c1cdaf3c6deba73136b1008a274e08dd0e5a1d0bf08954'
header = ifsinfo.parse_startup_header(original)
assert header['signature'] == 0x00ff7eeb and header['machine'] == 42
image = ifsinfo.make_uncompressed(original, header)
assert image[header['header_size']:header['startup_size']-4] == original[header['header_size']:header['startup_size']-4]
fixture = os.environ.get('E84_PREPARED_IMAGE')
if fixture:
    work = pathlib.Path(fixture).resolve().parent
config = {
    'image_paddr': hex(header['image_paddr']),
    'startup_vaddr': hex(header['startup_vaddr']),
    'image_bytes': len(image),
    'image_sha256': hashlib.sha256(image).hexdigest(),
}
if 'E84_PREPARED_IMAGE' in os.environ:
    image = pathlib.Path(os.environ['E84_PREPARED_IMAGE']).read_bytes()
    config['image_bytes'] = len(image)
    config['image_sha256'] = hashlib.sha256(image).hexdigest()
image_path = work / 'stock-boot.ifs'
if 'E84_PREPARED_IMAGE' in os.environ:
    image_path = pathlib.Path(os.environ['E84_PREPARED_IMAGE'])
else:
    image_path.write_bytes(image)
key_socket = '/tmp/e84-idrive-' + work.name.rsplit('.',1)[-1] + '.sock'
sys.path.insert(0,str(repo/'emulator'))
from cic.keys import SerialSink
cmd = [
    str(work/'qemu-system-sh4-cfi'),
    '-M', 'r2d', '-cpu', 'sh7785', '-display', 'none', '-monitor', 'none',
    '-nic', 'none', '-no-reboot', '-S', '-qmp', 'stdio',
    '-serial', f'unix:{key_socket},server=on,wait=off', '-serial', f'file:{work / "scif1.log"}',
    '-device', f'loader,file={image_path},addr={config["image_paddr"]},force-raw=on',
    '-device', f'loader,addr={config["startup_vaddr"]},cpu-num=0',
    '-d', 'guest_errors,unimp', '-D', str(work / 'qemu.log'),
]
backing = pathlib.Path(os.environ['E84_NV_FILE']).resolve()
assert backing.parent == work and backing.suffix == '.qcow2'
cmd += ['-drive', f'if=pflash,index=1,format=qcow2,file={backing}']
phase = os.environ['E84_CAMPAIGN_PHASE']
(work / 'invocation.json').write_text(json.dumps({'image':config,'argv':cmd}, indent=2))
env = os.environ.copy()
env['LD_LIBRARY_PATH'] = str(workspace / 'deps/root/usr/lib/x86_64-linux-gnu')
with (work / 'qemu-stderr.log').open('w') as stderr, (work / 'qmp-log.jsonl').open('w') as log:
    p = subprocess.Popen(cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=stderr, text=True, env=env)
    def receive():
        line = p.stdout.readline()
        if not line:
            raise EOFError(f'Emulator exited with {p.poll()}')
        log.write(line)
        log.flush()
        return json.loads(line)
    def execute(command, arguments=None):
        row = {'execute': command}
        if arguments: row['arguments'] = arguments
        p.stdin.write(json.dumps(row) + '\n')
        p.stdin.flush()
        while 'event' in (response := receive()):
            continue
        return response
    try:
        receive()
        execute('qmp_capabilities')
        print('start',execute('human-monitor-command', {'command-line':'info registers'}), flush=True)
        execute('cont')
        with socket.socket(socket.AF_UNIX, socket.SOCK_STREAM) as keys:
            keys.connect(key_socket)
            send = SerialSink(keys.sendall)
            start = time.monotonic()
            def wait_serial(marker, previous=0):
                until = time.monotonic() + 12
                while time.monotonic() < until and p.poll() is None:
                    serial = (work/'scif1.log').read_bytes()
                    offset = serial.find(marker.encode(), previous)
                    if offset >= 0:
                        return offset + len(marker)
                    time.sleep(0.03)
                raise TimeoutError(f'No serial marker: {marker}')

            def capture(name):
                response = execute('screendump', {'filename':str(work/(name+'.ppm'))})
                assert 'return' in response, response
                print(round(time.monotonic()-start, 2), name, response, flush=True)

            if phase == 'drive':
                wait_serial('MTP:Channel connect succeeded')
                time.sleep(8.5)
                send(0x3f, True)
                start_marker = wait_serial('E84-VFB visible cid=341')
                time.sleep(0.18)
                capture('dashboard')
                send('OPTION', True)
                time.sleep(0.12)
                send('OPTION', False)
                mark = wait_serial('host_code=9 event=10', start_marker)
                time.sleep(0.22)
                capture('after-option')
                send('push', True)
                time.sleep(0.12)
                send('push', False)
                mark = wait_serial('host_code=5 event=7', mark)
                time.sleep(0.13)
                send('left', True)
                time.sleep(0.12)
                send('left', False)
                mark = wait_serial('host_code=4 event=3', mark)
                time.sleep(0.15)
                capture('before-rotate')
                send('rot', True)
                mark = wait_serial('host_code=6 event=5', mark)
                time.sleep(0.23)
                capture('after-rotate')
                send(0x30, True)
                mark = wait_serial('E84-VFB yield cid=256 rc=0', mark)
                time.sleep(0.22)
                capture('pdc-yield')
                send('rot', True)
                mark = wait_serial('MTP info inject: rot 1', mark)
                time.sleep(0.40)
                capture('pdc-stock-rotate')
                send(0x30, False)
                mark = wait_serial('E84-VFB visible cid=341', mark)
                time.sleep(0.22)
                capture('resume')
                wait_serial('E84-GUEST native instrument exit=0', mark)
                time.sleep(0.24)
                capture('stock-after-exit')
            wait_serial('E84-CAMPAIGN DONE ' + phase)
            capture('campaign-' + phase)
        execute('quit')
    except (BrokenPipeError, EOFError) as e:
        print(e, flush=True)
    finally:
        if p.poll() is None:
            p.terminate()
        print('QEMU exit',p.wait(timeout=5), flush=True)
