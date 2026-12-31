"""quick_verify_main.py -- byte check for eqmain.dll functions. The target is this folder's eqmain.dll
(md5 23668aad...). A copy of gfx_dll's quick_verify_gfx.py with eqmain's constants.

  py -3 quick_verify_main.py show  0xADDR                     disassemble the DLL's function
  py -3 quick_verify_main.py check 0xADDR FILE [--sym NAME]   compile FILE and compare it with the DLL's function
  py -3 quick_verify_main.py flags 0xADDR FILE [--sym NAME]   the same compare under each set of compiler options

The compile step is eqgame's (cl 8804 / c2 8966, /MT /Gy, /I src/include); options come from the file's own
"// COMPILE_FLAGS:" line, else DEFAULT_FLAGS. A .c file is compiled as C, a .cpp file as C++.

  --c2 NAME   (check and flags) compile with another c2.dll: NAME is a folder of
              toolchain_matched\\other_c2 (rtm_8168, procpack_9044) or a path to a c2.dll. The
              tool copies toolchain_matched's files to a temporary folder and swaps that c2.dll in there, with every
              other .dll of the named folder (c1.dll / c1xx.dll of the same build: c2 8168 refuses our front ends' IL);
              toolchain_matched itself is not touched. The verdict line names the c2 used.
  --vc5       (check and flags) compile with VC5 SP3's passes: our cl.exe 8804 is the driver and its /B1 /Bx /B2
              switches point at c1.dll / c1xx.dll / c2.exe in toolchain_matched\\vc5_sp3,
              with that folder first on PATH; the verdict line says vc5. Not with --c2. A file asks for the same itself with the word vc5 in its // COMPILE_FLAGS: line
              (`// COMPILE_FLAGS: /O2 /DMSDOS vc5`); the word is taken out of the options.

Verdicts
  PASS        same size, same bytes, the same address slots as the DLL's relocation table, and every name used
              resolves to the address the DLL uses. The same holds for all the compiler made along with the function
              (exception handlers and tables, vtables, type records, strings, constants, small inline functions).
              Of a small inline function every file has a copy and the linker keeps one: when ours is not the one the
              DLL kept, that is printed as a note, its name must be listed for that address like any outside name (build_main.py
              proves the bytes there)
  NAMES OPEN  the same, except that some names are not known yet (listed); not a pass
  FAIL        anything else
  REJECTED    the source, or one of our headers it includes, has inline assembly (__asm / _emit / naked). Only Cpuid.h and
               Rdtsc.h may have it, and only when the function checked is one of the 18 processor functions
               (ASM_FUNCTIONS). An .asm file is rejected too
"""
import bisect
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
MASTER = os.path.dirname(ROOT)
DLL = os.path.join(ROOT, "eqmain.dll")
DLL_MD5 = "23668aad4890ffd914c2c9933187b1cc"
MAP = os.path.join(ROOT, "function_map", "functions.csv")
CONFIRMED = os.path.join(ROOT, "function_map", "names_confirmed.csv")   # address,symbol,name,evidence
DATA = os.path.join(ROOT, "function_map", "data_names.csv")             # address,symbol,name,size,note
UTH_LIST = os.path.join(ROOT, "function_map", "eqmain.dll_takp_function_list.txt")   # only read when functions.csv is missing; from the TAKP-Client-Underthehood repository
TOOLCHAIN = os.path.join(ROOT, "toolchain_matched")   # this folder's own copies, so it builds by itself (readme there)
OTHER_C2 = os.path.join(TOOLCHAIN, "other_c2")   # --c2 NAME: a folder here with a c2.dll
VC5 = os.path.join(TOOLCHAIN, "vc5_sp3")   # --vc5: VC5 SP3's c1.dll, c1xx.dll and c2.exe; the build needs them for libdes
SYS_INCLUDE = os.path.join(TOOLCHAIN, "include")
SRC_INCLUDE = os.path.join(ROOT, "src", "include")
DEFAULT_FLAGS = "/O2"       # eqmain: 0x1003ce50 and 0x10001530 pass with it and rule out /O1 /Os /Od /Oy- /G6 /Oa
BASE = 0x10000000
TEXT = (0x10001000, 0x1004E185)     # .text: rva 0x1000, virtual size 0x4d185

