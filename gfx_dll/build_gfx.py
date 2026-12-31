"""build_gfx.py -- builds TAKPv0.1's eqgfx_dx8.dll from the sources, then the later editions in order, and compares each MD5 with the
edition's (the editions work as in eqgame's build.py).
Everything it reads is in this folder: src/; tools/ (with copies of eqgame's post_link_manifest.py,
apply_layer.py and util.py); toolchain_matched/ (cl, c1, c1xx, c2, link, MASM 6.13, include/ = the system headers); libs/; the TAKPv* folders.

  py -3 build_gfx.py [--edition v0.1|eqmule2.2|v1.0|v2.0|v2.1] [--no-link] [--jobs N] [--runs N]
  --edition: the last one to build; TAKPv0.1 always comes first, then each later one in turn (v2.1 = all). --no-link: take the last link and
  only do steps 4 and 5. --jobs: compiles at a time (8). --runs: how many differing places are listed (20)
  Started with no arguments at all, e.g. by a double-click, it builds all and waits for Enter at the end.

1 compile   every file of src/functions that changed, with the checker's own compile step (tools/quick_verify_gfx.py), into build/full/obj
2 names     copies of the few objects src/link_facts/object_names.txt lists: a static name made public (an order file cannot name a
            static), or a static variable several files share left to the one file that defines it. No code or data is changed.
3 link      the real linker, the libraries, no filler: the objects in the order of src/link_facts/object_order.txt (it decides which of
            several identical functions stays), the functions in the order of function_order.txt, the exports of eqgfx_dx8.def
4 stamps    what the linker takes from the clock or counts from our set of objects: the export table's time stamp, then eqgame's own
            step for the header (tools/post_link_manifest.py, unchanged): time stamp, "Rich" record, place of the PE header.
            The values are in src/link_facts/eqgfx_build_record.txt
5 editions  tools/apply_layer.py (a copy of eqgame's) puts the recorded changes of each later edition's layer file on the one before it; it
            checks every byte it replaces. TAKPv2.0 and v2.1 shipped TAKPv1.0's file, so they have no layer and get a copy
Results: build/<edition>/eqgfx_dx8.dll; the link's own files are in build/full. The MD5s they must have are in src/link_facts/eqgfx_header_manifest.json and in the layer files. The original
DLL isn't needed; if TAKPv0.1 comes out different and the original is in its folder, it is read to list the places. If an edition is wrong, the later ones are not built.
Exit 0 = every MD5 is its edition's; 1 = built, but not all are; 2 = a step failed.
"""
import argparse
import concurrent.futures
import glob
import hashlib
import inspect
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import threading
import time

TOOLS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tools")
sys.dont_write_bytecode = True    # no __pycache__ folder next to the tools
sys.path.insert(0, TOOLS)         # this folder's own tools
import link_gfx as l  # noqa: E402
import quick_verify_gfx as g  # noqa: E402
import post_link_manifest as plm  # noqa: E402
from util import tool_lock  # noqa: E402

FACTS = os.path.join(g.ROOT, "src", "link_facts")
FULL = os.path.join(g.ROOT, "build", "full")
OBJ, NAMED = os.path.join(FULL, "obj"), os.path.join(FULL, "named")
MANIFEST = os.path.join(FACTS, "eqgfx_header_manifest.json")
LIBS = [os.path.join(g.ROOT, "libs", n) for n in ("WINMM.lib", "KERNEL32.lib", "USER32.lib", "GDI32.lib", "ADVAPI32.lib", "d3d8.lib", "d3dx8.lib",
                                               "UUID.LIB", "dpvs.lib", "libcmt.lib", "OLDNAMES.lib", "libcpmt.lib")]   # copies: libs/readme.md
EDITIONS = [("v0.1", "TAKPv0.1", None),       # --edition, folder in build/, layer file (none: the same file as the edition before)
            ("eqmule2.2", "TAKPvEQMuleEdition2.2", os.path.join(g.ROOT, "TAKPv1.0", "TAKPvEQMuleEdition2.2", "TAKPvEQMuleEdition2.2_layer.json")),
            ("v1.0", "TAKPv1.0", os.path.join(g.ROOT, "TAKPv1.0", "TAKPv1.0", "TAKPv1.0_layer.json")),
            ("v2.0", "TAKPv2.0", None), ("v2.1", "TAKPv2.1", None)]
EXPECTED = ("LNK4078", "LNK4070")       # .datz is merged into .data on purpose; the .def names the DLL, the output has a path


class Failed(Exception):
    pass


def facts(name):
    """the lines of a file in src/link_facts; '#' in front starts a comment line"""
    with open(os.path.join(FACTS, name), encoding="latin1") as f:
        return [x.strip() for x in f if x.strip() and not x.startswith("#")]


