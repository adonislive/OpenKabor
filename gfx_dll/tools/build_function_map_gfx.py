"""build_function_map_gfx.py -- writes function_map/functions.csv for eqgfx_dx8.dll (TAKPv0.1).

  py -3 build_function_map_gfx.py            build and print a summary; write nothing
  py -3 build_function_map_gfx.py --write    build, print and write function_map/functions.csv

Starts come from the TAKP function list, plus the starts that list misses: our code is walked from every start (jumps,
jump tables) to the function's real end, and any code after it that begins on a 16-byte boundary is a function too.

Columns
  address, size   size without the padding after the function (our code only; other rows: up to the next start)
  name            the name in use
  name_source     export   the DLL exports this name at this address
                  confirmed  settled by hand, with its evidence, in names_confirmed.csv
                  library  the bytes match this function of a library we have (relocated fields left out); which of several
                           functions with the same bytes it is, is settled by hand in library_names.csv
                  import   the function is one jump through the DLL's import table; the short name, the full one is in the note
                  table    exception handling: the owner is in the DLL's own tables
                  guess    from the TAKP list only; a hint, can be wrong
                  none     no name known: UNKNOWN_0x<address>
  part            ours / assembly (a hand-written assembly object inside our code) / library / import (a jump to another DLL) /
                  clean-up (what a function runs when an exception passes through it; the last piece has the handler behind it) /
                  runtime-tail (from 0x1008a660 up, none of these yet)
  aliases         other exported names at the same address (identical functions were folded into one)
  library         library and object file the bytes match
  mac_file        the Mac client's source file of the same-named function (a hint)
  note

function_map/library_names.csv: address, symbol, object, evidence. Library functions the bytes alone don't settle (twins, jumps);
every row is checked against the library's bytes. A row without symbol and object is a start of the TAKP list that is no function.
"""
import bisect
import collections
import csv
import os
import re
import struct
import sys

sys.dont_write_bytecode = True  # no __pycache__ folder next to these tools
import quick_verify_gfx as g

LIBS = os.environ.get("LIB_FILES", os.path.join(g.ROOT, "libs"))   # the libraries to match against
LIBNAMES = os.path.join(g.ROOT, "function_map", "library_names.csv")     # address,symbol,object,evidence
MAC = os.environ.get("EQMAC_EXE", os.path.join(g.ROOT, "eqmac.exe"))   # the Mac client, not in this folder
OURS = (0x10001000, 0x1008A660)
ASM = (0x10081400, 0x100823AB)     # functions packed with no padding between them, int3 around the block
PAD = b"\x90\xcc"                  # nop from the compiler, int3 from the linker
NOTES = {   # TAKP list names that the newer fork of the list (tools/README.md) found to be wrong
    0x10050B50: "the list's name is wrong: selects lights",
    0x1004B750: "the list's name is wrong: light preparation per mesh",
    0x1004B9C0: "the list's name is wrong: light preparation per mesh",
    0x1004BB40: "the list's name is wrong: light preparation per mesh",
    0x1004D750: "the list's name is wrong: light per vertex",
    0x10041250: "the list's name is wrong: draws flora (EQMule 2.2 patch E22-1 is here)",
}


def walk(dll, start, limit, relocs):
    """Follow the code from start; returns (end, problems). The end includes the function's own jump tables."""
    from capstone import CS_ARCH_X86, CS_MODE_32, Cs
    from capstone.x86 import X86_OP_IMM, X86_OP_MEM
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    todo, seen, end, problems = [start], set(), start, []
    while todo:
        pc = todo.pop()
        prev = collections.deque(maxlen=12)
        while start <= pc < limit and pc not in seen:
            ins = next(md.disasm(dll.read(pc, 16), pc), None)
            if ins is None:
                problems.append("not code at %08x" % pc)
                break
            seen.add(pc)
            end = max(end, pc + ins.size)
            mn, ops = ins.mnemonic, ins.operands
            nxt = pc + ins.size
            if mn.startswith("j") or mn.startswith("loop"):
                if ops[0].type == X86_OP_IMM:
                    to = ops[0].imm & 0xFFFFFFFF
                    # a jmp that only skips the padding behind it goes to the next function (start-up code does this)
                    if not (mn == "jmp" and nxt < to == (nxt + 15) & ~15 and not dll.read(nxt, to - nxt).strip(b"\x90")):
                        todo.append(to)
                    nxt = None if mn == "jmp" else nxt
                elif ops[0].type == X86_OP_MEM and ops[0].mem.index and start <= ops[0].mem.disp < limit:
                    t = ops[0].mem.disp
                    while t < limit and t in relocs:
                        v = struct.unpack("<I", dll.read(t, 4))[0]
                        if not start <= v < limit:
                            break
                        todo.append(v)
                        t += 4
                    end = max(end, t)
                    count = None
                    for p in reversed(prev):
                        if count is None and p.mnemonic == "cmp" and p.operands[1].type == X86_OP_IMM:
                            count = p.operands[1].imm + 1
                    for p in prev:
                        for o in p.operands:
                            if o.type == X86_OP_MEM and start <= o.mem.disp < limit and o.mem.base and count and o.size == 1:
                                end = max(end, o.mem.disp + count)
                    nxt = None
                else:
                    nxt = None
            elif mn in ("ret", "retf", "int3"):
                nxt = None
            prev.append(ins)
            if nxt is None:
                break
            pc = nxt
    return start + len(dll.read(start, end - start).rstrip(b"\x90")), problems   # a call that never returns: padding follows