FLAG_SETS = ["/O1", "/O2", "/Ox", "/Od", "/O2 /Oy-", "/O2 /Oi-", "/O2 /Ob0", "/O2 /Ob2", "/O2 /G5", "/O2 /G6",
             "/O2 /Op", "/O2 /Oa", "/O2 /Ow", "/Ot /Og", "/Ot /Og /Oy", "/Ot /Og /Oi /Oy", "/O2 /Os"]


class Dll:
    def __init__(self, path=DLL, want=DLL_MD5):
        self.b = b = open(path, "rb").read()
        md5 = hashlib.md5(b).hexdigest()
        if want and md5 != want:
            sys.exit("the target DLL is not eqmain.dll's: md5 %s" % md5)
        pe = self.u32(0x3C)
        n, osz = struct.unpack_from("<H", b, pe + 6)[0], struct.unpack_from("<H", b, pe + 20)[0]
        self.sections = []
        for i in range(n):
            q = pe + 24 + osz + 40 * i
            vs, va, rs, ro = struct.unpack_from("<IIII", b, q + 8)
            self.sections.append((b[q:q + 8].rstrip(b"\0").decode(), va, vs, ro, rs))
        # .data ends with zero bytes in the file: they are the start of the zero-filled data, inside the last page (user OK)
        self.zeros = [va + len(b[ro:ro + rs].rstrip(b"\0")) for nm, va, _, ro, rs in self.sections if nm == ".data"]
        dd = pe + 24 + 96
        self.exports, self.imports = {}, {}
        e = self.off(self.u32(dd)) if self.u32(dd) else None
        for k in range(self.u32(e + 24) if e else 0):
            nm = self.cstr(self.off(self.u32(self.off(self.u32(e + 32)) + 4 * k)))
            o = struct.unpack_from("<H", b, self.off(self.u32(e + 36)) + 2 * k)[0]
            self.exports[nm] = BASE + self.u32(self.off(self.u32(e + 28)) + 4 * o)
        i = self.off(self.u32(dd + 8)) if self.u32(dd + 8) else None
        while i and self.u32(i + 12):
            names, iat, k = self.u32(i) or self.u32(i + 16), self.u32(i + 16), 0
            while self.u32(self.off(names) + 4 * k):
                t = self.u32(self.off(names) + 4 * k)
                if not t >> 31:
                    self.imports[self.cstr(self.off(t) + 2)] = BASE + iat + 4 * k
                k += 1
            i += 20
        self.relocs = set()
        o, end = self.off(self.u32(dd + 40)), self.off(self.u32(dd + 40)) + self.u32(dd + 44)
        while o < end and self.u32(o + 4):
            page, size = self.u32(o), self.u32(o + 4)
            for k in range((size - 8) // 2):
                w = struct.unpack_from("<H", b, o + 8 + 2 * k)[0]
                if w >> 12 == 3:
                    self.relocs.add(BASE + page + (w & 0xFFF))
            o += size

    def u32(self, o):
        return struct.unpack_from("<I", self.b, o)[0]

    def off(self, rva):
        for _, va, vs, ro, rs in self.sections:
            if va <= rva < va + max(vs, rs):
                return ro + rva - va if rva - va < rs else None
        return None

    def cstr(self, o):
        return self.b[o:self.b.index(b"\0", o)].decode("latin1")

    def zero_fill(self, va, n):
        """the address range is in a section but past its bytes in the file; in .data, past its last byte that is not zero"""
        return any((self.zeros[0] if nm == ".data" else s + rs) <= va - BASE and va - BASE + n <= s + vs for nm, s, vs, _, rs in self.sections)

    def read(self, va, n):
        o = self.off(va - BASE)
        return None if o is None else self.b[o:o + n]


SIZES = {}      # address -> size, from the function map


def load_functions():
    """address -> name, from the function map when it exists, else from the TAKP list."""
    fn = {}
    if os.path.exists(MAP):
        import csv
        for r in csv.DictReader(open(MAP, encoding="utf-8", newline="")):
            fn[int(r["address"], 16)] = r["name"]
            SIZES[int(r["address"], 16)] = int(r["size"])
        return fn
    for line in open(UTH_LIST, encoding="utf-8", errors="replace"):
        p = line.split(None, 1)
        if len(p) == 2 and p[0].startswith("0x"):
            fn[int(p[0], 16)] = p[1].strip()
    return fn


def load_symbols():
    """link symbol -> address, from the two hand-kept lists"""
    import csv
    out = {}
    for path in (CONFIRMED, DATA):
        if os.path.exists(path):
            for r in csv.DictReader(open(path, encoding="utf-8", newline="")):
                for s in r["symbol"].split():       # one address can have several link names
                    out[s] = int(r["address"], 16)
    return out


def original(dll, fn, addr):
    """The function's bytes: its size in the function map, else up to the next known start, without the padding."""
    if SIZES.get(addr):
        return dll.read(addr, SIZES[addr])
    starts = sorted(fn)
    if addr not in fn:
        sys.exit("0x%08x is not a known function start" % addr)
    i = bisect.bisect_right(starts, addr)
    end = starts[i] if i < len(starts) else TEXT[1]
    return dll.read(addr, end - addr).rstrip(b"\x90")


ASM_HEADERS = ('Cpuid.h', 'Rdtsc.h')    # in SRC_INCLUDE; the only headers that may have inline assembly, as eqgfx's and
                                        # eqgame's, and only for the functions in ASM_FUNCTIONS
ASM_FUNCTIONS = {0x1002f580, 0x1002f5a0, 0x1002f610, 0x1002f670, 0x1002f6d0, 0x1002f850, 0x1002f8e0, 0x1002f990,
                 0x1002f9d0, 0x1002fa20, 0x1002fa70, 0x1002fac0, 0x1002ff20, 0x100333e0, 0x100334c0, 0x100336f0,
                 0x10033710, 0x100338a0}     # the 18 processor functions (CPUID, RDTSC)
ASM_FILES = []          # .asm files the tool accepts: none for eqmain
ML = os.path.join(TOOLCHAIN, "masm613", "ML.EXE")                                 # MASM 6.13.7299, as eqgfx's; unused while ASM_FILES is empty
ML_MD5 = "2c6183857c6b692fa75d3967b875e4f9"


def inline_asm(path, seen=None, allowed=()):
    """'file:line' of the first inline assembly in the source or in our own headers it includes, else None. An .asm file
    other than the one allowed is all assembly. allowed: the ASM_HEADERS this check lets through (none unless the
    function checked is in ASM_FUNCTIONS)."""
    if path.lower().endswith(".asm"):
        return None if os.path.abspath(path).lower() in [p.lower() for p in ASM_FILES] else "%s:1" % os.path.abspath(path)
    seen = set() if seen is None else seen
    path = os.path.abspath(path)
    if path.lower() in seen:
        return None
    seen.add(path.lower())
    text = open(path, encoding="utf-8", errors="replace").read()
    code = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"',
                  lambda m: m.group(0) if m.group(0)[0] == '"' else re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)
    for i, line in enumerate(code.splitlines(), 1):
        inc = re.match(r'\s*#\s*include\s*"([^"]+)"', line)
        if inc:
            for d in (os.path.dirname(path), SRC_INCLUDE):
                p = os.path.join(d, inc.group(1))
                if os.path.exists(p):
                    if os.path.abspath(p).lower() in [os.path.abspath(os.path.join(SRC_INCLUDE, h)).lower() for h in allowed]:
                        break
                    hit = inline_asm(p, seen, allowed)
                    if hit:
                        return hit
                    break
        elif re.search(r"\b(?:__asm|_asm|__emit|_emit|naked)\b", re.sub(r'"[^"]*"', '""', line)):
            return "%s:%d" % (path, i)
    return None


