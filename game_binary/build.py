"""build.py -- build TAKPv0.1 from source, then the later editions in order, all inside this folder.

Everything it reads is in this folder:
  src/                 the sources (functions/, include/, link_facts/, lib_dinput8/, import_pieces/, the lists)
  toolchain_matched/   cl / c1 / c1xx / c2 (VC6 SP5 8804 / 8966), link 8447 (+ cvtres, /LIB), RC.EXE, include/ (system
                       headers), libs/ (the libraries + O2.obj)
  libs/crtlib/         the C runtime in eqgame's load order (crt_main.lib, crt_late.lib, crt_include.txt)
  tools/               link.py, compile.py, post_link_manifest.py, apply_layer.py, util.py
  TAKPv0.1/            the .rc + .ico, the build record + header manifest record
  TAKPv1.0/ TAKPv2.0/ TAKPv2.1/   each edition's layer file (v2.0 also its .rc + .ico)
It never reads an eqgame.exe: each output is checked against the md5 its record / layer names.

  py -3 build.py [--edition v0.1|v1.0|v2.0|v2.1] [--no-link] [--jobs N]
  (no --edition = all four editions; started with no arguments at all -- e.g. a double-click -- it builds all four and
  waits for Enter at the end so the window stays open)

  1 link      py -3 tools/link.py all (compiles what changed into build/obj, links; --no-link = use the last link)
  2 copy      the link's exe + map -> build/pipeline/
  3 manifest  py -3 tools/post_link_manifest.py --in <copy> --out TAKPv0.1/eqgame.exe --manifest <record>
  4 editions  py -3 tools/apply_layer.py apply, for each edition after TAKPv0.1 up to --edition (default: all of them):
              TAKPv1.0/eqgame.exe, TAKPv2.0/eqgame.exe (its .rsrc built from TAKPv2.0's .rc + .ico), TAKPv2.1/eqgame.exe
Summary: link counts, manifest bytes, and each output's md5 against its edition's md5.
Every step's full output: build/pipeline/<n>_<step>.txt. Exit 0 = every output built equals its edition; 1 = built, not
all equal; 2 = a step failed, or the link has an unresolved or duplicate symbol.
The first run compiles every source (build/ does not exist yet); later runs compile only what changed.
"""
import argparse
import datetime
import hashlib
import json
import os
import re
import shutil
import sys
import time

FOLDER = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.join(FOLDER, "tools")
sys.dont_write_bytecode = True   # no tools/__pycache__ in the folder; the steps get PYTHONDONTWRITEBYTECODE below
sys.path.insert(0, TOOLS)
from util import run_subprocess, tool_lock

BUILD = os.path.join(FOLDER, "build")
REPORTS = os.path.join(BUILD, "reports")
MANIFEST = os.path.join(FOLDER, "TAKPv0.1", "TAKPv0.1_header_manifest_record.json")
EDITION_CHAIN = ["v0.1", "v1.0", "v2.0", "v2.1"]
PY = sys.executable


def md5_file(p):
    with open(p, "rb") as f:
        return hashlib.md5(f.read()).hexdigest()


def mtime(p):
    return datetime.datetime.fromtimestamp(os.path.getmtime(p)).strftime("%Y-%m-%d %H:%M:%S")


def rel(p):
    return os.path.relpath(p, FOLDER)


def step(outdir, n, name, args, timeout):
    print("[%d] %s: %s" % (n, name, " ".join(rel(a) if os.path.isabs(a) else a for a in args[1:])))
    sys.stdout.flush()
    t0 = time.time()
    r = run_subprocess(args, capture_output=True, text=True, encoding="utf-8", errors="replace", cwd=FOLDER,
                       timeout=timeout, env=dict(os.environ, PYTHONDONTWRITEBYTECODE="1"))
    out = (r.stdout or "") + (r.stderr or "")
    with open(os.path.join(outdir, "%d_%s.txt" % (n, name)), "w", encoding="utf-8") as f:
        f.write(out)
    print("    exit %d in %d s -> %s" % (r.returncode, time.time() - t0, rel(os.path.join(outdir, "%d_%s.txt" % (n, name)))))
    return r.returncode, out