def run(cmd, timeout):
    env = dict(os.environ, PATH=g.TOOLCHAIN + ";" + os.environ["PATH"], PYTHONDONTWRITEBYTECODE="1")
    r = subprocess.run(cmd, cwd=FULL, env=env, capture_output=True, text=True, errors="replace", timeout=timeout, creationflags=0x08000000)
    return r.returncode, (r.stdout + r.stderr).strip()


def compile_all(src, jobs):
    """compile what changed; an object is good for as long as the file, the headers it can see and the compile step are the same"""
    heads, place, step = {}, threading.local(), inspect.getsource(g.compile_file).encode()

    def digest(paths):
        h = hashlib.md5(step)
        for p in sorted(paths):
            h.update(os.path.basename(p).encode() + open(p, "rb").read())
        return h.digest()

    common = digest(glob.glob(os.path.join(g.SRC_INCLUDE, "*")))
    todo = []
    for b, p in src.items():
        d = os.path.dirname(p)
        if d not in heads:
            heads[d] = digest(glob.glob(os.path.join(d, "*.h")))
        key = hashlib.md5(common + heads[d] + g.flags_of(p).encode() + open(p, "rb").read()).hexdigest()
        k = os.path.join(OBJ, b + ".key")
        if not (os.path.exists(k) and os.path.exists(k[:-4] + ".obj") and open(k).read() == key):
            todo.append((b, p, key))

    def one(job):
        b, p, key = job
        hit = g.inline_asm(p)
        if hit:
            return "REJECTED  inline assembly at %s" % hit
        if not hasattr(place, "dir"):
            place.dir = os.path.join(OBJ, "t%d" % threading.get_ident())
            os.makedirs(place.dir, exist_ok=True)
        made, log = g.compile_file(p, g.flags_of(p), place.dir)
        if not made:
            return "%s\n%s" % (p, log)
        os.replace(made, os.path.join(OBJ, b + ".obj"))
        with open(os.path.join(OBJ, b + ".key"), "w") as f:
            f.write(key)

    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        bad = [x for x in pool.map(one, todo) if x]
    for d in glob.glob(os.path.join(OBJ, "t[0-9]*")):
        if os.path.isdir(d) and not os.listdir(d):
            os.rmdir(d)
    if bad:
        raise Failed("%d files do not compile\n%s" % (len(bad), "\n".join(bad[:5])))
    return len(todo)


def named_copies():
    """object name -> the copy the link takes, for the objects object_names.txt lists: 'public OBJECT NAME' or 'shared OBJECT NAME'"""
    want, out = {}, {}
    for x in facts("object_names.txt"):
        kind, b, nm = x.split()
        if kind not in ("public", "shared"):
            raise Failed("object_names.txt: '%s'" % x)
        want.setdefault(b, {})[nm] = kind
    for b, names in want.items():
        o = g.Obj(os.path.join(OBJ, b + ".obj"))
        found = {s[0]: (k, s) for k, s in o.sym.items() if s[0] in names and s[2] > 0 and s[4] == 3}
        if set(found) != set(names):
            raise Failed("object_names.txt: %s has no static %s" % (b, ", ".join(sorted(set(names) - set(found)))))
        away = [k for nm, (k, s) in found.items() if names[nm] == "shared"]
        empty = {o.sym[k][2] - 1 for k in away}
        for i in empty:
            others = [s[0] for k, s in o.sym.items() if s[2] - 1 == i and k not in away and s[0] != o.names[i]]
            if others or not o.sec[i][2] & 0x80:
                raise Failed("object_names.txt: %s: the section of its shared variables holds more: %s" % (b, others))
        out[b] = os.path.join(NAMED, b + ".obj")
        l.place_obj(os.path.join(OBJ, b + ".obj"), out[b], {}, (), away, (), [k for nm, (k, s) in found.items() if names[nm] == "public"])
        x = bytearray(open(out[b], "rb").read())
        for i in empty:     # the variables' own room goes with them
            struct.pack_into("<I", x, 20 + struct.unpack_from("<H", x, 16)[0] + 40 * i + 16, 0)
        with open(out[b], "wb") as f:
            f.write(x)
    return out