def other_chain(name, outdir):
    """A copy of toolchain_matched's top-level files in outdir with another c2.dll in place of 8966's: NAME is a folder of
    OTHER_C2 (rtm_8168, procpack_9044) or a path to a c2.dll. toolchain_matched itself is never written to."""
    c2 = name if os.path.isfile(name) else os.path.join(OTHER_C2, name, "c2.dll")
    if not os.path.isfile(c2):
        sys.exit("--c2: no c2.dll at %s (the folders of %s: %s)" % (c2, OTHER_C2, ", ".join(sorted(os.listdir(OTHER_C2)))))
    chain = os.path.join(outdir, "chain")
    os.makedirs(chain)
    for f in os.listdir(TOOLCHAIN):
        p = os.path.join(TOOLCHAIN, f)
        if os.path.isfile(p) and not f.lower().endswith((".sbr", ".md", ".err")):
            shutil.copy2(p, chain)
    # The folder's front ends come along: c2 8168 refuses the IL of our c1 / c1xx (C1900 "Il mismatch").
    for f in (os.listdir(os.path.dirname(c2)) if not os.path.isfile(name) else []):
        if f.lower().endswith(".dll"):
            shutil.copy2(os.path.join(os.path.dirname(c2), f), os.path.join(chain, f))
    shutil.copy2(c2, os.path.join(chain, "c2.dll"))
    return chain