def main():
    ap = argparse.ArgumentParser(
        description="Build TAKPv0.1 from source, then the later editions in order (TAKPv1.0, TAKPv2.0, TAKPv2.1).",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""examples:
  build.py                     all four editions (also what a double-click does; it then waits for Enter)
  build.py --edition v1.0      TAKPv0.1 and TAKPv1.0 only
  build.py --edition v0.1      TAKPv0.1 only
  build.py --no-link           all four, reusing the last compile + link (only the post-link steps run again)
  build.py --jobs 16           all four, 16 compiles at a time

results:
  TAKPv0.1/eqgame.exe ... TAKPv2.1/eqgame.exe, each checked against its edition's md5;
  the last line says how many equal ("RESULT: 4 of 4 outputs equal their editions").
  Objects, the link's files and every step's log go to build/ (build/pipeline/<n>_<step>.txt).
  The first run compiles every source; later runs compile only what changed. Deleting build/ forces a full rebuild.

exit code: 0 = every edition built equals its md5; 1 = built, not all equal; 2 = a step failed.""")
    ap.add_argument("--edition", choices=EDITION_CHAIN, default="v2.1",
                    help="the last edition to build: TAKPv0.1 is always built first, then each later edition in turn up "
                         "to this one (default v2.1 = all four)")
    ap.add_argument("--no-link", action="store_true",
                    help="skip compiling and linking; reuse the last link's build/eqgame.exe + map")
    ap.add_argument("--jobs", type=int, default=8, help="how many sources to compile at a time (default 8)")
    a = ap.parse_args()
    outdir = os.path.join(BUILD, "pipeline")
    os.makedirs(outdir, exist_ok=True)
    os.makedirs(REPORTS, exist_ok=True)
    started = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    print("build started %s in %s, up to TAKP%s" % (started, FOLDER, a.edition))
    summary = []

    # 1 link
    rule = []   # the link stays at 0 unresolved / 0 duplicate symbols, else exit 2
    if a.no_link:
        try:
            with open(os.path.join(REPORTS, "link_report.json"), encoding="utf-8") as f:
                lr = json.load(f)
            nu, nd = lr.get("unresolved_symbols"), lr.get("duplicate_symbols")
        except (OSError, ValueError):
            nu = nd = None
        summary.append("link       skipped (--no-link); the last link's report (%s): unresolved %s | duplicates %s"
                       % (lr.get("finished") if nu is not None else "not readable", nu, nd))
        if nu is None or nu or nd:
            rule.append("the last link: unresolved %s, duplicates %s" % (nu, nd))
    else:
        rc, out = step(outdir, 1, "link", [PY, os.path.join(TOOLS, "link.py"), "all", "--jobs", str(a.jobs)], 7200)
        m = re.search(r"linker exit (-?\d+) in \d+ s \| unresolved (\d+) \| duplicates (\d+)", out)
        mc = re.search(r"compiled (\d+) in \d+ s \| failures (\d+)", out)
        if rc != 0 or not m:
            print("FAIL: the link step did not finish (no 'linker exit' line); see build/pipeline/1_link.txt")
            return 2
        if mc:
            summary.append("compile    %s compiled, %s failures" % mc.groups())
        summary.append("link       linker exit %s | unresolved %s | duplicates %s" % m.groups())
        if int(m.group(2)) or int(m.group(3)):
            rule.append("this run's link: unresolved %s, duplicates %s" % (m.group(2), m.group(3)))

    # 2 copy
    exe_src, map_src = os.path.join(BUILD, "eqgame.exe"), os.path.join(BUILD, "eqgame.map")
    exe, mapf = os.path.join(outdir, "eqgame_link.exe"), os.path.join(outdir, "eqgame_link.map")
    if not os.path.exists(exe_src):
        print("FAIL: no linked exe at %s (run without --no-link first)" % rel(exe_src))
        return 2
    with tool_lock("link", what="build.py (copying the exe + map)"):
        exe_time = mtime(exe_src)
        shutil.copy2(exe_src, exe)
        shutil.copy2(map_src, mapf)
    print("[2] copy: the link's exe (written %s) + map -> %s" % (exe_time, rel(exe)))
    if not a.no_link and exe_time < started:
        print("FAIL: the copied exe was written before this run started -- not this run's link")
        return 2
    summary.append("link exe   written %s, md5 %s" % (exe_time, md5_file(exe)))

    # 3 manifest -> TAKPv0.1/eqgame.exe
    v01 = os.path.join(FOLDER, "TAKPv0.1", "eqgame.exe")
    if os.path.exists(v01):
        os.remove(v01)   # this run's own output from an earlier run: never leave a stale result
    rc, out = step(outdir, 3, "manifest", [PY, os.path.join(TOOLS, "post_link_manifest.py"), "--in", exe, "--out", v01,
                                           "--manifest", MANIFEST], 600)
    m = re.search(r"MANIFEST BYTES: (\d+) written by the manifest; (\d+) header bytes moved", out)
    if rc == 2 or not m or not os.path.exists(v01):
        print("FAIL: the manifest step did not apply; see build/pipeline/3_manifest.txt")
        return 2
    summary.append("manifest   %s bytes written by the manifest (+ %s header bytes of the link's own moved)" % m.groups())

    # the outputs: TAKPv0.1 against the build record's target md5, each later edition against its layer's result md5
    with open(MANIFEST, encoding="utf-8") as f:
        target = json.load(f)["target"]
    want = [("TAKPv0.1", target["md5"])]
    h = md5_file(v01)
    n_eq = int(h == target["md5"])
    summary.append("output     %-9s ours %s | edition %s | equal %s -> %s" % ("TAKPv0.1", h, target["md5"],
                                                                              h == target["md5"], rel(v01)))

    # 4 editions: each layer in turn up to --edition, through apply_layer.py
    prev, failed = v01, h != target["md5"]
    for ed in EDITION_CHAIN[1:EDITION_CHAIN.index(a.edition) + 1]:
        name = "TAKP" + ed
        layer = os.path.join(FOLDER, name, name + "_layer.json")
        out_exe = os.path.join(FOLDER, name, "eqgame.exe")
        if os.path.exists(out_exe):
            os.remove(out_exe)   # never leave an earlier run's result behind
        with open(layer, encoding="utf-8") as f:
            w = json.load(f)["result"]["md5"]
        want.append((name, w))
        if failed:
            summary.append("output     %-9s not built (an earlier edition is not equal) | edition %s | equal False" % (name, w))
            continue
        rc, _ = step(outdir, 4, "edition_" + ed, [PY, os.path.join(TOOLS, "apply_layer.py"), "apply", "--base", prev,
                                                  "--layer", layer, "--out", out_exe], 600)
        h = md5_file(out_exe) if rc == 0 and os.path.exists(out_exe) else None
        eq = h == w
        n_eq += eq
        summary.append("output     %-9s ours %s | edition %s | equal %s%s" % (name, h or "not built", w, eq,
                                                                            " -> " + rel(out_exe) if h else ""))
        failed = not eq
        prev = out_exe

    print("\nSUMMARY (started %s)" % started)
    for s in summary:
        print("  " + s)
    print("RESULT: %d of %d outputs equal their editions" % (n_eq, len(want)))
    if rule:
        print("FAIL (the link stays at 0 unresolved / 0 duplicate symbols): " + "; ".join(rule))
        return 2
    return 0 if n_eq == len(want) else 1


if __name__ == "__main__":
    try:
        rc = main()
    except Exception:
        import traceback
        traceback.print_exc()
        rc = 2
    if len(sys.argv) == 1:   # started with no arguments (e.g. a double-click): keep the window open to show the result
        try:
            input("\nPress Enter to close")
        except EOFError:
            pass
    sys.exit(rc)
