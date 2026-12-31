"""link_main.py -- links the solved functions into a DLL, each piece at its address, and compares them with eqmain.dll in place.
A copy of eqgfx's link_gfx.py with eqmain's constants.

  py -3 link_main.py [-v]      compile what changed, link, compare; -v lists every piece, else one line per file

One function per file (src/functions/<group>/0xADDR_name.c / .cpp), plus the <group>_data.cpp files, plus library sources kept
whole (zlib/*.c, libdes/*.c): of those every function that names_confirmed.csv gives an address is checked on its own and placed; the others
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
import concurrent.futures
import glob
import hashlib
import inspect
import os
import re
import struct
import subprocess
import sys
import threading
import time

sys.dont_write_bytecode = True  # no __pycache__ folder next to these tools
import quick_verify_main as g
from util import tool_lock

BUILD = os.path.join(g.ROOT, "build")
OBJ, LNK = os.path.join(BUILD, "obj"), os.path.join(BUILD, "link")
TEXT_F, RDATA_F, DATA_F, BSS_F = 0x60000020, 0x40000040, 0xC0000040, 0xC0000080
ALIGN1, REMOVE, INFO, COMDAT = 0x00100000, 0x800, 0x200, 0x1000
# headers of ours with a system header's name: the system's headers read them too, so every source may depend on them
SHADOW = [os.path.join(g.SRC_INCLUDE, n) for n in sorted(os.listdir(g.SRC_INCLUDE)) if os.path.isfile(os.path.join(g.SYS_INCLUDE, n))]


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


def compile_src(src, outdir):
    """the checker's compile step with the checker's own rules: the processor functions' two headers, and the word vc5 in the options"""
    m = re.match(r"0x([0-9a-fA-F]{8})_", os.path.basename(src))
    hit = g.inline_asm(src, allowed=g.ASM_HEADERS if m and int(m.group(1), 16) in g.ASM_FUNCTIONS else ())
    if hit:
        return None, "REJECTED  inline assembly at %s" % hit
    words = g.flags_of(src).split()
    passes = g.vc5_passes() if "vc5" in words else ()
    return g.compile_file(src, " ".join(w for w in words if w != "vc5") or g.DEFAULT_FLAGS, outdir, g.TOOLCHAIN, passes)


def own_files(path, memo={}):
    """our own headers a source reads, also through each other. A name is looked for in the source's folder, the header's own and
    src/include, and every hit counts: too many only means a compile more"""
    seen, todo = set(), [path] + SHADOW
    while todo:
        p = os.path.normcase(os.path.abspath(todo.pop()))
        if p in seen:
            continue
        seen.add(p)
        if p not in memo:
            memo[p] = open(p, "rb").read()
        for nm in re.findall(rb'(?m)^[ \t]*#[ \t]*include[ \t]*["<]([^">\r\n]+)[">]', memo[p]):
            for d in {os.path.dirname(path), os.path.dirname(p), g.SRC_INCLUDE}:
                q = os.path.join(d, nm.decode("latin1"))
                if os.path.isfile(q):
                    todo.append(q)
    return {p: memo[p] for p in seen}


def compile_all(paths, jobs=8):
    """compile what changed, several at a time -> (how many were compiled, {source: why it does not compile}). An object is good for
    as long as the source, the headers of ours it reads, its options and the compile step are the same (build/obj/NAME.key)"""
    step = (inspect.getsource(g.compile_file) + inspect.getsource(g.vc5_passes) + inspect.getsource(compile_src) + g.DEFAULT_FLAGS).encode()
    place, bad, todo = threading.local(), {}, []
    for p in paths:
        h = hashlib.md5(step)
        for q, text in sorted(own_files(p).items()):
            h.update(os.path.basename(q).encode() + b"\0" + hashlib.md5(text).digest())
        k = os.path.join(OBJ, os.path.basename(p).rsplit(".", 1)[0])
        if not (os.path.exists(k + ".key") and os.path.exists(k + ".obj") and open(k + ".key").read() == h.hexdigest()):
            todo.append((p, k, h.hexdigest()))

    def one(job):
        p, k, key = job
        if not hasattr(place, "dir"):
            place.dir = os.path.join(OBJ, "t%d" % threading.get_ident())
            os.makedirs(place.dir, exist_ok=True)
        try:
            made, log = compile_src(p, place.dir)
        except subprocess.TimeoutExpired:
            made, log = None, "the compiler did not finish"
        for x in (k + ".key", k + ".obj"):
            if os.path.exists(x):
                os.remove(x)
        if not made:
            bad[p] = log
            return
        os.replace(made, k + ".obj")
        with open(k + ".key", "w") as f:
            f.write(key)

    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        list(pool.map(one, todo))
    for d in glob.glob(os.path.join(OBJ, "t[0-9]*")):
        if os.path.isdir(d) and not os.listdir(d):
            os.rmdir(d)
    return len(todo), bad


def sources():
    d = os.path.join(g.ROOT, "src", "functions", "*")
    return sorted(glob.glob(os.path.join(d, "*.c*")) + glob.glob(os.path.join(d, "*.asm")))


