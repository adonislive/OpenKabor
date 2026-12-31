"""post_link_manifest.py -- the pipeline's only post-link step: apply TAKPv0.1's header manifest to the link's exe

  py -3 tools/post_link_manifest.py --in LINK.exe --out OUT.exe [--manifest MANIFEST.json]

The manifest (default: TAKPv0.1/TAKPv0.1_header_manifest_record.json) is only read. The tool never
opens an eqgame image: every byte it writes is the link's own (the header move) or computed from eqgame's build record,
and the only things it takes from the manifest's target are its md5 and size, to report against.

Entries, in the manifest's order; an entry this tool cannot check stops the run (nothing written):
  build_record   record FILE (next to the manifest): eqgame's build record
                 the TimeDateStamp, the PE header's offset and the Rich entries (product id, build, count) in eqgame's
                 order -- turned into bytes: the Rich block (DanS + the linker's XOR key, computed over the link's own DOS
                 header + stub with e_lfanew masked, + the entries, Rich + key) is written at 0x80; the link's PE
                 signature + file header + optional header + section table (0x18 + SizeOfOptionalHeader (must be 0xE0) +
                 0x28 x NumberOfSections bytes) move to the record's pe_header offset (old place zeroed, new place must
                 have been zero; everything between the Rich block and it must be zero), e_lfanew follows (counted with
                 the moved bytes); then the TimeDateStamp. Nothing the link already writes is rewritten, and no eqgame
                 bytes are read. (pe_header: the link's own gap after its Rich header is not fixed -- it moves
                 with the imports -- so the offset is a fact of the record.)
  Entries that would write stored header bytes are refused.
Then every "fields_expected_from_the_link" value is read from the result and reported (not a failure: most follow
placement), and the result's md5 / size are compared with the manifest's target.

Prints the manifest's byte count (bytes the manifest writes) and the header bytes moved (the link's own).
Exit 0 = applied and the result equals the target md5; 1 = applied, written, not the target; 2 = a check failed,
nothing written.
"""
import argparse
import hashlib
import json
import os
import struct
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
DEFAULT_MANIFEST = os.path.join(ROOT, "TAKPv0.1", "TAKPv0.1_header_manifest_record.json")   # eqgame's build record

# widths of the header fields the manifest lists under fields_expected_from_the_link
FIELD_WIDTH = {
    "Machine": 2, "NumberOfSections": 2, "Characteristics": 2, "MajorLinkerVersion": 1, "MinorLinkerVersion": 1,
    "SizeOfCode": 4, "SizeOfInitializedData": 4, "SizeOfUninitializedData": 4, "AddressOfEntryPoint": 4,
    "BaseOfCode": 4, "BaseOfData": 4, "ImageBase": 4, "SectionAlignment": 4, "FileAlignment": 4,
    "MajorOSVersion": 2, "MajorSubsystemVersion": 2, "SizeOfImage": 4, "SizeOfHeaders": 4, "CheckSum": 4,
    "Subsystem": 2, "DllCharacteristics": 2, "SizeOfStackReserve": 4, "SizeOfStackCommit": 4,
    "SizeOfHeapReserve": 4, "SizeOfHeapCommit": 4,
}


class ManifestError(Exception):
    pass


def md5(b):
    return hashlib.md5(bytes(b)).hexdigest()


def pe_layout(img):
    """(e_lfanew, NumberOfSections, SizeOfOptionalHeader, first section raw offset)"""
    e = struct.unpack_from("<I", img, 0x3C)[0]
    if img[e:e + 4] != b"PE\0\0":
        raise ManifestError("no PE signature at e_lfanew 0x%x" % e)
    n = struct.unpack_from("<H", img, e + 6)[0]
    opt = struct.unpack_from("<H", img, e + 0x14)[0]
    st = e + 0x18 + opt
    raws = []
    for i in range(n):
        size, ptr = struct.unpack_from("<II", img, st + i * 40 + 16)
        if size:
            raws.append(ptr)
    return e, n, opt, (min(raws) if raws else len(img))


