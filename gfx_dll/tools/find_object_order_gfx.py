"""find_object_order_gfx.py -- does the order of the objects make the linker keep the same copies of identical functions as the DLL, and if
not, which order does?

  py -3 find_object_order_gfx.py [--write] [--seconds N] [--order FILE] [--map FILE]
     (nothing)    only looks: names each group of identical functions of which the linker keeps another copy than the DLL has
     --write      searches an order in which all are right, tries it with the linker and puts it into src/link_facts/object_order.txt
     --seconds N  how long to search at most (90); eight searches run side by side, the first complete one counts
     --order FILE another list than src/link_facts/object_order.txt; --write then writes that file
     --map FILE   link_gfx.py's map, if it was run with an output folder of its own (build/eqgfx_dx8.map)

When it is needed: build_gfx.py says DIFFERENT after a function got another size or number of references, or a file with code came or went (its
line must stand in the list first, next to its neighbours in the DLL). Not after a rename: that needs the new name in function_order.txt.
Run link_gfx.py before: its map says where the DLL has each function.

How it works: the linker sorts the functions still in use by (size, number of references) with the C library's qsort and
keeps the first of each group with the same code. So the order of all objects decides which one that is. This program
1 links as build_gfx.py does, into build/full/order, with /VERBOSE: that gives the library members and the groups the linker found
2 works the sort out for itself and compares every group with the linker's; if one differs, the model does not hold and it stops
3 looks for each group which copies stand where the DLL has the function; two groups between the same neighbours must also keep their turn
4 lets find_object_order_gfx.c swap objects that hold one function and nothing else, until all groups are right
5 links with the new order and compares again, also the address of every function whose place in the DLL is known: the linker has the last
  word, not the model
It reads no byte of the original DLL. build_gfx.py must say THE SAME afterwards; only that is the proof.
Exit 0 = all groups are right (with --write: now), 1 = some are not, 2 = a step failed.
"""
import argparse
import collections
import csv
import os
import re
import struct
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.dont_write_bytecode = True
sys.path.insert(1, os.path.dirname(HERE))     # build_gfx.py is one folder up
import build_gfx as b  # noqa: E402

g, l = b.g, b.l
ORDER = os.path.join(b.FULL, "order")
LIST = os.path.join(b.FACTS, "object_order.txt")
MAP = os.path.join(l.BUILD, "eqgfx_dx8.map")
ASM = 0x10081400                # RenderFunctions.asm: from here on the order of the objects decides also where a function stands
SEARCHES = 8

CODE, COMDAT, REMOVED = 0x20000000, 0x1000, 0x80000000      # section flags
PUBLIC, STATIC, WEAK = 2, 3, 105                            # symbol classes
UNIQUE, ANY, WITH_PARENT = 1, 2, 5                          # COMDAT selections

Section = collections.namedtuple("Section", "name size nrel flags sel parent first data refs")
Entry = collections.namedtuple("Entry", "size nrel name obj input sec sel data refs")
Group = collections.namedtuple("Group", "members there fitting run")     # run: the function in front of it that has no copies