def vc5_passes():
    """--vc5: cl.exe's pass switches for VC5 SP3's front ends and back end."""
    need = [os.path.join(VC5, f) for f in ("c1.dll", "c1xx.dll", "c2.exe")]
    missing = [p for p in need if not os.path.isfile(p)]
    if missing:
        sys.exit("--vc5: missing %s" % ", ".join(missing))
    # Our cl.exe hands its front end _MSC_VER=1200, and the VC6 headers then use __declspec(noreturn), which VC5's c1
    # refuses (C2485); VC5's own cl.exe defines 1100.
    return ["/B1" + need[0], "/Bx" + need[1], "/B2" + need[2], "/D_MSC_VER=1100"]


def compile_file(src, flags, outdir, chain=TOOLCHAIN, passes=()):
    obj = os.path.join(outdir, "t.obj")
    if os.path.exists(obj):
        os.remove(obj)
    env = dict(os.environ)
    env["PATH"] = (VC5 + ";" if passes else "") + chain + ";" + env.get("PATH", "")
    env["INCLUDE"] = SYS_INCLUDE
    env["LIB"] = os.path.join(ROOT, "libs")
    if src.lower().endswith(".asm"):
        if not os.path.exists(ML) or hashlib.md5(open(ML, "rb").read()).hexdigest() != ML_MD5:
            return None, "%s is not MASM 6.13.7299" % ML
        r = subprocess.run([ML, "/nologo", "/c", "/coff", "/Fo" + obj, src], cwd=outdir, env=env, capture_output=True, text=True,
                           timeout=240, creationflags=0x08000000)
        return (obj if r.returncode == 0 and os.path.exists(obj) else None), (r.stdout + r.stderr).strip()
    gx = [] if "/GX-" in flags or src.lower().endswith(".c") else ["/GX"]
    if not src.lower().endswith(".c") and "/GR-" not in flags and "/GR" not in flags.split():
        gx.append("/GR")   # the DLL has type information (295be4: type records before the class tables, .?AU.. names in .data); user OK
    cmd = [os.path.join(chain, "cl.exe"), "/nologo"] + list(passes) + flags.split() + ["/MT", "/Gy"] + gx + [
        "/I" + SRC_INCLUDE, "/c", "/Fo" + obj, src]
    r = subprocess.run(cmd, cwd=chain, env=env, capture_output=True, text=True, timeout=240, creationflags=0x08000000)
    return (obj if r.returncode == 0 and os.path.exists(obj) else None), (r.stdout + r.stderr).strip()


