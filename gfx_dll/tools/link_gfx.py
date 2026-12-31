"""link_gfx.py -- links the solved functions into a DLL, each piece at its address, and compares them with the target in place.

  py -3 link_gfx.py [-v]       compile what changed, link, compare; -v lists every piece, else one line per file

One function per file (src/functions/<group>/0xADDR_name.c / .cpp), plus the <group>_data.cpp files, plus library sources kept
whole (zlib/*.c) and the one .asm file (quick_verify_gfx.py ASM_FILES): of those every function that names_confirmed.csv gives an address is checked on its own and placed; the others
are not in the DLL and are left out, as the original linker did. Whatever is not
written yet is filler: int3 in code, zeros in data, never bytes of the DLL. The filler has the size of what it stands for and
carries the names our objects refer to at their real addresses, so a solved function must come out at its own address with
every call and data address in it equal to the DLL's.

How a piece gets its place: the checker follows each function to all the compiler made with it and so knows the address of
every section. In a copy of the object (build/link/) the sections are renamed to .text$<address>, .rdata$<address>,
.data$<address>; the linker sorts by that name. Their contents are not touched. Copies of a small inline function that the
DLL took from another file are left out of the copy, with their exception tables and clean-up code, and the name goes to the
one kept. A zero-filled `static` variable that several of our files have at one address was one file's own in the original: it
gets a public name in the copies and is treated the same way. So is a second function with the same code that the linker folded into
the first: names_confirmed.csv has to give the address both names. Data files name their own sections
(#pragma bss_seg(".datz$10a4fed4")), as in eqgame's build.

  OK     all pieces of the file, with their relocation entries, equal the DLL's at their addresses
  DIFF   they do not
Only functions the checker passes are linked; the others are listed. This proves the files listed OK, not the DLL.
"""
import bisect
import glob
import os
import re
import struct
import subprocess
import sys

sys.dont_write_bytecode = True  # no __pycache__ folder next to these tools
import quick_verify_gfx as g

BUILD = os.path.join(g.ROOT, "build")
OBJ, LNK = os.path.join(BUILD, "obj"), os.path.join(BUILD, "link")
TEXT_F, RDATA_F, DATA_F, BSS_F = 0x60000020, 0x40000040, 0xC0000040, 0xC0000080
ALIGN1, REMOVE, INFO, COMDAT = 0x00100000, 0x800, 0x200, 0x1000


def write_obj(path, sections, absolute=(), alias=()):
    """sections: (name, flags, bytes or size, [(symbol, offset)]); absolute: [(symbol, value)]; alias: [(name, stands for)]"""
    strs, body, heads, syms = bytearray(), bytearray(), [], []

    def name8(n, section=False):
        raw = n.encode("latin1")
        if len(raw) <= 8:
            return raw.ljust(8, b"\0")
        at = 4 + len(strs)
        strs.extend(raw + b"\0")
        return (b"/%d" % at).ljust(8, b"\0") if section else struct.pack("<II", 0, at)

    base = 20 + 40 * len(sections)
    for i, (nm, fl, data, names) in enumerate(sections, 1):
        bss = isinstance(data, int)
        size = data if bss else len(data)
        heads.append(name8(nm, True) + struct.pack("<IIIIIIHHI", 0, 0, size, 0 if bss or not size else base + len(body),
                                                   0, 0, 0, 0, fl | ALIGN1))
        if not bss:
            body.extend(data)
        for s, off in names:
            syms.append(name8(s) + struct.pack("<IhHBB", off, i, 0x20 if fl & 0x20 else 0, 2, 0))
    for s, v in absolute:
        syms.append(name8(s) + struct.pack("<IhHBB", v, -1, 0, 2, 0))
    for s, to in alias:     # a weak external: the name s stands for the name to
        syms.append(name8(to) + struct.pack("<IhHBB", 0, 0, 0, 2, 0))
        syms.append(name8(s) + struct.pack("<IhHBB", 0, 0, 0, 105, 1))
        syms.append(struct.pack("<II", len(syms) - 2, 3) + b"\0" * 10)
    with open(path, "wb") as f:
        f.write(struct.pack("<HHIIIHH", 0x14C, len(sections), 0, base + len(body), len(syms), 0, 0))
        f.write(b"".join(heads) + body + b"".join(syms) + struct.pack("<I", 4 + len(strs)) + strs)