class Obj:
    """an object of ours or a library member: its symbols {number: (name, value, section, class)} and sections"""
    def __init__(self, x, name):
        self.name = name
        n, _, st, ns, osz = struct.unpack_from("<HIIIH", x, 2)
        strs = st + 18 * ns

        def text(raw):
            z, o = struct.unpack("<II", raw)
            if raw[:1] == b"/":
                z, o = 0, int(raw[1:].rstrip(b"\0"))
            return raw.rstrip(b"\0").decode("latin1") if z else x[strs + o:x.index(b"\0", strs + o)].decode("latin1")

        heads = [20 + osz + 40 * i for i in range(n)]
        names = [text(x[q:q + 8]) for q in heads]
        sel, parent, first, weak, k = {}, {}, {}, {}, 0
        self.sym = {}
        while k < ns:
            q = st + 18 * k
            nm = text(x[q:q + 8])
            val, s, _, cls, aux = struct.unpack_from("<IhHBB", x, q + 8)
            self.sym[k] = (nm, val, s, cls)
            if s > 0:
                if cls == STATIC and nm == names[s - 1] and aux and s not in sel:
                    sel[s], parent[s] = x[q + 18 + 14], struct.unpack_from("<H", x, q + 18 + 12)[0]
                elif s not in first and cls in (PUBLIC, STATIC) and nm != names[s - 1]:
                    first[s] = (nm, cls)
            if cls == WEAK and aux:
                weak[nm] = struct.unpack_from("<I", x, q + 18)[0]
            k += 1 + aux
        self.weak = {nm: self.sym[i][0] for nm, i in weak.items()}
        self.sec = []
        for i, q in enumerate(heads, 1):
            size, raw, rel = struct.unpack_from("<III", x, q + 16)
            nrel, flags = struct.unpack_from("<H", x, q + 32)[0], struct.unpack_from("<I", x, q + 36)[0]
            code = flags & COMDAT and flags & CODE
            refs = [struct.unpack_from("<IIH", x, rel + 10 * r) for r in range(nrel)] if code else []
            self.sec.append(Section(names[i - 1], size, nrel, flags, sel.get(i, 0), parent.get(i, 0), first.get(i), x[raw:raw + size] if code else b"", refs))


def members(path):
    """[(name, bytes)] of a library, the names without their folder"""
    x = open(path, "rb").read()
    at, long, out = 8, b"", []
    while at < len(x):
        nm, size = x[at:at + 16].decode("latin1").rstrip(), int(x[at + 48:at + 58])
        d = x[at + 60:at + 60 + size]
        if nm == "//":
            long = d
        elif nm != "/":
            if re.match(r"/\d", nm):
                o = int(nm[1:])
                nm = long[o:long.find(b"\0", o)].decode("latin1")
            out.append((nm.rstrip("/").replace("\\", "/").split("/")[-1], d))
        at += 60 + size + size % 2
    return out


def log_name(x):
    """the log's 'path.lib(member)' or 'path.obj' as inputs() calls it"""
    m = re.match(r"(.*?)\((.*)\)$", x)
    return ("%s:%s" % (os.path.basename(m.group(1)), re.split(r"[\\/]", m.group(2))[-1]) if m else os.path.basename(x)).lower()


def inputs():
    """what the linker read: our objects in the order it got them, then the library members in the order the log loads them. A DLL with exports is
    read twice; the first reading counts."""
    libs, out, by_name = {}, [], {}
    for x in open(os.path.join(ORDER, "link.rsp")):
        p = x.strip().strip('"')
        if p.lower().endswith(".obj"):
            out.append(Obj(open(p, "rb").read(), os.path.basename(p).lower()))
        elif p.lower().endswith(".lib") and x.startswith('"'):
            libs[os.path.basename(p).lower()] = p
    for x in open(os.path.join(ORDER, "link.log")).read().split("Start Pass1")[1].splitlines():
        m = re.match(r"\s+Loaded (.+?\(.+?\))\s*$", x)
        if m:
            f, nm = log_name(m.group(1)).split(":")
            if f not in by_name:
                by_name[f] = collections.defaultdict(list)
                for n, d in members(libs[f]):
                    by_name[f][n.lower()].append(d)
            same = by_name[f][nm]
            if not same:
                raise b.Failed("no such library member: " + x)
            d = same.pop(0) if len(same) > 1 else same[0]
            if d[:4] != b"\0\0\xff\xff":        # an import record has no sections
                out.append(Obj(d, "%s:%s" % (f, nm)))
    return out


def functions(objs):
    """every function the linker sorts, in input order; of copies with one public name only the first"""
    have, out = set(), []
    for k, o in enumerate(objs):
        kept = set()
        for i, s in enumerate(o.sec, 1):
            if s.flags & COMDAT and s.sel != WITH_PARENT:
                if s.first and s.first[1] == PUBLIC:
                    if s.first[0] in have:
                        continue
                    have.add(s.first[0])
                kept.add(i)
        for i, s in enumerate(o.sec, 1):
            if (s.flags & COMDAT and s.flags & CODE and not s.flags & REMOVED and s.size and (s.parent if s.sel == WITH_PARENT else i) in kept
                    and not (s.first and s.first[0].startswith("_$E"))):
                out.append(Entry(s.size, s.nrel, s.first[0] if s.first else s.name, o.name, k, i, s.sel, s.data, s.refs))
    return out