def load(dll, fn):
    """compile and check every file -> [(file name, object path, Obj, {section: address}, {outside name: address})], the rest"""
    files, held, known, t = [], [], g.load_symbols(), time.time()
    src = sources()         # listed once: other windows install files meanwhile
    n, bad = compile_all(src)
    print("compiled %d of %d files, %d s" % (n, len(src), time.time() - t), flush=True)
    for p in src:
        path, base, unused = os.path.join(OBJ, os.path.basename(p).rsplit(".", 1)[0] + ".obj"), os.path.basename(p), {}
        if p in bad:
            held.append("%s: does not compile: %s" % (base, bad[p].splitlines()[-1][:160] if bad[p] else ""))
            continue
        o, m = g.Obj(path), re.match(r"0x([0-9a-fA-F]{8})_", base)
        # a start-up function's name (_$E1) is its file's own: the address stands in the file's line "// 0xADDR _$E1"
        here = {nm: a for nm, a in known.items() if not nm.startswith("_$E")}
        here.update((nm, int(a, 16)) for a, nm in re.findall(r"(?m)^// 0x([0-9a-f]{8}) (_\$E\d+)\b", open(p, encoding="latin1").read()))
        if m:
            a = int(m.group(1), 16)
            main = g.pick(o, fn, a, None)
            v, _, _, _, prob, opened, _ = g.compare(dll, fn, a, o, main)
            placed, outside = dict(g.compare.placed), dict(g.compare.outside)
            more = {x: i for x, (i, at) in o.functions().items() if x != main and i not in o.any and i not in placed}
        else:
            v = ""
            roots = {i: int(n[6:], 16) for i, n in enumerate(o.names) if re.fullmatch(r"\.dat[az]\$[0-9a-f]{8}", n)}
            for nm, val, i, typ, cls in o.sym.values():     # data no function leads to: data_names.csv says where it is
                if i > 0 and nm in here and not o.sec[i - 1][2] & 0x20:
                    roots.setdefault(i - 1, here[nm] - val)
            for i, nm in enumerate(o.names):                # several start-up table entries in one piece: where the first one's function is named
                calls = sorted((at, o.sym[y][0]) for at, y, _ in o.sec[i][1])
                if nm.startswith(".CRT$X") and len(calls) > 1 and calls[0][1] in here:
                    at = [r for r in dll.relocs if dll.read(r, 4) == struct.pack("<I", here[calls[0][1]])]
                    if len(at) == 1:
                        roots[i] = at[0] - calls[0][0]
            placed, prob, opened, outside = g.walk(dll, fn, o, roots)
            more = {x: i for x, (i, at) in o.functions().items()}
        for x, i in more.items():       # a file kept whole, or with more than one function
            if x not in here:
                unused[i] = x
                continue
            _, _, _, diff, wrong, names, _ = g.compare(dll, fn, here[x], o, x)
            prob += ["%s: %s" % (x, "; ".join(wrong) or "%d bytes differ" % len(diff))] if diff or wrong or not g.compare.placed else []
            opened += names
            for mine, found in ((placed, g.compare.placed), (outside, g.compare.outside)):
                for key, a in found.items():
                    if mine.setdefault(key, a) != a:
                        prob.append("%s is two addresses: %08x and %08x" % (o.names[key] if mine is placed else key, mine[key], a))
        if v != "FAIL":
            v = "FAIL" if prob else "NAMES OPEN" if opened else "PASS"
        # a function file with a static copy of a variable another file defines has that one's start-up code too: the entries of functions
        # the file gives no address go with them (a data file has to name its own)
        extra = {i for i, nm in enumerate(o.names) if m and nm.startswith(".CRT$X") and i not in placed and o.sec[i][1]
                 and all(o.sym[y][2] - 1 in unused for _, y, _ in o.sec[i][1])}
        if extra:
            print("  %s: start-up entries of its static copies left out" % base)
        tied = belongs(o)       # exception tables and clean-up code of an inline copy the DLL does not have go with it
        loose = ["%s (%s)" % (o.names[i], ", ".join([y[0] for y in o.sym.values() if y[2] - 1 == i and y[0] != o.names[i]][:3]))
                 for i, s in enumerate(o.sec) if i not in placed and s[0] and not s[2] & (REMOVE | INFO)
                 and i not in o.any and i not in unused and i not in extra and not o.names[i].startswith(".debug")
                 and not (i in tied and tied[i] not in placed and (tied[i] in o.any or tied[i] in unused))]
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


def library_names():
    """every public name of the libraries in libs/ (their archives' first linker member)"""
    names = set()
    for p in glob.glob(os.path.join(g.ROOT, "libs", "*.lib")):
        b = open(p, "rb").read()
        size, n = int(b[56:66]), struct.unpack_from(">I", b, 68)[0]
        names.update(b[68 + 4 + 4 * n:68 + size].decode("latin1").split("\0")[:n])
    return names