def members(path):
    b = open(path, "rb").read()
    o, longn = 8, b""
    while o + 60 <= len(b):
        nm, sz = b[o:o + 16].decode("latin1").rstrip(), int(b[o + 48:o + 58])
        body = b[o + 60:o + 60 + sz]
        if nm == "//":
            longn = body
        elif nm != "/":
            if nm.startswith("/") and nm[1:].isdigit():
                q = int(nm[1:])
                nm = re.split(b"[\0\n]", longn[q:q + 200])[0].decode("latin1")
            if body[:2] == b"\x4c\x01":
                yield nm.rstrip("/"), body
        o += 60 + sz + (sz & 1)


def told_names():
    """library_names.csv -> {address: (symbol, object file, evidence)}, {address of a start that is no function: evidence}"""
    rows = list(csv.DictReader(open(LIBNAMES, encoding="utf-8", newline=""))) if os.path.exists(LIBNAMES) else []
    return ({int(r["address"], 16): (r["symbol"], r["object"], r["evidence"]) for r in rows if r["object"]},
            {int(r["address"], 16): r["evidence"] for r in rows if not r["object"]})


def library_matches(dll, relocs, told):
    """address -> (symbol, library, object) for library functions whose section is in the DLL exactly once, and for those told by
    library_names.csv when their bytes are there."""
    text = dll.read(g.BASE + 0x1000, g.TEXT[1] - g.BASE - 0x1000)
    hits, sure, rows, places = {}, {}, collections.Counter(), collections.defaultdict(list)
    for a, (nm, obj, _) in told.items():
        places[nm, obj].append(a)
    for lib in ("d3dx8.lib", "libcmt.lib", "libcpmt.lib"):
        for obj, b in members(os.path.join(LIBS, lib)):
            ns, _, st, nsym, osz = struct.unpack_from("<HIIIH", b, 2)
            strs, syms, k = st + 18 * nsym, collections.defaultdict(list), 0
            every, names, short = collections.defaultdict(list), {}, re.split(r"[\\/]", obj)[-1]
            while k < nsym:
                q = st + 18 * k
                val, sec, typ, cls, aux = struct.unpack_from("<IhHBB", b, q + 8)
                if struct.unpack_from("<I", b, q)[0]:
                    nm = b[q:q + 8].rstrip(b"\0").decode("latin1")
                else:
                    s = strs + struct.unpack_from("<I", b, q + 4)[0]
                    nm = b[s:b.index(b"\0", s)].decode("latin1")
                names[k] = nm
                if sec > 0:
                    every[sec].append((val, nm))
                    if typ == 0x20:
                        syms[sec].append((val, nm))
                k += 1 + aux
            for i in range(ns):
                q = 20 + osz + 40 * i
                rs, ro, rl = struct.unpack_from("<III", b, q + 16)
                nr, ch = struct.unpack_from("<H", b, q + 32)[0], struct.unpack_from("<I", b, q + 36)[0]
                if not ch & 0x20 or not rs:
                    continue
                code = b[ro:ro + rs]
                rel = [struct.unpack_from("<IIH", b, rl + 10 * n) for n in range(nr)]
                mask = {r[0] + n for r in rel for n in range(4)}
                slots = [r[0] for r in rel if r[2] == 6 and names[r[1]] != "__except_list"]     # fs:[0], an absolute 0

                def there(at):
                    return 0 <= at <= len(text) - rs and all(n in mask or text[at + n] == code[n] for n in range(rs)) \
                        and all(g.BASE + 0x1000 + at + x in relocs for x in slots)

                for val, nm in every[i + 1]:
                    for va in places.get((nm, short), ()):
                        if there(va - val - g.BASE - 0x1000):
                            sure[va] = (nm, lib, obj)
                if rs < 16 or not syms[i + 1]:
                    continue
                best = (0, 0)
                s = 0
                for n in range(rs + 1):
                    if n == rs or n in mask:
                        if n - s > best[1] - best[0]:
                            best = (s, n)
                        s = n + 1
                a, e = best[0], min(best[1], best[0] + 64)
                if e - a < 8 or rs - len(mask) < 12:
                    continue
                found, p = [], text.find(code[a:e])
                while p >= 0:
                    if there(p - a):
                        found.append(g.BASE + 0x1000 + p - a)
                    p = text.find(code[a:e], p + 1)
                if len(found) == 1:
                    rows[lib] += 1
                    for val, nm in syms[i + 1]:
                        hits.setdefault(found[0] + val, (nm, lib, obj))
    hits.update(sure)
    return hits, rows, sure


