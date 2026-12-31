"""build_main.py -- builds eqmain.dll from the sources with the real linker and libraries, and compares it with the DLL.
A port of gfx_dll's build_gfx.py, without the editions: eqmain.dll has one.

  py -3 build_main.py [--no-link] [--runs N] [--out NAME] [--facts FOLDER] [--src FOLDER] [--force]
  --no-link: take the last link and only do steps 5 and 6. --runs: how many differing places are listed (20)
  --out: a trial of your own, in build/NAME instead of build/full. --facts: take each list this folder
  has from there instead of src/link_facts. --src: the .c / .cpp files of this folder join src/functions, or take the place of the file with the
  same name there; new ones need their line in the object_order.txt of --facts. --force: link although names are open (for a look only; its result is never "the same")
  Started with no arguments at all, e.g. by a double-click, it builds and waits for Enter at the end.

1 compile   every file of src/functions that changed, with tools/link_main.py's compile step, into build/obj (both tools share it)
2 names     copies of the objects src/link_facts/object_names.txt lists. No code or data byte is changed; the kinds of lines are:
              public OBJECT NAME    a static name made visible (an order file cannot name a static, nor another object use it)
              shared OBJECT NAME    a static variable several files have, left to the file that defines it for the DLL
              nostart OBJECT        the start-up entries of such static copies left out: the defining file has them
              start OBJECT          the start-up functions the source gives an address (// 0xADDR _$En) get a visible name of their own,
                                    "_$" and the last six digits of the address: several files have a _$E1
              copy OBJECT NAME      the object's own copy of the shared function or class table NAME left out, with its clean-up code and exception
                                    tables; the name becomes an outside one. The original had one copy where we have one in each file, and the
                                    linker takes the first with all that is tied to it. A function's only definition is refused
              section OBJECT NAME SECTION   the section that holds NAME is called SECTION (it decides where zero-filled data goes)
3 resources RC.EXE makes the .res from src/resources/eqmain_resources.rc
4 link      the real linker, the libraries, no filler: the objects in the order of src/link_facts/object_order.txt, the functions in the
            order of function_order.txt, the exports of eqmain.def
5 stamps    the export table's time stamp, then tools/post_link_manifest.py (eqgame's step, unchanged): time stamp, "Rich" record, place of
            the PE header. The values are in src/link_facts/eqmain_build_record.txt
6 compare   the MD5 of build/full/eqmain.dll with the DLL's, which is in src/link_facts/eqmain_header_manifest.json. If they differ and the
            original eqmain.dll is in this folder, it is read to list the places
Exit 0 = the same MD5; 1 = built, but not the same; 2 = a step failed.
"""
import argparse
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import time

TOOLS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tools")
sys.dont_write_bytecode = True    # no __pycache__ folder next to the tools
sys.path.insert(0, TOOLS)         # this folder's own tools
import link_main as l  # noqa: E402
import quick_verify_main as g  # noqa: E402
import post_link_manifest as plm  # noqa: E402
from util import tool_lock  # noqa: E402

FACTS = os.path.join(g.ROOT, "src", "link_facts")
FULL = os.path.join(g.ROOT, "build", "full")
OWN, OWN_SRC, FORCE = None, None, False  # --facts, --src, --force
TRIED = {}                              # object name -> the object of a file of --src
OBJ, NAMED = l.OBJ, os.path.join(FULL, "named")
MANIFEST = os.path.join(FACTS, "eqmain_header_manifest.json")
RC = os.path.join(g.TOOLCHAIN, "RC.EXE")
LIBS = [os.path.join(g.ROOT, "libs", n) for n in ("SMACKW32.LIB", "WSOCK32.LIB", "WINMM.lib", "ddraw.lib", "dinput8.lib", "KERNEL32.lib", "USER32.lib",
                                               "GDI32.lib", "ADVAPI32.lib", "OLE32.lib", "dxguid.lib", "libcmt.lib", "OLDNAMES.lib", "libcpmt.lib")]
EXPECTED = ("LNK4078", "LNK4070")       # .datz is merged into .data on purpose; the .def names the DLL, the output has a path


class Failed(Exception):
    pass