def header_move(img, hi, eid):
    """Move the link's PE signature + file header + optional header + section table to hi (old place zeroed, new place
    must have been zero). Returns (length, old e_lfanew, number of sections). img is changed in place."""
    old, n, opt, first_raw = pe_layout(img)
    if opt != 0xE0:
        raise ManifestError("%s header_move: SizeOfOptionalHeader 0x%x, the manifest says 0xE0" % (eid, opt))
    length = 0x18 + opt + 0x28 * n
    if old < 0x80:
        raise ManifestError("%s header_move: the link's e_lfanew 0x%x is inside the DOS stub" % (eid, old))
    if hi + length > first_raw:
        raise ManifestError("%s header_move: 0x%x + 0x%x passes the first section's raw data 0x%x" % (eid, hi, length, first_raw))
    block = bytes(img[old:old + length])
    img[old:old + length] = b"\0" * length
    if any(img[hi:hi + length]):
        raise ManifestError("%s header_move: the link has non-zero bytes at the new place 0x%x..0x%x" % (eid, hi, hi + length))
    img[hi:hi + length] = block
    return length, old, n


def read_build_record(path):
    """build_record FILE: (timestamp, PE header offset, [(product id, build, count)] in the file's order). '#' starts a
    comment."""
    ts, pe, rich = None, None, []
    for no, ln in enumerate(open(path, encoding="utf-8"), 1):
        p = ln.split("#")[0].split()
        if not p:
            continue
        if p[0] == "timestamp" and len(p) == 2:
            ts = int(p[1], 0)
        elif p[0] == "pe_header" and len(p) == 2:
            pe = int(p[1], 0)
        elif p[0] == "rich" and len(p) == 4:
            rich.append(tuple(int(x, 0) for x in p[1:]))
        else:
            raise ManifestError("build record %s line %d: not 'timestamp N', 'pe_header N' or 'rich ID BUILD COUNT': %s"
                                % (path, no, ln.strip()))
    if ts is None or pe is None or not rich:
        raise ManifestError("build record %s: needs a timestamp, a pe_header and at least one rich line" % path)
    return ts, pe, rich


def rich_block(dos, entries):
    """The Rich block for 0x80.. from the DOS header + stub dos[0:0x80] and [(product id, build, count)]: the linker's
    XOR key (the Rich header algorithm, proven byte-exact against eqgame): the sum over the 0x80 header
    bytes, each rotated left by its index (e_lfanew masked), plus each comp id rotated left by its count, seeded with 0x80."""
    rol = lambda v, s: ((v << (s & 31)) | (v >> (32 - (s & 31)))) & 0xFFFFFFFF if s & 31 else v & 0xFFFFFFFF
    key = 0x80
    for i in range(0x80):
        key = (key + rol(0 if 0x3C <= i < 0x40 else dos[i], i)) & 0xFFFFFFFF
    ids = [((p << 16) | b, c) for p, b, c in entries]
    for cid, c in ids:
        key = (key + rol(cid, c)) & 0xFFFFFFFF
    out = struct.pack("<IIII", 0x536E6144 ^ key, key, key, key)   # "DanS" + 3 zero pads, each XOR key
    for cid, c in ids:
        out += struct.pack("<II", cid ^ key, c ^ key)
    return out + b"Rich" + struct.pack("<I", key), key