def sorted_as_linker(keys):
    """the entry numbers as the C library's qsort leaves them (median of three, selection sort up to 8)"""
    a = list(range(len(keys)))
    k = [x[0] << 16 | x[1] for x in keys]
    lo, hi, st = 0, len(a) - 1, []
    while a:
        size = hi - lo + 1
        if size <= 8:
            while hi > lo:
                m = lo
                for p in range(lo + 1, hi + 1):
                    if k[a[p]] > k[a[m]]:
                        m = p
                a[m], a[hi] = a[hi], a[m]
                hi -= 1
        else:
            mid = lo + size // 2
            for p, q in ((lo, mid), (lo, hi), (mid, hi)):
                if k[a[p]] > k[a[q]]:
                    a[p], a[q] = a[q], a[p]
            i, h = lo, hi
            while True:
                if mid > i:
                    i += 1
                    while i < mid and k[a[i]] <= k[a[mid]]:
                        i += 1
                if mid <= i:
                    i += 1
                    while i <= hi and k[a[i]] <= k[a[mid]]:
                        i += 1
                h -= 1
                while h > mid and k[a[h]] > k[a[mid]]:
                    h -= 1
                if h < i:
                    break
                a[i], a[h] = a[h], a[i]
                if mid == h:
                    mid = i
            h += 1
            if mid < h:
                h -= 1
                while h > mid and k[a[h]] == k[a[mid]]:
                    h -= 1
            if mid >= h:
                h -= 1
                while h > lo and k[a[h]] == k[a[mid]]:
                    h -= 1
            left, right = (lo, h), (i, hi)
            if h - lo >= hi - i:
                if lo < h:
                    st.append(left)
                if i < hi:
                    lo, hi = right
                    continue
            else:
                if i < hi:
                    st.append(right)
                if lo < h:
                    lo, hi = left
                    continue
        if not st:
            break
        lo, hi = st.pop()
    return a


def log_groups():
    """the groups the linker found: [[(name, object) of the copy it kept, (name, object) of the others...]]"""
    out, on = [], False
    for x in open(os.path.join(ORDER, "link.log")):
        t = x.strip()
        if t.startswith("Selected symbol"):
            out.append([])
            on = True
        elif not t.startswith("Replaced symbol") and on:
            m = re.match(r"(.*) from (.*)$", t)
            if m:
                nm = m.group(1).strip().strip('"')
                y = re.search(r"\((\?[^\s()]+)\)$", nm)
                out[-1].append((y.group(1) if y else nm, log_name(m.group(2).strip())))
            else:
                on = False
    return out


def map_names(path):
    """[(address, name, object, section)] of a linker map"""
    out = []
    for x in open(path, encoding="latin1"):
        m = re.match(r"^ ([0-9a-f]{4}):([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s+(.*)$", x)
        if m:
            f = m.group(5).split()
            out.append((int(m.group(4), 16), m.group(3), f[-1].lower() if f else "", int(m.group(1), 16)))
    return out


def dll_places(checked_map):
    """where the DLL has a function: {(name, object): address} from link_gfx.py's map, {name: address} from there and the function map"""
    checked, name = collections.defaultdict(set), {}
    for r in csv.DictReader(open(os.path.join(g.ROOT, "function_map", "functions.csv"), encoding="utf-8")):
        for n in [r["name"]] + r["aliases"].split():
            for q in (n, "_" + n):
                name.setdefault(q, set()).add(int(r["address"], 16))
    for a, n, o, sec in map_names(checked_map):
        name[n] = {a}
        if sec == 1:
            checked[n, o].add(a)
    for r in csv.DictReader(open(os.path.join(g.ROOT, "function_map", "names_confirmed.csv"), encoding="utf-8")):
        for n in r["symbol"].split():
            name[n] = {int(r["address"], 16)}
    return ({k: min(v) for k, v in checked.items() if len(v) == 1}, {k: min(v) for k, v in name.items() if len(v) == 1})