def fact(name):
    own = OWN and os.path.join(OWN, name)
    return own if own and os.path.exists(own) else os.path.join(FACTS, name)


def facts(name):
    """the lines of a file in src/link_facts; '#' in front starts a comment line"""
    with open(fact(name), encoding="latin1") as f:
        return [x.strip() for x in f if x.strip() and not x.startswith("#")]


def run(cmd, timeout, cwd=None):
    env = dict(os.environ, PATH=g.TOOLCHAIN + ";" + os.environ["PATH"], PYTHONDONTWRITEBYTECODE="1")
    r = subprocess.run(cmd, cwd=cwd or FULL, env=env, capture_output=True, text=True, errors="replace", timeout=timeout, creationflags=0x08000000)
    return r.returncode, (r.stdout + r.stderr).strip()


def obj(b):
    return TRIED.get(b, os.path.join(OBJ, b + ".obj"))


def named_copies(src):
    """object name -> the copy the link takes, for the objects object_names.txt lists"""
    want, out = {}, {}
    for x in facts("object_names.txt"):
        w = x.split()
        if w[0] not in ("public", "shared", "nostart", "start", "section", "copy") or len(w) != {"nostart": 2, "start": 2, "section": 4}.get(w[0], 3):
            raise Failed("object_names.txt: '%s'" % x)
        want.setdefault(w[1], []).append((w[0], w[2:]))
    for b, lines in want.items():
        o = g.Obj(obj(b))
        static = {s[0]: (k, s) for k, s in o.sym.items() if s[2] > 0 and s[4] == 3}
        any_ = {s[0]: (k, s) for k, s in o.sym.items() if s[2] > 0}
        names = {kind: [a[0] for k, a in lines if k == kind] for kind in ("public", "shared")}
        begin = {nm: a for a, nm in re.findall(r"(?m)^// 0x([0-9a-f]{8}) (_\$E\d+)\b", open(src[b], encoding="latin1").read())} if any(k == "start" for k, _ in lines) else {}
        missing = [n for n in begin if n not in static] + [n for n in names["public"] + names["shared"] if n not in static] + [a[0] for k, a in lines if k in ("section", "copy") and a[0] not in any_]
        if missing:
            raise Failed("object_names.txt: %s has no %s" % (b, ", ".join(missing)))
        away = [static[n][0] for n in names["shared"]]
        empty = {o.sym[k][2] - 1 for k in away}
        for i in empty:
            others = [s[0] for k, s in o.sym.items() if s[2] - 1 == i and k not in away and s[0] != o.names[i]]
            if others or not o.sec[i][2] & 0x80:
                raise Failed("object_names.txt: %s: the section of its shared variables holds more: %s" % (b, others))
        entries = {i for i, nm in enumerate(o.names) if nm.startswith(".CRT$X")} if any(k == "nostart" for k, _ in lines) else set()
        called = {o.sym[y][2] - 1 for i in entries for _, y, _ in o.sec[i][1]}
        if not all(o.sec[i][2] & l.COMDAT for i in called):
            raise Failed("object_names.txt: %s: a start-up function is not a section of its own" % b)
        left = {any_[a[0]][1][2] - 1 for k, a in lines if k == "copy"}
        if not left <= o.any:
            raise Failed("object_names.txt: %s: not a copy: %s" % (b, [o.names[i] for i in left - o.any]))
        left |= {i for i, up in l.belongs(o).items() if up in left}
        away += [k for k, s in o.sym.items() if s[2] - 1 in left and s[4] == 2]
        places = {any_[a[0]][1][2] - 1: a[1] for k, a in lines if k == "section"}
        out[b] = os.path.join(NAMED, b + ".obj")
        l.place_obj(obj(b), out[b], places, left, away, (), [static[n][0] for n in names["public"] + list(begin)])
        x = bytearray(open(out[b], "rb").read())
        for n, a in begin.items():
            q = struct.unpack_from("<I", x, 8)[0] + 18 * static[n][0]
            x[q:q + 8] = b"_$" + a[2:].encode()
        head = 20 + struct.unpack_from("<H", x, 16)[0]
        for i in empty | entries | left:     # length 0; a section marked "remove" would still count
            struct.pack_into("<I", x, head + 40 * i + 16, 0)
            struct.pack_into("<H", x, head + 40 * i + 32, 0)
        with open(out[b], "wb") as f:
            f.write(x)
    return out