class Obj:
    def __init__(self, path):
        self.b = b = open(path, "rb").read()
        ns, _, st, nsym, osz = struct.unpack_from("<HIIIH", b, 2)
        strs = st + 18 * nsym
        self.sec, self.sym, self.names, self.any, self.weak = [], {}, [], set(), {}     # weak: name that stands for another; any: sections the linker keeps one copy of
        for i in range(ns):
            q = 20 + osz + 40 * i
            rs, ro, rl = struct.unpack_from("<III", b, q + 16)
            nr, ch = struct.unpack_from("<H", b, q + 32)[0], struct.unpack_from("<I", b, q + 36)[0]
            rel = [struct.unpack_from("<IIH", b, rl + 10 * k) for k in range(nr)]
            self.sec.append((b[ro:ro + rs] if ro else b"\0" * rs, rel, ch))
            nm = b[q:q + 8].rstrip(b"\0").decode("latin1")
            if nm.startswith("/"):
                o = strs + int(nm[1:])
                nm = b[o:b.index(b"\0", o)].decode("latin1")
            self.names.append(nm)
        k = 0
        while k < nsym:
            q = st + 18 * k
            if struct.unpack_from("<I", b, q)[0]:
                nm = b[q:q + 8].rstrip(b"\0").decode("latin1")
            else:
                o = strs + struct.unpack_from("<I", b, q + 4)[0]
                nm = b[o:b.index(b"\0", o)].decode("latin1")
            val, sec, typ, cls, aux = struct.unpack_from("<IhHBB", b, q + 8)
            self.sym[k] = (nm, val, sec, typ, cls)
            if cls == 3 and aux and sec > 0 and nm == self.names[sec - 1] and b[q + 18 + 14] in (2, 3, 4, 6):     # any, same size, same content, largest
                self.any.add(sec - 1)
            if cls == 105 and aux:
                self.weak[k] = struct.unpack_from("<I", b, q + 18)[0]
            k += 1 + aux

        self.own = {s[0]: s for s in self.sym.values() if s[2] > 0 and s[4] == 2}

    def target(self, y):
        """the symbol a relocation means: a stand-in is followed, and a name listed as outside that this object also
        defines (the deleting destructor a vtable names) is the defined one"""
        s = self.sym[self.weak.get(y, y)]
        return s if s[2] else self.own.get(s[0], s)

    def functions(self):
        return {s[0]: (s[2] - 1, s[1]) for s in self.sym.values()
                if s[2] > 0 and s[3] == 0x20 and self.sec[s[2] - 1][2] & 0x20}


def plain(sym):
    """_name / _name@8 -> name; ?name@@... -> name; ?name@Class@@... -> Class::name; ??0Class@@... -> Class::Class"""
    if sym.startswith("?"):
        m = re.match(r"\?\?([01])(\w+)@@", sym)
        if m:
            return "%s::%s%s" % (m.group(2), "~" if m.group(1) == "1" else "", m.group(2))
        m = re.match(r"\?(\w+)@(\w+)@@", sym)
        return "%s::%s" % (m.group(2), m.group(1)) if m else sym[1:].split("@")[0]
    return re.sub(r"@\d+$", "", sym[1:] if sym.startswith("_") else sym)


def pick(obj, fn, addr, want):
    f, known = obj.functions(), load_symbols()
    if want:
        for n in f:
            if n == want or plain(n) == want:
                return n
        sys.exit("no function %s in the object; it has: %s" % (want, ", ".join(f)))
    for n in f:
        if known.get(n) == addr:
            return n
    for n in f:
        if plain(n) == fn[addr] or "%08x" % addr in n.lower():
            return n
    if len(f) == 1:
        return next(iter(f))
    sys.exit("which function? give --sym; the object has: %s" % ", ".join(f))