def look(checked_map):
    """the last link: its objects, functions, each group whose function stands at or behind the assembly file in the DLL, by address, with the
    member the linker keeps, and the functions that stand elsewhere than in the DLL"""
    objs = inputs()
    fns = functions(objs)
    rank = {i: r for r, i in enumerate(sorted_as_linker([e[:2] for e in fns]))}
    weak = {x: y for o in objs for x, y in o.weak.items()}
    number, gs, wrong = {}, [], []
    for i, e in enumerate(fns):
        number.setdefault((e.name, e.obj), i)
    for x in log_groups():
        if any(n == ".text" for n, o in x):         # clean-up code without a name of its own goes with its function
            continue
        m = [number.get((weak.get(n, n), o)) for n, o in x]
        if None in m:
            raise b.Failed("not found among the objects: %s" % [y for y, i in zip(x, m) if i is None][:3])
        if min(m, key=rank.get) != m[0]:
            wrong.append(x[0])
        gs.append(m)
    if wrong or not gs:
        raise b.Failed("the linker keeps another copy than the model says in %d of %d groups: %s" % (len(wrong), len(gs), wrong[:3]))
    print("model     %d functions, %d groups: the linker keeps the copy the model says in every one" % (len(fns), len(gs)))

    # static functions of libraries: the log has no names for them, but they are folded as well
    ours = [x for x in map_names(os.path.join(ORDER, "eqgfx_dx8.map")) if x[3] == 1]
    inmap, same = {n for a, n, o, sec in ours}, collections.defaultdict(list)
    for i, e in enumerate(fns):
        first = objs[e.input].sec[e.sec - 1].first
        if ":" in e.obj and first and first[1] == STATIC and e.name in inmap:
            refs = []
            for va, sy, ty in e.refs:
                nm, val, s, cls = objs[e.input].sym[sy]
                refs.append((va, ty, weak.get(nm, nm) if cls in (PUBLIC, WEAK) else (e.input, s, val)))
            same[e.size, e.nrel, e.sel == ANY, e.data, tuple(refs)].append(i)
    gs += [m for m in same.values() if len(m) > 1]

    checked, named = dll_places(checked_map)
    asm = next(k for k, o in enumerate(objs) if o.name == "renderfunctions.obj")

    def there(i):
        return checked.get((fns[i].name, fns[i].obj), named.get(fns[i].name))

    # behind the assembly file a copy can only stand between its neighbours: the functions in front of it and behind it that have no copies
    grouped = {i for m in gs for i in m}
    alone = [None if i in grouped else there(i) for i in range(len(fns))]
    before, after, at = [0] * len(fns), [0] * len(fns), 0
    for i in range(len(fns)):
        before[i] = at
        at = alone[i] if alone[i] and alone[i] >= ASM else at
    at = 1 << 32
    for i in reversed(range(len(fns))):
        after[i] = at
        at = alone[i] if alone[i] and alone[i] >= ASM else at
    out = []
    for m in gs:
        where = {there(i) for i in m} - {None}
        if len(where) == 1 and min(where) < ASM:
            continue                                # the order file places it by any of its names
        fit = [i for i in m if len(where) == 1 and before[i] < min(where) < after[i] and fns[i].input >= asm]
        out.append((Group(m, min(where) if len(where) == 1 else None, fit, before[fit[0]] if fit else -1), min(m, key=rank.get)))
    known = [(a, named[n], n) for a, n, o, sec in ours if n in named]
    moved = sorted({x for x in known if x[0] != x[1]})
    print("places    %d of %d functions stand where the DLL has them" % (len(known) - len(moved), len(known)))
    return objs, fns, asm, sorted(out, key=lambda x: x[0].there or 0), moved


def turns(groups):
    """for each group 1 if its kept copy must stand behind the one of the group before"""
    return [int(k > 0 and x.run > 0 and x.run == groups[k - 1][0].run) for k, (x, keep) in enumerate(groups)]


