"""Convert one V4 s01 folder to the test_sport_inputs stdin format."""
import csv
import sys
from pathlib import Path

events = []
for source in ('CPXY_OPT', 'CFW_DATA', 'NDR'):
    with (Path(sys.argv[1]) / f's01_{source}.CSV').open() as stream:
        for row in csv.DictReader(stream):
            ms = int(row['ms'])
            if row.get('fkt') == '0x228' and row['valid'] == '1':
                events.append((ms, 'G', int.from_bytes(bytes.fromhex(row['raw_hex']), 'little')))
            if row.get('id') == '231':
                events.append((ms, 'S', row['u32be']))
            if row.get('chan') == 'wheel':
                events.append((ms, 'W', row['raw_hex']))
for ms, kind, value in sorted(events):
    print(kind, ms, value)