def address_of(dll, by_name, known, nm):
    """the addresses a name that is not ours may have, or None when it is not known"""
    p, m = plain(nm), re.search(r"g_0x([0-9a-fA-F]{8})", nm)
    if nm in known:
        return {known[nm]}
    if m:
        return {int(m.group(1), 16)}
    if nm.startswith("__imp_"):
        q = plain(nm[6:])
        return {dll.imports[q]} if q in dll.imports else None
    if p in dll.exports:
        return {dll.exports[p]}
    return by_name.get(nm) or by_name.get(p)


def walk(dll, fn, obj, roots):
    """Follow the relocations from the sections in roots {section index: address} through all sections of the object,
    and compare each with the DLL at the address that gives it.
    -> ({section index: address}, problems, open names, {outside name: address}); walk.notes: copies the DLL took elsewhere"""
    by_name, known = {}, load_symbols()
    for a, n in fn.items():
        by_name.setdefault(n, set()).add(a)
    placed, todo, problems, opened, outside = dict(roots), list(roots), [], [], {}
    walk.notes, entry = [], {}      # entry: section index -> the name it was reached by

    def name(nm, tgt):
        """an outside name: one address, and the known one"""
        if outside.setdefault(nm, tgt) != tgt:
            problems.append("%s is two addresses: %08x and %08x" % (nm, outside[nm], tgt))
            return
        want = address_of(dll, by_name, known, nm)
        if want is None:
            opened.append("%s = %08x" % (nm, tgt))
        elif tgt not in want:
            problems.append("%s is %s but the DLL uses %08x" % (nm, "/".join("%08x" % w for w in sorted(want)), tgt))

    while True:
        if not todo:        # a static-init table entry is not reached from its function: look the function up in the table
            for i, nm in enumerate(obj.names):
                if nm.startswith(".CRT$X") and i not in placed and len(obj.sec[i][1]) == 1:
                    _, val, sec, _, _ = obj.sym[obj.sec[i][1][0][1]]
                    if sec - 1 in placed:
                        want = struct.pack("<I", placed[sec - 1] + val)
                        at = [r for r in dll.relocs if dll.read(r, 4) == want]
                        if len(at) != 1:
                            problems.append("static-init entry: %d places in the DLL hold this function" % len(at))
                        else:
                            placed[i] = at[0]
                            todo.append(i)
            if not todo:
                break
        si = todo.pop()
        base, (data, rel, ch) = placed[si], obj.sec[si]
        what = "%s at %08x" % (obj.names[si], base)
        if ch & 0x80:
            if not dll.zero_fill(base, len(data)):
                problems.append(what + ": zero-filled here, not in the DLL")
            continue
        if ch & 0x20:
            data = data.rstrip(b"\x90")
        org = dll.read(base, len(data))
        if org is None or len(org) != len(data):
            problems.append(what + ": the DLL has no bytes there")
            continue
        rel = [(o, y, t) for o, y, t in rel if obj.sym[y][0] != "__except_list"]     # fs:[0], an absolute 0
        hide = {o + k for o, _, _ in rel for k in range(4)}
        bad = [i for i in range(len(data)) if data[i] != org[i] and i not in hide]
        if bad and si in obj.any and ch & 0x20 and si in entry and si not in roots:
            walk.notes.append("our copy of %s is not the one the DLL keeps at %08x" % (entry[si], base))
            del placed[si]
            name(entry[si], base)
            continue
        if bad:
            problems.append("%s: %d of its %d bytes differ, first at +0x%x" % (what, len(bad), len(data), bad[0]))
            continue
        here, there = {o for o, _, t in rel if t == 6}, {r - base for r in dll.relocs if base <= r < base + len(data)}
        if here != there:
            problems.append("%s: address slots differ: only ours %s, only the DLL's %s" % (
                what, [hex(x) for x in sorted(here - there)][:6], [hex(x) for x in sorted(there - here)][:6]))
            continue
        for o, y, t in sorted(rel):
            nm, val, sec, _, cls = obj.target(y)
            add, got = struct.unpack_from("<i", data, o)[0], struct.unpack_from("<I", org, o)[0]
            if t not in (6, 20):
                problems.append("%s +0x%x: relocation type %d is not handled" % (what, o, t))
                continue
            tgt = (got - add + (base + o + 4 if t == 20 else 0)) & 0xFFFFFFFF
            if sec > 0:
                if nm in outside:       # a copy the DLL took from another file
                    name(nm, tgt)
                elif sec - 1 not in placed:
                    placed[sec - 1], entry[sec - 1] = tgt - val, nm
                    todo.append(sec - 1)
                elif placed[sec - 1] != tgt - val:
                    problems.append("%s is two addresses: %08x and %08x" % (nm, placed[sec - 1] + val, tgt))
                # a static name (storage class 3: _$E1, a file's static function) belongs to this object; the
                # DLL-wide list cannot speak for it, and its address is proven by the bytes placed there
                want = address_of(dll, {}, known, nm) if (nm in known and cls != 3) or "g_0x" in nm else None
                if want and tgt not in want:
                    problems.append("%s is %08x but the DLL uses %08x" % (nm, min(want), tgt))
                continue
            name(nm, tgt)
    return placed, problems, sorted(set(opened)), outside