def report(fns, groups, moved):
    """names the groups with the wrong copy -> their number"""
    bad = [(x, keep) for x, keep in groups if keep not in x.fitting]
    turned = [(x, groups[k - 1][0]) for k, ((x, keep), turn) in enumerate(zip(groups, turns(groups))) if turn and keep < groups[k - 1][1]
              and keep in x.fitting and groups[k - 1][1] in groups[k - 1][0].fitting]
    print("groups    %d behind the assembly file, %d with another copy than the DLL has, %d out of turn" % (len(groups), len(bad), len(turned)))
    for x, y in turned:
        print("  %08x  stands in front of %08x, in the DLL it stands behind it" % (x.there, y.there))
    for x, keep in bad:
        def text(i):
            return "%s (%s)" % (fns[i].name[:60], fns[i].obj)
        print("  %s  %d bytes, %d references, %d copies: keeps %s, the DLL has %s" % (
            "%08x" % x.there if x.there else "place not known", fns[keep].size, fns[keep].nrel, len(x.members), text(keep),
            text(x.fitting[0]) if x.fitting else "one that none of these objects can put there"))
    if moved and not bad and not turned:
        print("  The copies are right, so this is not the order's doing. First: %s" % ", ".join("%s at %08x, the DLL %08x" % (n, a, d) for a, d, n in moved[:3]))
    return len(bad) + len(turned)


def movable(objs, asm):
    """1 for an object of ours in front of the assembly file that holds one function and nothing else: no data, no other copies, no name from a library.
    The others stay, because texts, imports, library members and exception tables follow their order."""
    ours = {nm for o in objs if ":" not in o.name for nm, val, s, cls in o.sym.values() if s > 0 and cls == PUBLIC}
    out = []
    for k, o in enumerate(objs):
        plain = all(s.name in (".drectve", ".debug$F", ".debug$S") or not s.size or (s.name == ".text" and s.flags & CODE and s.sel == UNIQUE)
                    for s in o.sec)
        known = all(cls != WEAK and not (cls == PUBLIC and s == 0 and (val or nm not in ours)) for nm, val, s, cls in o.sym.values())
        out.append(int(k < asm and plain and known))
    return out


def compiled():
    """the search program, compiled with this folder's VC6 (toolchain_matched, libs) when its source is newer"""
    src, exe = os.path.join(HERE, "find_object_order_gfx.c"), os.path.join(ORDER, "find_object_order_gfx.exe")
    if not os.path.exists(exe) or os.path.getmtime(exe) < os.path.getmtime(src):
        vc = b.g.TOOLCHAIN
        env = dict(os.environ, PATH=vc + ";" + os.environ["PATH"], INCLUDE=os.path.join(vc, "include"), LIB=os.path.join(b.g.ROOT, "libs"))
        env.pop("LINK", None)
        r = subprocess.run([os.path.join(vc, "cl.exe"), "/nologo", "/O2", "/G6", "/W3", "/MT", src, "/Fe" + exe], cwd=ORDER, env=env, capture_output=True,   # /MT: libcmt.lib is in libs\, libc.lib is not
                           text=True, errors="replace", creationflags=0x08000000)
        if r.returncode:
            raise b.Failed("the search program does not compile\n" + (r.stdout + r.stderr)[-800:])
    return exe


