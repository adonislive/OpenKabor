"""apply_layer.py -- apply the four-output build's edit layers.

A layer is a JSON manifest in this folder's TAKPv*/ (TAKPv1.0_layer.json, TAKPv2.0_layer.json,
TAKPv2.1_layer.json). It names the md5 of the file it applies to (base) and of the file it produces
(result), and lists entries of three kinds:
  patch        the bytes at file_offset must equal from_hex; they are replaced by to_hex
  replace      the bytes from file_offset to the end must have old_length / old_md5; they are replaced
               by data_file (in the layer's folder), whose md5 must be data_md5
  append_copy  append the output's own range copy_from_output plus then_zeros zero bytes; the
               appended bytes must have md5
  build_rsrc   the bytes from file_offset to
               the end must have old_length / old_md5; they are replaced by a .rsrc section BUILT from
               source: rc_exe (the matched RC.EXE) compiles rc_file (in the layer's folder, with its
               .ico) into a .res, and the resources are laid out the way TAKP's resource editor laid
               out TAKPv2.0's section (layout_rsrc_takp below); the section must have new_length /
               new_md5
Every check is enforced; nothing is written unless the result's md5 equals the layer's result md5.

  py -3 tools/apply_layer.py check
      TAKPv0.1/eqgame.exe -> each layer in turn; each step compared byte for byte with that
      folder's eqgame.exe. Writes nothing.
  py -3 tools/apply_layer.py apply --base FILE --layer LAYER.json --out FILE
  py -3 tools/apply_layer.py chain --start FILE --layers L1.json L2.json ... [--outdir DIR]

Exit code 0 = every step matched; 1 = a check failed (nothing written for that step).
"""
import argparse
import hashlib
import json
import os
import shutil
import struct
import sys
import tempfile

sys.dont_write_bytecode = True   # no tools/__pycache__ when run directly, not through build.py
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from util import run_subprocess  # noqa: E402  (CREATE_NO_WINDOW wrapper, project rule)

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
EDITIONS = ROOT   # the TAKPv*/ folders are in this folder
CHAIN = ["TAKPv1.0", "TAKPv2.0", "TAKPv2.1"]


class LayerError(Exception):
    pass


def md5(b):
    return hashlib.md5(bytes(b)).hexdigest()


def _res_id(b, o):
    """A .res type / name field at o: (ordinal or string, offset after it)."""
    if struct.unpack_from("<H", b, o)[0] == 0xFFFF:
        return struct.unpack_from("<H", b, o + 2)[0], o + 4
    e = o
    while struct.unpack_from("<H", b, e)[0] != 0:
        e += 2
    return b[o:e].decode("utf-16-le"), e + 2


def read_res(path):
    """The resources in a .res file, in file order: [(type, name, language, data)]."""
    with open(path, "rb") as f:
        r = f.read()
    out = []
    pos = 0
    while pos < len(r):
        dsz, hsz = struct.unpack_from("<II", r, pos)
        t, q = _res_id(r, pos + 8)
        n, q = _res_id(r, q)
        q = (q + 3) & ~3
        _data_version, _memory_flags, lang = struct.unpack_from("<IHH", r, q)
        if dsz:
            out.append((t, n, lang, r[pos + hsz:pos + hsz + dsz]))
        pos = (pos + hsz + dsz + 3) & ~3
    return out