def place_obj(src, dst, names, drop, undefine, gone, public):
    """Copy an object: section i gets names[i]; the sections in drop are left out of the link; the symbols in undefine
    (symbol index) become outside names, those in gone, which nothing kept refers to, become unused constants; those in
    public, which were static, can be seen by other objects."""
    b = bytearray(open(src, "rb").read())
    ns, _, st, nsym, osz = struct.unpack_from("<HIIIH", b, 2)
    strs = st + 18 * nsym
    del b[strs + struct.unpack_from("<I", b, strs)[0]:]
    for i in range(ns):
        q = 20 + osz + 40 * i
        if i in names:
            b[q:q + 8] = (b"/%d" % (len(b) - strs)).ljust(8, b"\0")
            b += names[i].encode() + b"\0"
        elif i in drop:
            struct.pack_into("<I", b, q + 36, (struct.unpack_from("<I", b, q + 36)[0] | REMOVE) & ~COMDAT)
    for k in public:
        b[st + 18 * k + 16] = 2
    for k in undefine:
        struct.pack_into("<IhHB", b, st + 18 * k + 8, 0, 0, 0x20, 2)
    for k in gone:
        struct.pack_into("<IhHB", b, st + 18 * k + 8, 0, -1, 0, 3)
    struct.pack_into("<I", b, strs, len(b) - strs)
    with open(dst, "wb") as f:
        f.write(b)


def belongs(o):
    """{section: the function's section it belongs to}: exception tables and clean-up code, which the compiler marks as tied to
    their function (COMDAT selection 5) and the linker keeps or leaves out with it"""
    st, up = struct.unpack_from("<I", o.b, 8)[0], {}
    for k, (nm, val, s, typ, cls) in o.sym.items():
        q = st + 18 * k
        if cls == 3 and s > 0 and nm == o.names[s - 1] and o.b[q + 17] and o.b[q + 18 + 14] == 5:
            up[s - 1] = struct.unpack_from("<H", o.b, q + 18 + 12)[0] - 1
    for i in up:
        while up[i] in up:
            up[i] = up[up[i]]
    return up


def build(src):
    """compile when the source or a header is newer than the object"""
    obj = os.path.join(OBJ, os.path.basename(src).rsplit(".", 1)[0] + ".obj")
    newest = max(map(os.path.getmtime, [src] + glob.glob(os.path.join(g.SRC_INCLUDE, "*")) +
                     glob.glob(os.path.join(os.path.dirname(src), "*.h"))))
    if not os.path.exists(obj) or os.path.getmtime(obj) < newest:
        hit = g.inline_asm(src)
        if hit:
            sys.exit("REJECTED  inline assembly at %s" % hit)
        made, log = g.compile_file(src, g.flags_of(src), OBJ)
        if not made:
            sys.exit("%s\n%s" % (src, log))
        os.replace(made, obj)
    return obj


def sources():
    d = os.path.join(g.ROOT, "src", "functions", "*")
    return sorted(glob.glob(os.path.join(d, "*.c*")) + glob.glob(os.path.join(d, "*.asm")))


