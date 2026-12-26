"""Build a local probe image using the E84 stock startup, kernel and libffb."""
from pathlib import Path
import json
import sys

work = Path(__file__).resolve().parent
run = work.parent
repo = run.parent / 'bmw-cic-emulator'
sys.path.insert(0, str(repo / 'emulator/image'))
import ifsinfo
import mkifs

tree = run/'minimal-e84/tree'
spec = json.loads((tree/'spec.json').read_text())
serial = next(cmd for cmd in spec['script'] if cmd.get('path') == '/proc/boot/devc-sersci')
files = {
    'proc/boot/procnto-instr', 'proc/boot/.script', 'proc/boot/libc.so.2',
    'proc/boot/libc.so', 'proc/boot/devc-sersci', 'dev/console',
    'usr/lib/ldqnx.so.2', 'lib/libc.so.2', 'usr/lib/libffb.so.2', 'bin/ksh', 'bin/echo', 'bin/waitfor', 'bin/sloginfo', 'usr/bin/slogger',
    'sbin/io-display', 'usr/lib/libgf.so.1', 'usr/bin/layermanager',
    'lib/libsocket.so.2', 'usr/lib/libimg.so.1', 'lib/libecpp-ne.so.4', 'lib/libm.so.2', 'bin/cp',
}
spec['entries'] = [entry for entry in spec['entries'] if entry['type'] == 'dir'
                  or entry['path'] in files]
real_library = repo/'firmware/local/e84/carfs/ifs/libffb.so.2'
assert real_library.is_file()
spec['entries'] += [
    dict(type='file', path='lib/dll/devg-qsm501.so', src=str(work/'devg-qsm501.so'), mode=0o755, processed=True),
    dict(type='file', path='etc/layermanager.cfg', src=str(repo/'emulator/guest/boot/layermanager.cfg'), mode=0o644),
    dict(type='file', path='etc/system/config/display.conf', src=str(repo/'emulator/guest/drivers/display.conf'), mode=0o644),
    dict(type='file', path='etc/system/config/qsm501.conf', src=str(repo/'emulator/guest/drivers/qsm501.conf'), mode=0o644),
]
local = repo/'firmware/local/e84'
base = json.loads((repo/'emulator/image/base/cic.json').read_text())
spec['entries'] += [
    dict(type='symlink', path='usr/Hmi/data/ro', target='/mnt/EFS_RO/Hmi/data/ro', mode=0o777),
    dict(type='file', path='mnt/hbdata/hmi/res/ResDB.vehicle-argb8888-e84',
         src=str(run.parent/'prepared/hbdata/hmi/res/ResDB.vehicle-argb8888-e84'), mode=0o444),
]
for entry in base['files']:
    path, source = entry['path'], entry.get('src','')
    if not (path == 'usr/Hmi/bin/HmiMain' or source.startswith(('${CARFS}/hmi/lib/', '${CARFS}/hmi/otf/'))
            or path == 'proc/boot/libproject_qnxapp_collect_srvlayermanager_client.so'
            or path.startswith('mnt/EFS_RO/Hmi/data/ro/')):
        continue
    entry = dict(entry, type='file')
    entry['src'] = source.replace('${CARFS}', str(local/'carfs')).replace('@EFS@', str(local/'EFS_RO'))
    assert Path(entry['src']).is_file(),entry['src']
    if '.so' in path:
        entry['processed'] = True
    spec['entries'].append(entry)
spec['entries'].append(dict(type='file', path='proc/boot/e84-hmi-io-trace.so',
    src=str(work/'e84-hmi-io-trace.so'), mode=0o555, processed=True))
spec['entries'].append(dict(type='file', path='etc/e84-rw/System_Adjustment',
    src=str(work/'System_Adjustment'), mode=0o444))
for binary in ('fake-mtp-local', 'e84-serial-input'):
    spec['entries'].append(dict(type='file', path='proc/boot/'+binary,
        src=str(work/binary), mode=0o755, processed=True))
for config in ('mtp-start.txt', 'nm-input.txt'):
    spec['entries'].append(dict(type='file', path='etc/'+config, src=str(work/config), mode=0o444))
rw = local/'hmi-rw'
for file in sorted(rw.iterdir()):
    if file.is_file():
        spec['entries'].append(dict(type='file', path='etc/e84-rw/'+file.name, src=str(file), mode=0o444))
env = ['PATH=/proc/boot:/bin:/usr/bin', 'LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll:/usr/Hmi/otf', 'MALLOC_MMAP_NOZERO=1',
       'SYSNAME=nto', 'TERM=vt100']