def write_open(free, inner, files, starts, owner, image):
    """build/open_names.txt: what the full link still lacks, by address: names our files use, no file of ours defines and no library has"""
    libs, users = library_names(), {}
    for f in files:
        for nm in f[4]:
            users.setdefault(nm, []).append(f[0])
    rows = {"function": [], "data": [], "part": []}
    for a, nm in free:
        if nm not in libs and not nm.startswith("__imp_"):
            rows["function" if image(a) == ".text" else "data"].append((a, nm))
    rows["part"] = [(a, nm) for a, nm, _ in inner]
    with open(os.path.join(BUILD, "open_names.txt"), "w", encoding="latin1") as f:
        f.write("# What the full link still lacks (link_main.py, %s): kind, address, room to the next name, name, who uses it\n" % time.strftime("%Y-%m-%d %H:%M"))
        for kind in ("function", "data", "part"):
            for k, (a, nm) in enumerate(rows[kind]):
                after = [x for x in (rows[kind][k + 1][0] if k + 1 < len(rows[kind]) else None, next(iter(starts[bisect.bisect_right(starts, a):]), None)) if x]
                f.write("%s\t%08x\t%s\t%s\t%s\n" % (kind, a, "%x" % (min(after) - a) if after else "?", nm, " ".join(users.get(nm, []))))
    print("the full link lacks %d functions and %d variables; %d names are parts of a record another file defines: build/open_names.txt" % (
        len(rows["function"]), len(rows["data"]), len(rows["part"])))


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

    # common variables, which only C files make: the full link puts them behind everything else, here the filler stands at their place
    common = {s[0]: (int(s[0][-8:], 16), s[1]) for f in files for s in f[2].sym.values()
              if s[2] == 0 and s[1] and s[4] == 2 and re.fullmatch(r"_g_0x[0-9a-f]{8}", s[0])}
    need = {}
    for k, (base, path, o, placed, outside) in enumerate(files):
        names, undefine, outside = {}, [], dict(outside)
        for i, a in placed.items():
            if a in owner and owner[a][0] == k and owner[a][3] == i:     # a file can hold several copies the DLL folded into one
                names[i] = (".datz" if o.sec[i][2] & 0x80 else image(a)) + "$%08x" % a
        drop = {i for i in range(len(o.sec)) if i not in names and o.names[i] != ".drectve"}
        for j, (nm, val, s, typ, cls) in o.sym.items():
            if s == 0 and val and nm in common:
                undefine.append(j)
                outside[nm] = common[nm][0]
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
    # a name inside a piece another file defines: in the full link nothing defines it, so its users have to write it as a field
    inner = [(a, nm, x) for a, nm in free for x in starts[bisect.bisect_right(starts, a) - 1:][:1] if x < a < x + owner[x][1]]
    free = [z for z in free if z not in {i[:2] for i in inner}]

    write_open([z for z in free if z[1] not in common], inner, files, starts, owner, image)

    # the filler: what no file of ours covers
    for x, y in zip(starts, starts[1:]):
        if x + owner[x][1] > y:
            sys.exit("two things claim %08x: %s and %s" % (y, files[owner[x][0]][0], files[owner[y][0]][0]))
    fill, used, keys = [], 0, [a for a, _ in free]
    # the zero-filled data begins at the first such piece of ours: in the DLL that is inside the last page the file has (user OK)
    zeros = min([a for a in starts if files[owner[a][0]][2].sec[owner[a][3]][2] & 0x80] + [sec[".data"][0] + sec[".data"][2]])
    for n, (lo, vs, rs) in sec.items():
        if n in (".reloc", ".rsrc"):      # nothing of ours refers to the resources: build_main.py makes them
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
        sys.exit("names the filler has no place for: %s" % [nm for a, nm in free if any(x < a < x + owner[x][1] for x in starts)])
    write_obj(os.path.join(LNK, "filler.obj"), fill, [("__except_list", 0)] + [(nm, a) for a, nm, _ in inner], alias)

    out, rsp = os.path.join(BUILD, "eqmain.dll"), os.path.join(BUILD, "link.rsp")
    with open(rsp, "w") as f:
        f.write("\n".join(["/NOLOGO /DLL /NOENTRY /BASE:0x10000000 /MACHINE:IX86 /NODEFAULTLIB /MERGE:.datz=.data",
                           "/OPT:NOREF /OPT:NOICF", '/MAP:"%s"' % os.path.join(BUILD, "eqmain.map"), '/OUT:"%s"' % out] +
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
    for a, nm, x in inner:
        print("  PART %s is part of %s (%s, at +%#x): write it as a field. Used by %s" % (nm, ", ".join(owner[x][2]) or "%08x" % x, files[owner[x][0]][0], a - x,
              ", ".join(f[0] for f in files if nm in f[4])))
    for h in held:
        print("  not linked: " + h)
    print("%d of %d files equal the DLL in place: %d pieces, %d bytes of code; filler stands for the rest" % (
        good, len(files), pieces, code))
    return 0 if good == len(files) and not held and not inner else 1


if __name__ == "__main__":
    with tool_lock("main_build"):
        code = main()
    sys.exit(code)
