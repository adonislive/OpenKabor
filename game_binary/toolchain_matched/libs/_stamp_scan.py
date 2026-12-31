"""One-off: tally @comp.id build stamps across members of a COFF .lib archive.
Usage: py -3 _stamp_scan.py <lib> [<lib> ...]
Authority = the archive bytes. build = (@comp.id symbol Value) & 0xFFFF.
"""
import sys, struct
from collections import Counter

def scan(path):
    data = open(path, 'rb').read()
    if data[:8] != b'!<arch>\n':
        return path, None, 'not an ar archive'
    builds = Counter()
    members = 0
    pos = 8
    n = len(data)
    while pos + 60 <= n:
        name = data[pos:pos+16].rstrip()
        size_field = data[pos+48:pos+58].decode('latin1').strip()
        try:
            size = int(size_field)
        except ValueError:
            break
        body = pos + 60
        member = data[body:body+size]
        pos = body + size
        if size % 2 == 1:
            pos += 1
        if name in (b'/', b'//', b'/0'):
            continue
        if len(member) < 20:
            continue
        machine = struct.unpack_from('<H', member, 0)[0]
        if machine not in (0x14c, 0x0):
            continue
        nsyms = struct.unpack_from('<I', member, 12)[0]
        symptr = struct.unpack_from('<I', member, 8)[0]
        if symptr == 0 or nsyms == 0 or symptr + nsyms*18 > len(member):
            continue
        members += 1
        i = 0
        found = False
        while i < nsyms:
            off = symptr + i*18
            rec = member[off:off+18]
            if len(rec) < 18:
                break
            shortname = rec[:8]
            value = struct.unpack_from('<I', rec, 8)[0]
            naux = rec[17]
            if shortname == b'@comp.id':
                builds[value & 0xFFFF] += 1
                found = True
            i += 1 + naux
        if not found:
            builds['no_comp_id'] += 1
    return path, builds, members

for p in sys.argv[1:]:
    path, builds, members = scan(p)
    print('=' * 70)
    print(path)
    if builds is None:
        print('  ', members)
        continue
    print(f'  members with symtab: {members}')
    for b, c in sorted(builds.items(), key=lambda kv: (isinstance(kv[0], str), kv[0])):
        label = b if isinstance(b, str) else f'build {b}'
        print(f'    {label:>16} : {c}')