def load(dll, fn):
    """compile and check every file -> [(file name, object path, Obj, {section: address}, {outside name: address})], the rest"""
    files, held, known = [], [], g.load_symbols()
    for p in sources():
        path, base, unused = build(p), os.path.basename(p), {}
        o, m = g.Obj(path), re.match(r"0x([0-9a-fA-F]{8})_", base)
        if m:
            a = int(m.group(1), 16)
            v, _, _, _, prob, opened, _ = g.compare(dll, fn, a, o, g.pick(o, fn, a, None))
            placed, outside = dict(g.compare.placed), dict(g.compare.outside)
        else:
            roots = {i: int(n[6:], 16) for i, n in enumerate(o.names) if re.fullmatch(r"\.dat[az]\$[0-9a-f]{8}", n)}
            for nm, val, i, typ, cls in o.sym.values():     # data no function leads to: data_names.csv says where it is
                if i > 0 and nm in known and not o.sec[i - 1][2] & 0x20:
                    roots.setdefault(i - 1, known[nm] - val)
            placed, prob, opened, outside = g.walk(dll, fn, o, roots)
            for x, (i, at) in o.functions().items():        # a file kept whole
                if x not in known:
                    unused[i] = x
                    continue
                _, _, _, diff, more, names, _ = g.compare(dll, fn, known[x], o, x)
                prob += ["%s: %s" % (x, "; ".join(more) or "%d bytes differ" % len(diff))] if diff or more or not g.compare.placed else []
                opened += names
                for mine, found in ((placed, g.compare.placed), (outside, g.compare.outside)):
                    for key, a in found.items():
                        if mine.setdefault(key, a) != a:
                            prob.append("%s is two addresses: %08x and %08x" % (o.names[key] if mine is placed else key, mine[key], a))
            v = "FAIL" if prob else "NAMES OPEN" if opened else "PASS"
        loose = [o.names[i] for i, s in enumerate(o.sec) if i not in placed and s[0] and not s[2] & (REMOVE | INFO)
                 and i not in o.any and i not in unused and not o.names[i].startswith(".debug")]
        if unused:
            print("  %s: %d functions, not in the DLL: %s" % (base, len(o.functions()), ", ".join(sorted(unused.values()))))
        if v != "PASS":
            held.append("%s: %s %s" % (base, v, "; ".join((prob + opened)[:2])))
        elif loose:
            held.append("%s: the place of these sections is not known: %s" % (base, ", ".join(loose)))
        else:
            files.append((base, path, o, placed, outside))
    share_statics([f[2:4] for f in files])
    return files, held


def share_statics(objects):
    """a zero-filled section of static variables that several objects have at one address: their names become public (o.public)
    and the section one of which the linker keeps one copy (o.any)"""
    at = {}
    for o, placed in objects:
        o.public = []
        for i, a in placed.items():
            names = [(j, s) for j, s in o.sym.items() if s[2] - 1 == i and s[0] != o.names[i]]
            if o.sec[i][2] & 0x80 and i not in o.any and names and all(s[4] == 3 for _, s in names):
                at.setdefault(a, []).append((o, i, names))
    for same in at.values():
        if len(same) > 1:
            for o, i, names in same:
                o.any.add(i)
                for j, s in names:
                    o.sym[j] = s[:4] + (2,)
                    o.public.append(j)


def folded(o, i, a, kept):
    """the linker kept one copy of two functions with the same code: names_confirmed.csv gives the address both names"""
    known = g.load_symbols()
    mine = [s[0] for s in o.sym.values() if s[2] - 1 == i and s[4] == 2]
    return bool(mine) and not set(mine) & set(kept) and all(known.get(nm) == a for nm in mine + kept)