def layout_rsrc_takp(resources, section_rva, file_alignment):
    """Lay resources out the way TAKP's resource editor laid out TAKPv2.0's .rsrc (measured
    on TAKPv2.0's eqgame.exe): every directory header zero (characteristics, time,
    version); the root table, then each type's table, then one language table per (type, name), then
    the data entries -- all breadth first, in ascending type / name / language order; the data starts
    right after the last data entry (no extra alignment), in the same order, each block zero-padded to
    4 bytes except the last; VirtualSize = the end of the last block; the section zero-padded to the
    file alignment. (VC6's cvtres instead starts the data 16-aligned and pads blocks to 8; EVIDENCE #3.)
    Returns (section bytes, VirtualSize)."""
    tree = {}
    for t, n, lang, data in resources:
        if not isinstance(t, int) or not isinstance(n, int):
            raise LayerError("build_rsrc: named resource %r / %r; only numeric ids are laid out" % (t, n))
        tree.setdefault(t, {}).setdefault(n, {})[lang] = data
    types = sorted(tree)

    def dir_size(count):
        return 16 + 8 * count

    off = dir_size(len(types))
    type_off = {}
    for t in types:
        type_off[t] = off
        off += dir_size(len(tree[t]))
    lang_off = {}
    for t in types:
        for n in sorted(tree[t]):
            lang_off[(t, n)] = off
            off += dir_size(len(tree[t][n]))
    leaves = [(t, n, l) for t in types for n in sorted(tree[t]) for l in sorted(tree[t][n])]
    entry_off = {}
    for k in leaves:
        entry_off[k] = off
        off += 16
    data_off = {}
    for i, k in enumerate(leaves):
        data_off[k] = off
        off += len(tree[k[0]][k[1]][k[2]])
        if i != len(leaves) - 1:
            off = (off + 3) & ~3
    vsize = off
    s = bytearray((vsize + file_alignment - 1) // file_alignment * file_alignment)

    def put_dir(o, items):
        struct.pack_into("<IIHHHH", s, o, 0, 0, 0, 0, 0, len(items))
        for j, (ident, target) in enumerate(items):
            struct.pack_into("<II", s, o + 16 + 8 * j, ident, target)

    put_dir(0, [(t, 0x80000000 | type_off[t]) for t in types])
    for t in types:
        put_dir(type_off[t], [(n, 0x80000000 | lang_off[(t, n)]) for n in sorted(tree[t])])
        for n in sorted(tree[t]):
            put_dir(lang_off[(t, n)], [(l, entry_off[(t, n, l)]) for l in sorted(tree[t][n])])
    for k in leaves:
        data = tree[k[0]][k[1]][k[2]]
        struct.pack_into("<IIII", s, entry_off[k], section_rva + data_off[k], len(data), 0, 0)
        s[data_off[k]:data_off[k] + len(data)] = data
    return bytes(s), vsize


def build_rsrc(img, e, folder):
    """build_rsrc entry: compile e['rc_file'] (in folder) with e['rc_exe'] and lay the resources out
    with layout_rsrc_takp at the base image's .rsrc RVA and file alignment. Returns (bytes, VirtualSize)."""
    pe = struct.unpack_from("<I", img, 0x3c)[0]
    nsec = struct.unpack_from("<H", img, pe + 6)[0]
    optsz = struct.unpack_from("<H", img, pe + 20)[0]
    falign = struct.unpack_from("<I", img, pe + 24 + 36)[0]
    rva = praw = None
    for i in range(nsec):
        so = pe + 24 + optsz + 40 * i
        if bytes(img[so:so + 8]).rstrip(b"\0") == b".rsrc":
            rva = struct.unpack_from("<I", img, so + 12)[0]
            praw = struct.unpack_from("<I", img, so + 20)[0]
    if rva is None:
        raise LayerError("%s: the base has no .rsrc section" % e["id"])
    if praw != int(e["file_offset"], 16):
        raise LayerError("%s: .rsrc starts at 0x%x in the base, not at the layer's %s" % (e["id"], praw, e["file_offset"]))
    rc_exe = os.path.normpath(os.path.join(folder, *e["rc_exe"].split("/")))   # relative to the layer's own folder
    tmp = tempfile.mkdtemp(prefix="apply_layer_rc_")
    try:
        res = os.path.join(tmp, "layer.res")
        p = run_subprocess([rc_exe] + e.get("rc_args", ["/l", "0x409"]) + ["/fo", res, e["rc_file"]],
                           cwd=folder, capture_output=True, text=True)
        if p.returncode != 0 or not os.path.exists(res):
            raise LayerError("%s: RC.EXE failed (exit %d): %s"
                             % (e["id"], p.returncode, (p.stdout + p.stderr).strip()[-400:]))
        return layout_rsrc_takp(read_res(res), rva, falign)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def apply_layer(img, layer_path):
    """Return (result bytes, layer dict). Raise LayerError on any failed check."""
    with open(layer_path) as f:
        m = json.load(f)
    folder = os.path.dirname(os.path.abspath(layer_path))
    img = bytearray(img)
    if md5(img) != m["base"]["md5"]:
        raise LayerError("base md5 %s is not the layer's base %s (%s)"
                         % (md5(img), m["base"]["md5"], m["base"]["name"]))
    for e in m["entries"]:
        kind = e["kind"]
        if kind == "patch":
            o = int(e["file_offset"], 16)
            f_ = bytes.fromhex(e["from_hex"])
            t_ = bytes.fromhex(e["to_hex"])
            if len(f_) != len(t_):
                raise LayerError("%s: from / to lengths differ" % e["id"])
            if bytes(img[o:o + len(f_)]) != f_:
                raise LayerError("%s: bytes at %s are not the layer's from-bytes" % (e["id"], e["file_offset"]))
            img[o:o + len(t_)] = t_
        elif kind == "replace":
            o = int(e["file_offset"], 16)
            if len(img) - o != e["old_length"] or md5(img[o:]) != e["old_md5"]:
                raise LayerError("%s: the range from %s to the end is not the layer's old range" % (e["id"], e["file_offset"]))
            with open(os.path.join(folder, e["data_file"]), "rb") as f:
                data = f.read()
            if md5(data) != e["data_md5"]:
                raise LayerError("%s: %s md5 %s is not %s" % (e["id"], e["data_file"], md5(data), e["data_md5"]))
            img = img[:o] + data
        elif kind == "build_rsrc":
            o = int(e["file_offset"], 16)
            if len(img) - o != e["old_length"] or md5(img[o:]) != e["old_md5"]:
                raise LayerError("%s: the range from %s to the end is not the layer's old range" % (e["id"], e["file_offset"]))
            data, vsize = build_rsrc(img, e, folder)
            if len(data) != e["new_length"] or md5(data) != e["new_md5"]:
                raise LayerError("%s: the built .rsrc (%d B, VirtualSize 0x%x, md5 %s) is not the layer's (%d B, md5 %s)"
                                 % (e["id"], len(data), vsize, md5(data), e["new_length"], e["new_md5"]))
            img = img[:o] + data
        elif kind == "append_copy":
            a, b = [int(x, 16) for x in e["copy_from_output"].split("..")]
            add = bytes(img[a:b]) + b"\0" * e["then_zeros"]
            if len(add) != e["length"] or md5(add) != e["md5"]:
                raise LayerError("%s: the appended bytes do not match the layer" % e["id"])
            img += add
        else:
            raise LayerError("%s: unknown kind %r" % (e.get("id"), kind))
    if md5(img) != m["result"]["md5"]:
        raise LayerError("result md5 %s is not the layer's result %s (%s)"
                         % (md5(img), m["result"]["md5"], m["result"]["name"]))
    return bytes(img), m


def write_atomic(path, data):
    tmp = path + ".tmp"
    with open(tmp, "wb") as f:
        f.write(data)
    os.replace(tmp, path)


def cmd_check(_args):
    start = os.path.join(EDITIONS, "TAKPv0.1", "eqgame.exe")
    with open(start, "rb") as f:
        img = f.read()
    print("start  TAKPv0.1/eqgame.exe  md5 %s  size %d" % (md5(img), len(img)))
    ok = True
    for ed in CHAIN:
        layer = os.path.join(EDITIONS, ed, ed + "_layer.json")
        try:
            img, m = apply_layer(img, layer)
        except LayerError as ex:
            print("FAIL   %s: %s" % (ed, ex))
            return 1
        with open(os.path.join(EDITIONS, ed, "eqgame.exe"), "rb") as f:
            ref = f.read()
        same = img == ref
        ok &= same
        print("%s %-8s md5 %s  size %d  byte-identical to %s/eqgame.exe: %s"
              % ("OK    " if same else "FAIL  ", ed, md5(img), len(img), ed, same))
    print("CHECK %s" % ("PASS: all three layers reproduce their editions" if ok else "FAIL"))
    return 0 if ok else 1


def cmd_apply(args):
    with open(args.base, "rb") as f:
        img = f.read()
    try:
        out, m = apply_layer(img, args.layer)
    except LayerError as ex:
        print("FAIL: %s (nothing written)" % ex)
        return 1
    write_atomic(args.out, out)
    print("OK: %s -> %s  md5 %s  size %d" % (m["layer"], args.out, md5(out), len(out)))
    return 0


def cmd_chain(args):
    with open(args.start, "rb") as f:
        img = f.read()
    print("start  %s  md5 %s" % (args.start, md5(img)))
    for layer in args.layers:
        try:
            img, m = apply_layer(img, layer)
        except LayerError as ex:
            print("FAIL   %s: %s (nothing written for this step)" % (layer, ex))
            return 1
        line = "OK     %-26s md5 %s  size %d" % (m["layer"], md5(img), len(img))
        if args.outdir:
            name = m["result"]["name"].split(" ")[0] + "_eqgame.exe"
            path = os.path.join(args.outdir, name)
            write_atomic(path, img)
            line += "  -> %s" % path
        print(line)
    return 0


def main():
    ap = argparse.ArgumentParser(description="Apply the four-output build's edit layers.")
    sub = ap.add_subparsers(dest="cmd")
    sub.add_parser("check", help="TAKPv0.1 -> each layer, compared with each edition folder's eqgame.exe")
    a = sub.add_parser("apply", help="apply one layer")
    a.add_argument("--base", required=True)
    a.add_argument("--layer", required=True)
    a.add_argument("--out", required=True)
    c = sub.add_parser("chain", help="apply several layers in turn")
    c.add_argument("--start", required=True)
    c.add_argument("--layers", nargs="+", required=True)
    c.add_argument("--outdir")
    args = ap.parse_args()
    if args.cmd == "check":
        return cmd_check(args)
    if args.cmd == "apply":
        return cmd_apply(args)
    if args.cmd == "chain":
        return cmd_chain(args)
    ap.print_help()
    return 1


if __name__ == "__main__":
    sys.exit(main())