def clean_ups(dll, starts):
    """address -> what it is, for exception handlers and clean-up pieces. A function with exception handling holds the address
    of its handler (mov eax, table; jmp __CxxFrameHandler), the table those of the pieces, one per state."""
    def u32(a):
        return struct.unpack("<I", dll.read(a, 4))[0]
    out = {}
    for o in sorted(r for r in dll.relocs if g.TEXT[0] <= r < g.TEXT[1]):
        h = u32(o)
        if not g.TEXT[0] <= h < g.TEXT[1] or dll.read(h, 1) + dll.read(h + 5, 1) != b"\xb8\xe9" or h + 1 not in dll.relocs:
            continue
        table = u32(h + 1)
        if u32(table) != 0x19930520:
            continue
        owner = starts[bisect.bisect_right(starts, o) - 1]
        out.setdefault(h, "exception handler of 0x%08x" % owner)
        for k in range(u32(table + 4)):
            at = u32(u32(table + 8) + 8 * k + 4)
            if at:
                out.setdefault(at, "clean-up of 0x%08x, state %d" % (owner, k))
    return out


def mac_files():
    b = open(MAC, "rb").read()
    u = lambda x: struct.unpack_from("<I", b, x)[0]
    o, where, cur = 28, {}, ""
    for _ in range(u(16)):
        if u(o) == 2:
            so, ns, sto, _x = struct.unpack_from("<IIII", b, o + 8)
        o += u(o + 4)
    for k in range(ns):
        sx, t, sec, ds, v = struct.unpack_from("<IBBHI", b, so + 12 * k)
        n = b[sto + sx:b.index(b"\0", sto + sx)].decode("latin1")
        if t == 0x64 and n:
            cur = n if n.startswith("/") or not cur.endswith("/") else cur + n
        elif t == 0x24 and n:
            where[n.split(":")[0].lstrip("_")] = re.sub(r"^.*?/SRC/", "SRC/", cur)
    return where