def main():
    for p in (OBJ, LNK):
        os.makedirs(p, exist_ok=True)
    for p in glob.glob(os.path.join(LNK, "*.obj")):
        os.remove(p)
    dll, fn = g.Dll(), g.load_functions()
    sec = {n: (g.BASE + va, vs, rs) for n, va, vs, ro, rs in dll.sections}

    def image(a):
        return next(n for n, (lo, vs, rs) in sec.items() if lo <= a < lo + vs)

    files, held = load(dll, fn)

    # one owner for every address. A piece only one file can have comes first; of the pieces that the linker keeps one
    # copy of, the largest is kept (a vtable with its type record before one without) and the others give way to it
    owner, at_name, where = {}, {}, {}      # address -> file number, size, names, section; address -> a kept name; name -> address
    starts, tied = [], [{i: p for i, p in belongs(f[2]).items() if p in f[2].any and p in f[3]} for f in files]
    # a table or clean-up code of a function there may be copies of comes last, and goes with the function
    for last, shared, _, k, i, a in sorted((i in tied[k], i in f[2].any, -len(f[2].sec[i][0]), k, i, a)
                                           for k, f in enumerate(files) for i, a in f[3].items()):
        base, o, size = files[k][0], files[k][2], len(files[k][2].sec[i][0])
        if last and owner.get(files[k][3][tied[k][i]], ())[::3] != (k, tied[k][i]):
            continue        # the function is another file's, so this is too
        at = bisect.bisect_right(starts, a) - 1
        if at >= 0 and (starts[at] == a or a + size <= starts[at] + owner[starts[at]][1]):
            if not shared and not (starts[at] == a and size == owner[a][1] and folded(o, i, a, owner[a][2])):
                sys.exit("%s: %s at %08x is already %s's" % (base, o.names[i], a, files[owner[starts[at]][0]][0]))
            continue
        bisect.insort(starts, a)
        mine = [(nm, val) for nm, val, s, typ, cls in o.sym.values() if s - 1 == i and cls == 2]
        owner[a] = (k, size, [nm for nm, val in mine], i)
        for nm, val in mine:
            if where.setdefault(nm, a + val) != a + val:
                sys.exit("%s would be at %08x and %08x" % (nm, where[nm], a + val))
            at_name.setdefault(a + val, nm)

    need = {}
    for k, (base, path, o, placed, outside) in enumerate(files):
        names, undefine, outside = {}, [], dict(outside)
        for i, a in placed.items():
            if a in owner and owner[a][0] == k and owner[a][3] == i:     # a file can hold several copies the DLL folded into one
                names[i] = (".datz" if o.sec[i][2] & 0x80 else image(a)) + "$%08x" % a
        drop = {i for i in range(len(o.sec)) if i not in names and o.names[i] != ".drectve"}
        for j, (nm, val, s, typ, cls) in o.sym.items():
            if s - 1 in drop and cls == 2:
                undefine.append(j)
                if s - 1 in placed:
                    outside[nm] = placed[s - 1] + val
        used = {y for i in names for _, y, _ in o.sec[i][1]}
        used |= set(o.weak.values()) | {j for j, z in o.sym.items() if z[0] in {o.sym[y][0] for y in used}}
        gone = [j for j, z in o.sym.items() if z[4] == 2 and j not in used and (j in undefine or z[2] == 0 and z[1] == 0)]
        undefine = [j for j in undefine if j not in gone]
        place_obj(path, os.path.join(LNK, os.path.basename(path)), names, drop, undefine, gone, o.public)
        for nm, a in outside.items():
            if need.setdefault(nm, a) != a:
                sys.exit("%s is needed at %08x and %08x" % (nm, need[nm], a))
    alias = [(nm, at_name[a]) for nm, a in sorted(need.items()) if nm not in where and a in at_name]
    free = sorted((a, nm) for nm, a in need.items() if nm not in where and a not in at_name)
    written = {nm for f in files for nm in f[2].own}
    held += ["%s at %08x: a file of ours defines it, but the link has filler there" % (nm, a) for a, nm in free if nm in written]

    # the filler: what no file of ours covers
    for x, y in zip(starts, starts[1:]):
        if x + owner[x][1] > y:
            sys.exit("two things claim %08x: %s and %s" % (y, files[owner[x][0]][0], files[owner[y][0]][0]))
    fill, used, keys = [], 0, [a for a, _ in free]
    # the zero-filled data begins at the first such piece of ours: in the DLL that is inside the last page the file has (user OK)
    zeros = min([a for a in starts if files[owner[a][0]][2].sec[owner[a][3]][2] & 0x80] + [sec[".data"][0] + sec[".data"][2]])
    for n, (lo, vs, rs) in sec.items():
        if n == ".reloc":
            continue
        for p0, p1, bss in [(lo, lo + vs, False)] if n != ".data" else [(lo, zeros, False), (zeros, lo + vs, True)]:
            at = p0
            for a in [x for x in starts if p0 <= x < p1] + [p1]:
                if a > at:
                    inside = [(nm, x - at) for x, nm in free[bisect.bisect_left(keys, at):bisect.bisect_left(keys, a)]]
                    used += len(inside)
                    flags = TEXT_F if n == ".text" else RDATA_F if n == ".rdata" else BSS_F if bss else DATA_F
                    data = a - at if bss else (b"\xcc" if n == ".text" else b"\0") * (a - at)
                    fill.append(((".datz" if bss else n) + "$%08x" % at, flags, data, inside))
                at = a + (owner[a][1] if a < p1 else 0)
    if used != len(free):
        sys.exit("names inside one of our own pieces: %s" % [nm for a, nm in free if any(x < a < x + owner[x][1] for x in starts)])
    write_obj(os.path.join(LNK, "filler.obj"), fill, [("__except_list", 0)], alias)

    out, rsp = os.path.join(BUILD, "eqgfx_dx8.dll"), os.path.join(BUILD, "link.rsp")
    with open(rsp, "w") as f:
        f.write("\n".join(["/NOLOGO /DLL /NOENTRY /BASE:0x10000000 /MACHINE:IX86 /NODEFAULTLIB /MERGE:.datz=.data",
                           "/OPT:NOREF /OPT:NOICF", '/MAP:"%s"' % os.path.join(BUILD, "eqgfx_dx8.map"), '/OUT:"%s"' % out] +
                          ['"%s"' % p for p in sorted(glob.glob(os.path.join(LNK, "*.obj")))]))
    if os.path.exists(out):
        os.remove(out)
    env = dict(os.environ, PATH=g.TOOLCHAIN + ";" + os.environ["PATH"])
    r = subprocess.run([os.path.join(g.TOOLCHAIN, "link.exe"), "@" + rsp], cwd=BUILD, env=env, capture_output=True, text=True,
                       timeout=600, creationflags=0x08000000)
    log = (r.stdout + r.stderr).strip()
    if r.returncode or not os.path.exists(out):
        sys.exit("link failed\n" + log[:3000])
    log = "\n".join(x for x in log.splitlines() if "LNK4078" not in x)     # .datz is merged into .data on purpose
    if log:
        print(log[:1500])

    mine = g.Dll(out, None)
    print("sections, ours / the DLL's:")
    theirs = {s[0]: s for s in dll.sections}
    for n, va, vs, ro, rs in mine.sections:
        t = theirs.get(n)
        print("  %-7s %08x size %8x raw %6x  %s" % (n, g.BASE + va, vs, rs, "the same" if t and t[1:3] == (va, vs) and t[4] == rs
              else "DLL: %08x size %8x raw %6x" % (g.BASE + t[1], t[2], t[4]) if t else "not in the DLL"))
    good = pieces = code = 0
    for k, (base, path, o, placed, outside) in enumerate(files):
        bad, n = [], 0
        for a in starts:
            if owner[a][0] != k:
                continue
            size = owner[a][1]
            zero = mine.zero_fill(a, size) and dll.zero_fill(a, size)
            x, y = mine.read(a, size), dll.read(a, size)
            if not zero and (x is None or x != y):
                bad.append("%08x bytes" % a)
            elif {r for r in mine.relocs if a <= r < a + size} != {r for r in dll.relocs if a <= r < a + size}:
                bad.append("%08x relocation entries" % a)
            else:
                n += 1
                code += size if image(a) == ".text" else 0
            if "-v" in sys.argv:
                print("    %08x %6d  %s" % (a, size, ", ".join(owner[a][2])[:110]))
        pieces += n
        good += not bad
        print("  %-4s %-62s %3d pieces %s" % ("DIFF" if bad else "OK", base, n, "; ".join(bad[:4])))
    for h in held:
        print("  not linked: " + h)
    print("%d of %d files equal the DLL in place: %d pieces, %d bytes of code; filler stands for the rest" % (
        good, len(files), pieces, code))
    return 0 if good == len(files) and not held else 1


if __name__ == "__main__":
    sys.exit(main())