stage = local/'installer-carfs'
for path in ('root/sbin/devf-generic', 'root/bin/mount', 'root/bin/mkdir', 'root/bin/mv',
             'root/bin/cat', 'root/bin/sync', 'root/usr/bin/rm', 'efs/opt/bin/cmp',
             'efs/opt/bin/chmod'):
    basename = Path(path).name
    dest = ('sbin/' if basename == 'devf-generic' else 'bin/') + basename
    spec['entries'].append(dict(type='file', path=dest, src=str(stage/path),mode=0o755,processed=True))
spec['entries'].append(dict(type='file',path='bin/rmdir',src=str(work/'rmdir'),mode=0o755))
package = {
    'e84_f1_core': work/'e84_f1_native_core',
    'dash.conf': tree/'dash.conf',
    'plugin.xml': tree/'plugin.xml',
    'PIM.manifest': local/'EFS_RO/Hmi/data/ro/Plugins/PIM/PIM.manifest',
    'e84-launch.ksh': work/'e84-launch.ksh',
    'e84-rollback.ksh': work/'e84-rollback.ksh',
}
for name, path in package.items():
    spec['entries'].append(dict(type='file',path='proc/boot/e84-stage/'+name,src=str(path),mode=0o755))
spec['entries'].append(dict(type='file',path='proc/boot/e84-campaign.ksh',
    src=str(work/'e84-campaign.ksh'),mode=0o755))
phase = sys.argv[1]
assert phase in ('seed','install','drive','crash','trip','rollback','verify')
instrument = dict(type='external', path='/bin/ksh',
    argv=['ksh', '/proc/boot/e84-campaign.ksh', phase], env=env, flags=['background'])
spec['script'] = [
    serial,
    dict(type='waitfor', path='/dev/ser1', checks=100),
    dict(type='reopen', path='/dev/ser1', checks=100),
    dict(type='display_msg', msg='E84-LM: starting E84 display and layermanager\r\n'),
    dict(type='external', path='/bin/ksh',
         argv=['ksh','-c','/usr/bin/slogger -s128 & '
               '/sbin/io-display -c /etc/system/config/display.conf -dvid=0x126f,did=0x0501; '
               '/bin/echo E84-LM io-display exit=$?; '
               '/usr/bin/layermanager -v 1 -c /etc/layermanager.cfg'], env=env, flags=['background']),
    dict(type='waitfor', path='/dev/layermanager', checks=170),
    dict(type='external', path='/proc/boot/fake-mtp-local',
         argv=['fake-mtp-local','-q','/etc/mtp-start.txt','-H','250','-i','/dev/shmem/e84-mtp-input'],
         env=env, flags=['background']),
    dict(type='external', path='/proc/boot/e84-serial-input',
         argv=['e84-serial-input'], env=env, flags=['background']),
    dict(type='waitfor', path='/dev/name/local/mtp00-in', checks=70),
    dict(type='waitfor', path='/dev/name/local/mtp00-out', checks=70),
    dict(type='external', path='/sbin/devf-generic',
         argv=['devf-generic','-i12','-s0x07000000,16m,0,16m,256k,2,1','-r'],env=env,flags=['background']),
    dict(type='waitfor', path='/mnt/logistics', checks=80),
    instrument,
    dict(type='external', path='/bin/ksh',
         argv=['ksh','-c','if [ -e /dev/layermanager ]; then /bin/echo E84-LM registered; '
               'else /bin/echo E84-LM not registered; exit 21; fi; '
               '/bin/cp /etc/e84-rw/* /dev/shmem/; '
               '/bin/echo E84-HMI invoking stock executable with MTP test channels; '
               '/usr/Hmi/bin/HmiMain -c=MTP,mtp00-out,mtp00-in -ro=/usr/Hmi/data/ro -rw=/dev/shmem '
               '-cp=/dev/shmem -mp=11 -p1=11 -z=2 -p5=9 & /bin/echo E84-HMI pid=$!; '
               'wait $!; /bin/echo E84-HMI exit=$?; /bin/sloginfo'], env=env),

]
image = mkifs.build(spec, str(tree), print)
header = ifsinfo.parse_startup_header(image)
payload = image[header['startup_size']:]
entry = next(e for e in ifsinfo.parse_imagefs(payload)[1] if e['path']=='usr/lib/libffb.so.2')
assert payload[entry['offset']:entry['offset']+entry['fsize']] == real_library.read_bytes()
stock = (run/'ipl-ram-traced/probe.ifs').read_bytes()
assert image[256:header['startup_size']-4] == stock[256:header['startup_size']-4]
(work/'guest.ifs').write_bytes(image)