def resources():
    rc, log = run([RC, "/l", "0x409", "/fo" + os.path.join(FULL, "eqmain.res"), "eqmain_resources.rc"], 60, os.path.join(g.ROOT, "src", "resources"))
    if rc or not os.path.exists(os.path.join(FULL, "eqmain.res")):
        raise Failed("RC.EXE stopped\n" + log)
    return os.path.join(FULL, "eqmain.res")


def link(order, copies, res):
    out = os.path.join(FULL, "link.dll")
    funcs = os.path.join(FULL, "function_order.txt")
    with open(funcs, "w", encoding="latin1") as f:
        f.write("\n".join(facts("function_order.txt")) + "\n")
    with open(os.path.join(FULL, "link.rsp"), "w") as f:
        f.write("\n".join(["/NOLOGO " + ("/FORCE " if FORCE else "") + "/DLL /BASE:0x10000000 /MACHINE:IX86 /NODEFAULTLIB /MERGE:.datz=.data", "/OPT:REF /OPT:ICF",
                           '/ORDER:@"%s"' % funcs, '/MAP:"%s"' % os.path.join(FULL, "eqmain.map"), '/OUT:"%s"' % out,
                           '/IMPLIB:"%s"' % os.path.join(FULL, "eqmain.lib"), '/DEF:"%s"' % fact("eqmain.def")] +
                          ['"%s"' % copies.get(b, obj(b)) for b in order] + ['"%s"' % res] + ['"%s"' % p for p in LIBS]) + "\n")
    if os.path.exists(out):
        os.remove(out)
    rc, log = run([os.path.join(g.TOOLCHAIN, "link.exe"), "@" + os.path.join(FULL, "link.rsp")], 600)
    with open(os.path.join(FULL, "link.log"), "w") as f:
        f.write(log + "\n")
    said = [x for x in log.splitlines() if re.search(r"LNK\d{4}", x) and not any(n in x for n in EXPECTED)]
    if rc or not os.path.exists(out):
        raise Failed("the linker stopped (exit %d), build/full/link.log: %d messages\n%s" % (rc, len(said), "\n".join(x[:200] for x in said[:25] or log.splitlines()[-5:])))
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
    stamp = plm.read_build_record(fact("eqmain_build_record.txt"))[0]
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


def differences(out, runs):
    """where the result differs from the DLL"""
    if not os.path.exists(g.DLL):
        print("  to list the places that differ, put the original eqmain.dll at %s" % g.DLL)
        return
    a, b = open(g.DLL, "rb").read(), open(out, "rb").read()
    print("  size %d, the DLL's %d" % (len(b), len(a)))
    names = sorted((int(m.group(2), 16), m.group(1)) for m in re.finditer(
        r"(?m)^ [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) ", open(os.path.join(FULL, "eqmain.map"), encoding="latin1").read()))
    left, sa, sb = runs, sections(a)[0], sections(b)[0]
    head = min(s[4] for s in sa if s[4])
    parts = [("headers", 0, 0, 0, head, head)] + [(x[0], x[1], x[4], y[4], x[3], y[3]) for x, y in zip(sa, sb)]
    for (n, va, ra, rb, ka, kb), x, y in zip(parts, [None] + sa, [None] + sb):
        n_bytes = min(ka, kb)
        bad = [i for i in range(n_bytes) if a[ra + i] != b[rb + i]] if a[ra:ra + n_bytes] != b[rb:rb + n_bytes] else []
        print("  %-8s %6d bytes differ%s" % (n, len(bad), "" if x is None or x[:4] == y[:4] else
              "; address %#x size %#x raw %#x, the DLL's %#x %#x %#x" % (y[1:4] + x[1:4])))
        last = -9
        for i in bad:
            if i > last + 4 and left:
                left -= 1
                at = g.BASE + va + i
                near = [z for z in names if z[0] <= at][-1:]
                print("      %08x  %s" % (at, "%s+%#x" % (near[0][1], at - near[0][0]) if near and va else ""))
            last = i
    if len(sa) != len(sb):
        print("  %d sections, the DLL's %d" % (len(sb), len(sa)))