def compare(dll, fn, addr, obj, sym):
    """-> verdict, the DLL's bytes, ours, differing offsets, problems, open names, slot bytes; compare.placed and
    compare.outside keep what walk() found (link_gfx.py reads them)"""
    si, start = obj.functions()[sym]
    code, rel, ch = obj.sec[si]
    if not ch & 0x1000:     # not COMDAT: the .asm file, with all its functions in one section; this one ends where the next begins
        end = min([at for i, at in obj.functions().values() if i == si and at > start], default=len(code))
        code, rel = code[:end], [r for r in rel if start <= r[0] < end]
    org, new = original(dll, fn, addr), code[start:].rstrip(b"\x90")
    masked = {o - start + k for o, y, t in rel if obj.sym[y][0] != "__except_list" for k in range(4)}
    diff = [i for i in range(min(len(org), len(new))) if org[i] != new[i] and i not in masked]
    problems, opened, compare.placed, compare.outside, walk.notes = [], [], {}, {}, []
    if len(org) == len(new) and not diff:
        compare.placed, problems, opened, compare.outside = walk(dll, fn, obj, {si: addr - start})
    else:
        here = {o - start for o, y, t in rel if t == 6 and obj.sym[y][0] != "__except_list"}
        there = {r - addr for r in dll.relocs if addr <= r < addr + len(org)}
        if here != there:
            problems.append("address slots differ: only ours %s, only the DLL's %s" % (
                [hex(x) for x in sorted(here - there)][:6], [hex(x) for x in sorted(there - here)][:6]))
    verdict = "FAIL" if len(org) != len(new) or diff or problems else ("NAMES OPEN" if opened else "PASS")
    return verdict, org, new, diff, problems, opened, masked


def disasm(code, addr, fn):
    from capstone import CS_ARCH_X86, CS_MODE_32, Cs
    out = []
    for a, sz, mn, op in Cs(CS_ARCH_X86, CS_MODE_32).disasm_lite(code, addr):
        note = ""
        for h in re.findall(r"0x10[0-9a-f]{6}", op):
            if int(h, 16) in fn:
                note = "   ; " + fn[int(h, 16)]
        out.append((a, code[a - addr:a - addr + sz], mn + " " + op, note))
    return out


def flags_of(src, default=DEFAULT_FLAGS):
    if src.lower().endswith(".asm"):
        return "MASM 6.13"      # what the verdict line shows; compile_file takes no options for it
    for line in open(src, encoding="utf-8", errors="replace"):
        s = line.strip()
        if s.startswith("// COMPILE_FLAGS:"):
            return s.split(":", 1)[1].strip()
        if s and not s.startswith("//"):
            break
    return default