def search(objs, fns, asm, groups, seconds):
    """the new order of our objects, or None"""
    given, exe = os.path.join(ORDER, "search.txt"), compiled()
    todo = [x for x, keep in groups]
    with open(given, "w") as f:
        print(len(fns), len(objs), len(todo), file=f)
        for e in fns:
            print((e.size << 12) + e.nrel, e.input, file=f)
        print(*movable(objs, asm), file=f)
        for x, turn in zip(todo, turns(groups)):
            print(len(x.members), len(x.fitting), turn, *x.members, *x.fitting, file=f)
    out = [os.path.join(ORDER, "search_%d.txt" % s) for s in range(1, SEARCHES + 1)]
    for p in out:
        if os.path.exists(p):
            os.remove(p)
    runs = [subprocess.Popen([exe, given, p, str(s), str(seconds)], stdout=subprocess.PIPE, text=True, creationflags=0x08000000) for s, p in enumerate(out, 1)]
    done, t = None, time.time()
    try:
        while done is None and any(p.poll() is None for p in runs):
            time.sleep(0.2)
            done = next((i for i, p in enumerate(runs) if p.poll() == 0), None)
        done = next((i for i, p in enumerate(runs) if p.poll() == 0), done)
    finally:
        for p in runs:
            if p.poll() is None:
                p.kill()
            said = p.communicate()[0]
            if p.returncode == 2:
                raise b.Failed("the search program: " + said)
    best = min((int(open(p).readline().split()[1]) for p in out if os.path.exists(p)), default=None)
    print("search    %d s, %d objects may move; best: %s wrong" % (time.time() - t, sum(movable(objs, asm)), "none tried," if best is None else best))
    if done is None:
        return None
    n = sum(":" not in o.name for o in objs)
    new = [int(x) for x in open(out[done]).read().split("\n")[1:] if x][:n]
    if sorted(new) != list(range(n)):
        raise b.Failed("the search moved a library member")
    return new


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--seconds", type=int, default=90)
    ap.add_argument("--order", default=LIST)
    ap.add_argument("--map", default=MAP)
    a = ap.parse_args()
    os.makedirs(ORDER, exist_ok=True)
    for d in (b.OBJ, b.NAMED):
        os.makedirs(d, exist_ok=True)
    src = {os.path.basename(p).rsplit(".", 1)[0]: p for p in l.sources()}
    lines = open(a.order, encoding="latin1").read().splitlines()
    order = [x.strip() for x in lines if x.strip() and not x.startswith("#")]
    if sorted(order) != sorted(src):
        raise b.Failed("%s is of another set of files. Only there: %s. Only in src: %s" % (
            a.order, sorted(set(order) - set(src))[:9] or "none", sorted(set(src) - set(order))[:9] or "none"))
    if not os.path.exists(a.map) or os.path.getmtime(a.map) < max(map(os.path.getmtime, src.values())):
        raise b.Failed("a source is newer than %s: run link_gfx.py first" % a.map)
    b.compile_all(src, SEARCHES)
    copies = b.named_copies()
    b.FULL, os.environ["LINK"] = ORDER, "/VERBOSE"          # build_gfx.py's own link, with its files in build/full/order and a full log
    b.link(order, copies)
    objs, fns, asm, groups, moved = look(a.map)
    if not report(fns, groups, moved):
        if moved:
            print("RESULT: another order does not help")
            return 1
        print("RESULT: the order is right; nothing to do")
        return 0
    if not a.write:
        print("RESULT: --write searches another order")
        return 1
    never = [x for x, keep in groups if not x.fitting]
    if never:
        raise b.Failed("%d groups have no copy that can stand where the DLL has it; no order helps there" % len(never))
    new = search(objs, fns, asm, groups, a.seconds)
    if new is None:
        print("RESULT: no complete order in %d s; nothing written. --seconds gives it more time" % a.seconds)
        return 1
    found = [order[i] for i in new]
    b.link(found, copies)
    objs, fns, asm, groups, moved = look(a.map)
    if report(fns, groups, moved) or moved:
        raise b.Failed("the linker does not agree with the order found; nothing written")
    with open(os.path.join(ORDER, "object_order_before.txt"), "w", encoding="latin1", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    head = [x for x in lines if x.startswith("#")]
    with open(a.order, "w", encoding="latin1", newline="\n") as f:
        f.write("\n".join(head + found) + "\n")
    print("RESULT: %s written, %d of %d objects stand elsewhere; the old one is build/full/order/object_order_before.txt. Now run build_gfx.py" % (
        a.order, sum(x != y for x, y in zip(order, found)), len(order)))
    return 0


if __name__ == "__main__":
    try:
        with b.tool_lock("gfx_build"):
            sys.exit(main())
    except b.Failed as ex:
        print("FAIL: %s" % ex)
        sys.exit(2)