def compile_and_link(t):
    """steps 1 to 4 -> the linked DLL"""
    src = {}
    for p in l.sources():
        b = os.path.basename(p).rsplit(".", 1)[0]
        if b in src:
            raise Failed("two files are called %s: %s and %s" % (b, src[b], p))
        src[b] = p
    shared = dict(src)
    for n in sorted(os.listdir(OWN_SRC)) if OWN_SRC else ():
        if n.lower().endswith((".c", ".cpp")):
            b, d = n.rsplit(".", 1)[0], os.path.join(FULL, "tried")
            os.makedirs(d, exist_ok=True)
            src[b] = os.path.join(OWN_SRC, n)
            made, said = l.compile_src(src[b], d)
            if not made:
                raise Failed("%s does not compile\n%s" % (n, said[-600:]))
            TRIED[b] = os.path.join(d, b + ".obj")
            os.replace(made, TRIED[b])
    order = facts("object_order.txt")
    if sorted(order) != sorted(src):
        raise Failed("object_order.txt is of another set of files. Only there: %s. Only in src: %s. Twice there: %s" % (
            sorted(set(order) - set(src))[:9] or "none", sorted(set(src) - set(order))[:9] or "none",
            sorted({x for x in order if order.count(x) > 1})[:9] or "none"))
    with tool_lock("main_build"):       # the objects are everybody's
        n, bad = l.compile_all(list(shared.values()))
    if bad:
        raise Failed("%d files do not compile\n%s" % (len(bad), "\n".join("%s\n%s" % (p, x[-300:]) for p, x in list(bad.items())[:5])))
    print("compile   %d of %d files, %d s%s" % (n, len(src), time.time() - t, "; of --src: " + ", ".join(sorted(TRIED)) if TRIED else ""))
    copies = named_copies(src)
    print("names     %d objects" % len(copies))
    linked, said = link(order, copies, resources())
    print("link      done; %d messages%s" % (len(said), "".join("\n  " + x[:180] for x in said[:12])))
    return linked


def main():
    global FULL, NAMED, OWN, OWN_SRC, FORCE
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--no-link", action="store_true")
    ap.add_argument("--runs", type=int, default=20)
    ap.add_argument("--out", default="full")
    ap.add_argument("--facts")
    ap.add_argument("--src")
    ap.add_argument("--force", action="store_true")
    a = ap.parse_args()
    if not re.fullmatch(r"\w+", a.out) or a.out.lower() == "obj" or (a.force or a.src or a.facts) and a.out == "full":
        raise Failed("--out takes a plain folder name, not obj; --force, --facts and --src need one of their own")
    OWN_SRC = a.src and os.path.abspath(a.src)
    FULL, OWN, FORCE = os.path.join(g.ROOT, "build", a.out), a.facts and os.path.abspath(a.facts), a.force
    NAMED = os.path.join(FULL, "named")
    for d in (OBJ, NAMED):
        os.makedirs(d, exist_ok=True)
    out, t = os.path.join(FULL, "eqmain.dll"), time.time()
    linked = os.path.join(FULL, "link.dll") if a.no_link else compile_and_link(t)
    if not os.path.exists(linked):
        raise Failed("no link to take: %s" % linked)
    stamps(linked, out)
    x, y = hashlib.md5(open(out, "rb").read()).hexdigest(), json.load(open(MANIFEST))["target"]["md5"]
    print("result    MD5 %s, the DLL's %s: %s -> %s (%d s)" % (x, y, "THE SAME" if x == y else "DIFFERENT", os.path.relpath(out, g.ROOT), time.time() - t))
    if x != y:
        differences(out, a.runs)
    return 0 if x == y else 1


if __name__ == "__main__":
    try:
        code = main()
    except Failed as e:
        print("STOPPED: %s" % e)
        code = 2
    if len(sys.argv) == 1:      # started with no arguments, e.g. by a double-click: keep the window open
        try:
            input("\nPress Enter to close")
        except EOFError:
            pass
    sys.exit(code)