def link(order, copies):
    out = os.path.join(FULL, "link.dll")
    funcs = os.path.join(FULL, "function_order.txt")
    with open(funcs, "w", encoding="latin1") as f:
        f.write("\n".join(facts("function_order.txt")) + "\n")
    with open(os.path.join(FULL, "link.rsp"), "w") as f:
        f.write("\n".join(["/NOLOGO /DLL /BASE:0x10000000 /MACHINE:IX86 /NODEFAULTLIB /MERGE:.datz=.data", "/OPT:REF /OPT:ICF",
                           '/ORDER:@"%s"' % funcs, '/MAP:"%s"' % os.path.join(FULL, "eqgfx_dx8.map"), '/OUT:"%s"' % out,
                           '/IMPLIB:"%s"' % os.path.join(FULL, "eqgfx_dx8.lib"), '/DEF:"%s"' % os.path.join(FACTS, "eqgfx_dx8.def")] +
                          ['"%s"' % copies.get(b, os.path.join(OBJ, b + ".obj")) for b in order] + ['"%s"' % p for p in LIBS]) + "\n")
    if os.path.exists(out):
        os.remove(out)
    rc, log = run([os.path.join(g.TOOLCHAIN, "link.exe"), "@" + os.path.join(FULL, "link.rsp")], 600)
    with open(os.path.join(FULL, "link.log"), "w") as f:
        f.write(log + "\n")
    said = [x for x in log.splitlines() if re.search(r"LNK\d{4}", x) and not any(n in x for n in EXPECTED)]
    if rc or not os.path.exists(out):
        raise Failed("the linker stopped (exit %d), build/full/link.log\n%s" % (rc, "\n".join(x[:200] for x in said[:15])))
    return out, said


def sections(b):
    """(name, address, size, raw size, raw place) of each section, and the file place of the export table"""
    pe = struct.unpack_from("<I", b, 0x3C)[0]
    n, opt = struct.unpack_from("<H", b, pe + 6)[0], struct.unpack_from("<H", b, pe + 20)[0]
    secs = []
    for i in range(n):
        q = pe + 24 + opt + 40 * i
        vs, va, rs, ro = struct.unpack_from("<IIII", b, q + 8)
        secs.append((b[q:q + 8].rstrip(b"\0").decode("latin1"), va, vs, rs, ro))
    ev = struct.unpack_from("<I", b, pe + 0x78)[0]
    return secs, next(ro + ev - va for _, va, vs, rs, ro in secs if va <= ev < va + rs)


def stamps(linked, out):
    """the export table's time stamp, then eqgame's header step"""
    b = bytearray(open(linked, "rb").read())
    stamp = plm.read_build_record(os.path.join(FACTS, "eqgfx_build_record.txt"))[0]
    pe, at = struct.unpack_from("<I", b, 0x3C)[0], sections(b)[1]
    if abs(struct.unpack_from("<I", b, at + 4)[0] - struct.unpack_from("<I", b, pe + 8)[0]) > 600:
        raise Failed("no time stamp of this link in the export table at %#x" % at)
    struct.pack_into("<I", b, at + 4, stamp)
    mid = os.path.join(FULL, "link_export_stamp.dll")
    with open(mid, "wb") as f:
        f.write(b)
    rc, log = run([sys.executable, os.path.join(TOOLS, "post_link_manifest.py"), "--in", mid, "--out", out, "--manifest", MANIFEST], 120)
    with open(os.path.join(FULL, "header.log"), "w") as f:
        f.write(log + "\n")
    if rc not in (0, 1):
        raise Failed("the header step failed\n" + log)
    return at


def differences(out, runs):
    """where the result differs from the original DLL"""
    if not os.path.exists(g.DLL):
        print("  to list the places that differ, put the original DLL at %s" % g.DLL)
        return
    a, b = open(g.DLL, "rb").read(), open(out, "rb").read()
    print("  size %d, the original's %d" % (len(b), len(a)))
    names = sorted((int(m.group(2), 16), m.group(1)) for m in re.finditer(
        r"(?m)^ [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) ", open(os.path.join(FULL, "eqgfx_dx8.map"), encoding="latin1").read()))
    left, sa, sb = runs, sections(a)[0], sections(b)[0]
    head = min(s[4] for s in sa if s[4])
    parts = [("headers", 0, 0, 0, head, head)] + [(x[0], x[1], x[4], y[4], x[3], y[3]) for x, y in zip(sa, sb)]
    for (n, va, ra, rb, ka, kb), x, y in zip(parts, [None] + sa, [None] + sb):
        n_bytes = min(ka, kb)
        bad = [i for i in range(n_bytes) if a[ra + i] != b[rb + i]] if a[ra:ra + n_bytes] != b[rb:rb + n_bytes] else []
        print("  %-8s %6d bytes differ%s" % (n, len(bad), "" if x is None or x[:4] == y[:4] else
              "; address %#x size %#x raw %#x, the original's %#x %#x %#x" % (y[1:4] + x[1:4])))
        last = -9
        for i in bad:
            if i > last + 4 and left:
                left -= 1
                at = g.BASE + va + i
                near = [z for z in names if z[0] <= at][-1:]
                print("      %08x  %s" % (at, "%s+%#x" % (near[0][1], at - near[0][0]) if near and va else ""))
            last = i
    if len(sa) != len(sb):
        print("  %d sections, the original's %d" % (len(sb), len(sa)))