def apply_manifest(img, m, base=""):
    """Return (result, notes, written_bytes, moved_bytes). Raise ManifestError on any failed check."""
    img = bytearray(img)
    notes = []
    written = moved = 0
    for e in m.get("entries", []):
        kind, eid = e.get("kind"), e.get("id")
        if kind == "build_record":   # eqgame's build record -> computed bytes
            path = os.path.join(base, e["record"])
            ts, new, entries = read_build_record(path)
            block, key = rich_block(img, entries)
            if new < 0x80 + len(block):
                raise ManifestError("%s: the record's pe_header 0x%x is inside the Rich block 0x80..0x%x" % (eid, new, 0x80 + len(block)))
            length, old, n = header_move(img, new, eid)
            struct.pack_into("<I", img, 0x3C, new)
            moved += length + 4
            img[0x80:0x80 + len(block)] = block
            if any(img[0x80 + len(block):new]):
                raise ManifestError("%s: the gap 0x%x..0x%x after the Rich block is not zero" % (eid, 0x80 + len(block), new))
            struct.pack_into("<I", img, new + 8, ts)
            written += len(block) + 4
            notes.append("%s build record %s: %d Rich entries -> %d-byte block at 0x80..0x%x (key 0x%08x, computed); "
                         "the link's PE header + %d section headers (0x%x B) moved 0x%x -> 0x%x (the record's pe_header), "
                         "e_lfanew -> 0x%x; TimeDateStamp 0x%08x at 0x%x" % (eid, os.path.basename(path), len(entries),
                         len(block), 0x80 + len(block), key, n, length, old, new, new, ts, new + 8))
        else:
            raise ManifestError("%s: kind %r -- not an entry this tool can apply and check" % (eid, kind))
    return bytes(img), notes, written, moved


def expected_fields(img, m):
    rows = []
    for f in m.get("fields_expected_from_the_link", []):
        o, name, val = int(f["file_offset"], 16), f["field"], f["value"]
        if val.startswith("rva "):
            p = val.split()
            want = (int(p[1], 16), int(p[3], 16))
            got = struct.unpack_from("<II", img, o)
            rows.append((name, val, "rva 0x%x size 0x%x" % got, got == want))
        elif name in FIELD_WIDTH:
            w = FIELD_WIDTH[name]
            got = int.from_bytes(img[o:o + w], "little")
            rows.append((name, val, "0x%x" % got, got == int(val, 16)))
        else:
            rows.append((name, val, "not read (unknown width)", None))
    return rows


def main():
    ap = argparse.ArgumentParser(description="Apply TAKPv0.1's header manifest to the link's exe (the only post-link step).")
    ap.add_argument("--in", dest="inp", required=True, help="the link's exe (not changed)")
    ap.add_argument("--out", required=True, help="the result")
    ap.add_argument("--manifest", default=DEFAULT_MANIFEST)
    a = ap.parse_args()
    if os.path.abspath(a.inp).lower() == os.path.abspath(a.out).lower():
        print("FAIL: --out is the input (the link's exe is never changed)")
        return 2
    with open(a.manifest, "rb") as fh:
        raw = fh.read()
    m = json.loads(raw.decode("utf-8"))
    with open(a.inp, "rb") as fh:
        img = fh.read()
    print("manifest  %s  (md5 %s)" % (a.manifest, md5(raw)))
    print("link exe  %s  %d B md5 %s" % (a.inp, len(img), md5(img)))
    try:
        out, notes, written, moved = apply_manifest(img, m, os.path.dirname(os.path.abspath(a.manifest)))
    except ManifestError as ex:
        print("FAIL: %s (nothing written)" % ex)
        return 2
    for n in notes:
        print("  " + n)
    rows = expected_fields(out, m)
    same = sum(1 for r in rows if r[3])
    print("fields the manifest expects from the link: %d of %d equal" % (same, len(rows)))
    for name, want, got, ok in rows:
        if not ok:
            print("  %-24s expected %-28s ours %s" % (name, want, got))
    tmp = a.out + ".tmp"
    with open(tmp, "wb") as fh:
        fh.write(out)
    os.replace(tmp, a.out)
    tgt = m.get("target", {})
    ok = md5(out) == tgt.get("md5")
    print("MANIFEST BYTES: %d written by the manifest; %d header bytes moved (the link's own)" % (written, moved))
    print("result    %s  %d B md5 %s | target %s %s B md5 %s | identical: %s"
          % (a.out, len(out), md5(out), tgt.get("name"), tgt.get("size"), tgt.get("md5"), ok))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