def main():
    a = sys.argv[1:]
    want = None
    if "--sym" in a:
        i = a.index("--sym")
        want = a[i + 1]
        del a[i:i + 2]
    other = None
    if "--c2" in a:
        i = a.index("--c2")
        other = a[i + 1]
        del a[i:i + 2]
    passes = ()
    if "--vc5" in a:
        if other:
            sys.exit("--vc5 and --c2 do not go together")
        a.remove("--vc5")
        passes = vc5_passes()
    if len(a) < 2 or a[0] not in ("show", "check", "flags") or (a[0] != "show" and len(a) != 3):
        sys.exit(__doc__)
    addr = int(a[1], 16)
    dll, fn = Dll(), load_functions()
    if a[0] == "show":
        org = original(dll, fn, addr)
        print("%08x %s, %d bytes" % (addr, fn[addr], len(org)))
        for x, b, t, note in disasm(org, addr, fn):
            print("  %08x  %-20s %s%s" % (x, b.hex(), t, note))
        return 0
    src = os.path.abspath(a[2])
    hit = inline_asm(src, allowed=ASM_HEADERS if addr in ASM_FUNCTIONS else ())
    if hit:
        print("REJECTED  inline assembly at %s; only real C / C++ counts" % hit)
        return 3
    with tempfile.TemporaryDirectory() as tmp:
        chain = other_chain(other, tmp) if other else TOOLCHAIN
        tag = " c2 %s" % os.path.basename(os.path.dirname(os.path.abspath(other)) if os.path.isfile(other) else other) if other else ""
        tag += " vc5" if passes else ""
        if a[0] == "flags":
            for fl in FLAG_SETS:
                path, log = compile_file(src, fl, tmp, chain, passes)
                if not path:
                    print("%-18s does not compile: %s" % (fl + tag, log.splitlines()[-1] if log else ""))
                    continue
                obj = Obj(path)
                v, org, new, diff, prob, opened, _ = compare(dll, fn, addr, obj, pick(obj, fn, addr, want))
                print("%-18s %-10s size %d / %d, %d bytes differ" % (fl + tag, v, len(new), len(org), len(diff) + abs(len(org) - len(new))))
            return 0
        fl = flags_of(src)
        if "vc5" in fl.split():     # the file asks for VC5 SP3's passes itself, as --vc5 does
            if other:
                sys.exit("vc5 and --c2 do not go together")
            fl = " ".join(w for w in fl.split() if w != "vc5") or DEFAULT_FLAGS
            if not passes:
                passes = vc5_passes()
                tag += " vc5"
        path, log = compile_file(src, fl, tmp, chain, passes)
        fl += tag
        if not path:
            print(log)
            return 2
        obj = Obj(path)
        sym = pick(obj, fn, addr, want)
        v, org, new, diff, prob, opened, masked = compare(dll, fn, addr, obj, sym)
    print("%s  %08x %s  [%s]  size %d / %d, %d bytes differ" % (
        v, addr, fn[addr], fl, len(new), len(org), len(diff) + abs(len(org) - len(new))))
    for p in prob:
        print("  problem: " + p)
    for p in opened:
        print("  open name: " + p)
    for p in walk.notes:
        print("  note: " + p)
    if diff or len(org) != len(new):
        o, n = disasm(org, addr, fn), disasm(new, addr, fn)
        for k in range(max(len(o), len(n))):
            l = o[k] if k < len(o) else (0, b"", "", "")
            r = n[k] if k < len(n) else (0, b"", "", "")
            print("%s %08x  %-44s| %s" % (" " if l[2] == r[2] else "*", l[0] or r[0], l[2][:44], r[2]))
    return 0 if v == "PASS" else 1


if __name__ == "__main__":
    sys.exit(main())