def md5(path):
    with open(path, "rb") as f:
        return hashlib.md5(f.read()).hexdigest()


def result(folder):
    return os.path.join(g.ROOT, "build", folder, "eqgfx_dx8.dll")


def editions(built, want, last):
    """TAKPv0.1's file and each later edition up to number last -> how many have their edition's MD5"""
    right, before = 0, None
    for k, (_, folder, layer) in enumerate(EDITIONS[:last + 1]):
        out = result(folder)
        os.makedirs(os.path.dirname(out), exist_ok=True)
        if layer:
            with open(layer, encoding="utf-8") as f:
                want = json.load(f)["result"]["md5"]
        if right < k:
            print("  %-22s not built: the edition before it is wrong" % folder)
            continue
        if layer:
            rc, log = run([sys.executable, os.path.join(TOOLS, "apply_layer.py"), "apply", "--base", before, "--layer", layer, "--out", out], 120)
            with open(os.path.join(FULL, "edition_%s.log" % folder), "w") as f:
                f.write(log + "\n")
            if rc or not os.path.exists(out):
                raise Failed("%s: the layer does not fit\n%s" % (folder, log))
        else:
            shutil.copyfile(before or built, out)
        have = md5(out)
        right += have == want
        print("  %-22s MD5 %s, the edition's %s: %s -> %s" % (folder, have, want, "THE SAME" if have == want else "DIFFERENT", os.path.relpath(out, g.ROOT)))
        before = out
    return right


def compile_and_link(a, t):
    """steps 1 to 3 -> the linked DLL"""
    src = {}
    for p in l.sources():
        b = os.path.basename(p).rsplit(".", 1)[0]
        if b in src:
            raise Failed("two files are called %s: %s and %s" % (b, src[b], p))
        src[b] = p
    order = facts("object_order.txt")
    if sorted(order) != sorted(src):
        raise Failed("object_order.txt is of another set of files. Only there: %s. Only in src: %s. Twice there: %s" % (
            sorted(set(order) - set(src))[:9] or "none", sorted(set(src) - set(order))[:9] or "none",
            sorted({x for x in order if order.count(x) > 1})[:9] or "none"))
    n = compile_all(src, a.jobs)
    print("compile   %d of %d files, %d s" % (n, len(src), time.time() - t))
    copies = named_copies()
    print("names     %d objects" % len(copies))
    linked, said = link(order, copies)
    print("link      done; %d messages%s" % (len(said), "".join("\n  " + x[:180] for x in said[:12])))
    return linked


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--edition", choices=[x[0] for x in EDITIONS], default=EDITIONS[-1][0])
    ap.add_argument("--no-link", action="store_true")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--runs", type=int, default=20)
    a = ap.parse_args()
    for d in (OBJ, NAMED):
        os.makedirs(d, exist_ok=True)
    out, t = os.path.join(FULL, "eqgfx_dx8.dll"), time.time()
    last = [x[0] for x in EDITIONS].index(a.edition)
    for _, folder, _ in EDITIONS[:last + 1]:
        if os.path.exists(result(folder)):
            os.remove(result(folder))       # this program's own output: no result of an earlier run may stay if a step fails
    if a.no_link:
        linked = os.path.join(FULL, "link.dll")
        if not os.path.exists(linked):
            raise Failed("no link to take: run without --no-link first")
        print("link      the last one, %s" % time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(os.path.getmtime(linked))))
    else:
        linked = compile_and_link(a, t)
    at = stamps(linked, out)
    print("stamps    export table at %#x; %s" % (at, next(x.strip() for x in open(os.path.join(FULL, "header.log")) if "MANIFEST BYTES" in x)))
    want = json.load(open(MANIFEST))["target"]["md5"]
    if md5(out) != want:
        differences(out, a.runs)
    print("editions")
    right = editions(out, want, last)
    print("RESULT: %d of %d outputs equal their editions   (%d s)" % (right, last + 1, time.time() - t))
    return 0 if right == last + 1 else 1


if __name__ == "__main__":
    try:
        with tool_lock("gfx_build"):
            code = main()
    except Failed as ex:
        print("FAIL: %s" % ex)
        code = 2
    if len(sys.argv) == 1:      # started with no arguments, e.g. by a double-click: keep the window open
        try:
            input("\nPress Enter to close")
        except EOFError:
            pass
    sys.exit(code)