def main():
    dll = g.Dll()
    g.MAP = ""                       # the starting point is always the TAKP list, never an earlier map
    listed = g.load_functions()
    starts, sizes, missed, problems = sorted(listed), {}, [], []
    own = [a for a in starts if OURS[0] <= a < OURS[1]]
    todo = collections.deque(own)
    while todo:
        a = todo.popleft()
        limit = starts[bisect.bisect_right(starts, a)]
        end, pr = walk(dll, a, limit, dll.relocs)
        sizes[a] = end - a
        problems += ["%08x: %s" % (a, p) for p in pr]
        rest = dll.read(end, limit - end)
        if not rest.strip(PAD):
            continue
        nxt = end + len(rest) - len(rest.lstrip(PAD))
        if nxt % 16 and not ASM[0] <= nxt < ASM[1]:
            problems.append("%08x: code left at %08x that nothing reached" % (a, nxt))
            continue
        missed.append(nxt)
        bisect.insort(starts, nxt)
        todo.appendleft(nxt)
    for i, a in enumerate(starts):
        if a in sizes:
            plain = len(dll.read(a, starts[i + 1] - a).rstrip(PAD))
            if plain != sizes[a]:
                problems.append("%08x: walked size %d, size up to the padding %d" % (a, sizes[a], plain))
    told, not_functions = told_names()
    for a in not_functions:
        if a in starts:
            starts.remove(a)
        else:
            problems.append("library_names.csv: %08x is not a start of the TAKP list" % a)
    libs, librows, checked = library_matches(dll, dll.relocs, told)
    problems += ["library_names.csv: the bytes of %s (%s) are not at %08x" % (told[a][:2] + (a,)) for a in told if a not in checked]
    files = mac_files()
    exported = collections.defaultdict(list)
    for n, a in dll.exports.items():
        exported[a].append(n)
    extra = [a for a in libs if a not in starts and a >= OURS[1]]
    for a in extra:
        bisect.insort(starts, a)
    pieces, jumps = clean_ups(dll, starts), {at: n for n, at in dll.imports.items()}
    out, sure = [], {}
    if os.path.exists(g.CONFIRMED):
        sure = {int(r["address"], 16): r for r in csv.DictReader(open(g.CONFIRMED, encoding="utf-8", newline=""))}
    for a in sure:
        if a not in starts:
            problems.append("names_confirmed.csv: %08x is not a function start" % a)
    for i, a in enumerate(starts):
        ours = a < OURS[1]
        end = starts[i + 1] if i + 1 < len(starts) else g.TEXT[1]
        size = sizes[a] if ours else len(dll.read(a, end - a).rstrip(b"\x90"))
        lib, row = libs.get(a) if not ours else None, {"address": "0x%08x" % a, "size": size}
        jump = jumps.get(struct.unpack("<I", dll.read(a + 2, 4))[0]) if not ours and dll.read(a, 2) == b"\xff\x25" else None
        piece = pieces.get(a) if not ours else None
        names = exported.get(a, [])
        old = listed.get(a, "")
        if names:
            row["name"], row["name_source"] = (old if old in names else names[0]), "export"
        elif a in sure:
            row["name"], row["name_source"] = sure[a]["name"], "confirmed"
        elif lib:
            row["name"], row["name_source"] = lib[0], "library"
        elif jump:
            row["name"], row["name_source"] = g.plain(jump), "import"
        elif piece:
            row["name"], row["name_source"] = piece, "table"
        elif old and not re.match(r"(FUN|LAB|SUB|sub)_", old):
            row["name"], row["name_source"] = old, "guess"
        else:
            row["name"], row["name_source"] = "UNKNOWN_0x%08x" % a, "none"
        row["part"] = "assembly" if ASM[0] <= a < ASM[1] else "ours" if ours else "library" if lib else "import" if jump \
            else "clean-up" if piece else "runtime-tail"
        row["aliases"] = " ".join(sorted(n for n in names if n != row["name"]))
        row["library"] = "%s:%s" % lib[1:] if lib else ""
        row["mac_file"] = next((files[n] for n in [row["name"]] + names if names and n in files), "")
        note = [NOTES[a]] if a in NOTES and a not in sure else []
        if a in sure:
            note.append(sure[a]["evidence"])
        if jump:
            note.append("import: " + jump)
        if a in told:
            note.append(told[a][2])
        if a in missed:
            note.append("start missing from the TAKP list")
        if lib and old and g.plain(lib[0]).lstrip("_") != old.lstrip("_"):
            note.append("TAKP list: " + old)
        row["note"] = "; ".join(note)
        out.append(row)
    own = [r for r in out if r["part"] == "ours"]
    asm = [r for r in out if r["part"] == "assembly"]
    tail = [r for r in out if r["part"] not in ("ours", "assembly")]
    print("our code: %d functions, %d bytes; starts missing from the TAKP list: %d" % (
        len(own), sum(r["size"] for r in own), len(missed)))
    print("   names: %s" % dict(collections.Counter(r["name_source"] for r in own)))
    print("   with a Mac source file: %d" % sum(bool(r["mac_file"]) for r in own))
    print("hand-written assembly: %d functions, %d bytes" % (len(asm), sum(r["size"] for r in asm)))
    print("library and runtime code: %d entries; names: %s" % (
        len(tail), dict(collections.Counter(r["name_source"] for r in tail))))
    print("   library code sections matched exactly once: %s; entries added from them: %d" % (dict(librows), len(extra)))
    print("   parts: %s; settled in library_names.csv: %d, starts left out by it: %d" % (
        dict(collections.Counter(r["part"] for r in tail)), len(checked), len(not_functions)))
    print("problems: %d" % len(problems))
    for p in problems[:40]:
        print("   " + p)
    if "--write" in sys.argv:
        path = os.path.join(g.ROOT, "function_map", "functions.csv")
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", encoding="utf-8", newline="") as f:
            w = csv.DictWriter(f, ["address", "size", "name", "name_source", "part", "aliases", "library", "mac_file", "note"])
            w.writeheader()
            w.writerows(out)
        print("written: %s, %d rows" % (path, len(out)))


if __name__ == "__main__":
    main()
