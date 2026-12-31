#!/usr/bin/env py -3
"""link.py -- compile every source and link them.

Purpose: compile, link, and report the linker's own unresolved / duplicate symbol lists.
The image it writes becomes TAKPv0.1 after the post-link manifest (post_link_manifest.py; build.py checks the md5).

  py -3 tools/link.py compile [--jobs 8]      compile every source file
                                                   (compile.py: /O1 /MT /Gy /GX + the file's own
                                                   // COMPILE_FLAGS, /I = workspace include/) -> build/obj/;
                                                   resumable (skips an object newer than its source)
  py -3 tools/link.py link                 link the objects + toolchain_matched/libs with link 8447;
                                                   sort every unresolved / duplicate symbol by what its target is
                                                   -> build/reports/link_report.json + .md
  py -3 tools/link.py all                  both

Declared data: make_declared_data() writes build/declared_data.cpp, one definition for each g_0x datum a header
declares with C++ linkage (`extern T g_0xADDR;`, not extern "C"), and links its object in; with no such
declaration it writes nothing and links nothing extra.
READ-ONLY for the sources: writes only under build/ (the objects, the link's outputs and build/reports/).
"""
import os
import re
import sys
import json
import time
import argparse
import datetime
import collections
import concurrent.futures

sys.dont_write_bytecode = True   # no tools/__pycache__ when run directly, not through build.py

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(TOOLS, ".."))
sys.path.insert(0, TOOLS)
WS = ROOT   # every input below is in this folder
FUN = os.path.join(WS, "src", "functions")
INC = os.path.join(WS, "src", "include")
BUILD = os.path.join(WS, "build")
OBJ = os.path.join(BUILD, "obj")
REPORTS = os.path.join(BUILD, "reports")
LIBDIR = os.path.join(ROOT, "toolchain_matched", "libs")   # the 16 libraries + O2.obj (md5-identical to the project's lib_files, checked)
LINKER = os.path.join(ROOT, "toolchain_matched", "link.exe")   # = the project link's link 8447, md5 24323f3e
LIBS = ["libcmt.lib", "libcpmt.lib", "OLDNAMES.LIB", "SHELL32.LIB", "ADVAPI32.LIB", "mss32.lib", "WINMM.LIB", "USER32.LIB",
        "GDI32.LIB", "OLE32.LIB", "WSOCK32.LIB", "dinput8.lib", "dxguid.lib", "IMM32.LIB", "KERNEL32.LIB",
        "libcmt_RTM8168.lib"]   # mss32.lib = hint-correct, user; dxguid.lib + libcmt_RTM8168.lib: the rest of lib_files' libraries (user, last so libcmt.lib keeps precedence)
# dxguid.lib right after dinput8.lib (eqgame's .rdata has the DirectInput
# formats, then the 7 GUIDs (test t15_dinput); after the C runtime library it put 4,056 B of runtime .rdata between
# them. dxguid is GUID data only, not an import library, so the import-descriptor order above is unchanged.
# import libs in eqgame's import-descriptor order (was KERNEL32 USER32 GDI32 SHELL32 IMM32 WINMM mss32 WSOCK32 OLE32 dinput8)
EXTRA_OBJS = ["O2.obj"]   # Miles cleanup.obj (Rich entry 7)
# Resources (TAKPv0.1's .rsrc from source, the step proved
# byte-identical (2,464 B): RC.EXE 5.00.1641.1 /l 0x409 compiles the .rc (+ its .ico, same folder) into a .res, which
# the link turns into .rsrc through cvtres (same cvtres in the linker's folder as in compilers/toolchain_matched).
RC_EXE = os.path.join(ROOT, "toolchain_matched", "RC.EXE")
RC_DIR = os.path.join(ROOT, "TAKPv0.1")
RC_FILE = "TAKPv0.1_resources.rc"
RES_MD5 = "0a5bcbf9ce6a"   # the proven .res (EVIDENCE #3, rc_test2): md5 prefix


def make_res():
    """Compile TAKPv0.1's .rc into BUILD/takpv01.res; return its path (None, with a message, if rc fails)."""
    import hashlib
    from util import run_subprocess
    res = os.path.join(BUILD, "takpv01.res")
    if os.path.exists(res):
        os.remove(res)
    r = run_subprocess([RC_EXE, "/l", "0x409", "/fo", res, RC_FILE], capture_output=True, text=True, cwd=RC_DIR, timeout=300)
    if r.returncode != 0 or not os.path.exists(res):
        print("rc failed (exit %d): %s" % (r.returncode, ((r.stdout or "") + (r.stderr or "")).strip()[-400:]))
        return None
    h = hashlib.md5(open(res, "rb").read()).hexdigest()
    print("resources: %s -> %s (%d B, md5 %s%s)" % (RC_FILE, res, os.path.getsize(res), h[:12],
                                                   "" if h.startswith(RES_MD5) else "; NOT the proven .res " + RES_MD5))
    return res
# --opt (the link's /OPT values. Default was the first link's NOREF + NOICF (every copy
# kept, nothing folded). With --opt the link writes tagged outputs (eqgame_opt_<values>.exe / .map / .rsp,
# link_output_opt_<values>.txt, reports/link_report_opt_<values>.*).
OPT_FLAGS = "/OPT:REF /OPT:ICF"   # REF drops 0 functions here, 256 / 256 imports; ICF: eqgame was linked with folding
OUT_TAG = ""
# objects moved to the FIRST object position of link.rsp. link 8447's identical-code fold keeps, per group, the copy that
# sorts first in ONE array of every kept code COMDAT, built in input order (117 / 117 and 118 / 118 checks), so
# one object's position decides survivors such as the xor-eax set (0x00413b14), the ret group (0x0043777e) and the
# 0x00402460 dtor that 0x0058c480's Collection1_res folds with. A SETTING, not a fixed fact: re-tune it
# when the object set changes (a few real links + a one-line edit here). Only side-effect-free objects belong here
# (no plain data, no pick-any COMDAT, no undefined external). --object-first overrides the list (test links; "none" =
# no move).
OBJECT_FIRST = ["0x00550309_mp3manager_getmusicplaylistcount.obj"]
# steering twins kept alive by /INCLUDE. A twin is a link-steering item: a
# differently named, byte- and relocation-identical copy of a compiler-made function, emitted at eqgame's place, so link
# 8447's identical-code fold can keep it (and point the real name at it). /OPT:REF drops an unreferenced twin BEFORE the fold
# (measured on 13 twins), so each one is listed here. The /INCLUDE lines come after the UI member keys, so they do
# not change the member load order. A SETTING, re-tuned with OBJECT_FIRST; --steering-keep overrides it (test links).
STEERING_KEEP = [
    "?twin@tu_context_005a1650@@QAEPAXI@Z",
    "?twin@tu_context_005a2220@@QAEPAXI@Z",
    "?twin@tu_context_005a6c00@@QAEPAXI@Z",
    "?key@dtor_ArrayClass_SListWndColumn_key@@QAEXXZ",
    "?key@dtor_TabArray_key@@QAEXXZ",
    "?key@dtor_StyledTextElement_2d0_key@@QAEXXZ",
    "?key@dtor_Blk2_key@@QAEXXZ",
    "?key@dtor_ContArr_key@@QAEXXZ",
    "?key@dtor_ArrayClass2_stub_0x0058a1c0_key@@QAEXXZ",
    "?key@tu_context_0059cbf0_1@@QAEXXZ",
    "?key@tu_context_0059d770_1@@QAEXXZ",
    "?twin@tu_context_00596f00@@QAEPAXI@Z",
]
# --order: a TEST link with an /ORDER file of every function name in the
# name map, by its eqgame address (ties by name), to measure whether compiler-made copies (??_G, inline copies) then
# sit at their own address. Adds "_order" to the output tag (tagged outputs as with --opt).
ORDER = True   # every default link uses the /ORDER file; --order makes a tagged test link
# --order-crt: --order plus the C runtime's code symbols at their eqgame addresses, from the
# C runtime map (each libcmt / libcmt_RTM8168 / libcpmt code section found in eqgame with relocation slots masked;
# measured). Adds "_crt" after "_order" in the output tag. Names the map shows that the name map
# already has are not repeated. Non-COMDAT sections (the .asm members) cannot be ordered: the linker warns and ignores them.
ORDER_CRT = False
CRT_MAP = os.path.join(ROOT, "libs", "crt_map.json")   # test option --order-crt only; not in this folder
# The C runtime as objects in eqgame's order: the 233 members written out of libcmt / libcpmt unchanged
# ("Placement by object order": 430 / 432 code sections in eqgame's order in that
# test), listed in order.json's order after the source objects and before the libraries (the libraries stay, for
# anything else). Object order also places the .asm members, which /ORDER cannot. A TEST option
# (--crt-objects, tag _crtobj): objects always come before library content, so this form cannot put import thunks
# before / inside the C runtime.
# --crt-library = a test link with libcmt as a library only (the form before), tag _crtlib.
CRT_OBJECTS = False
CRT_OBJ_DIR = os.path.join(ROOT, "libs", "crt_objects")   # test option --crt-objects only; not in this folder
# The C runtime from a library, its members loaded in eqgame's order by /INCLUDE lines, in EVERY link. /INCLUDE
# order sets a library's load order, and a thunk lands by load order. crt_main.lib = the 233 members minus access /
# strupr / mkdir / memicmp, searched right after IMM32.LIB; crt_late.lib (those 4) right after KERNEL32.LIB; libcmt.lib /
# libcpmt.lib left out (the 233 members cover them, measured). Measured with --opt REF,ICF: eqgame's 35
# thunks, the C runtime and the RtlUnwind thunk in eqgame's order, 668 / 694 runtime gaps. crt_include.txt holds no
# /INCLUDE for ??1type_info / __tell (an /INCLUDE keeps its symbol under REF and would hide two gaps: /GR and
# _tell's caller). Every input lives in libs/crtlib/.
CRT_INCLUDE = True
CRT_INC_DIR = os.path.join(ROOT, "libs", "crtlib")
# --crt-include-file FILE: a TEST link reading another /INCLUDE list instead
# of crtlib/crt_include.txt; tag _crtinc_<file stem>.
CRT_INC_FILE = os.path.join(CRT_INC_DIR, "crt_include.txt")
# --order-data OBJ: --order plus data. OBJ is a data object
# compiled in a sandbox (e.g. a <Class>_data.cpp copy with __declspec(selectany), via `compile --root`); in this test link it
# replaces the source object of the same file name, and every external g_0x<addr> data name it defines goes in the order
# file at that eqgame address (only COMDAT data can be ordered: a plain global gets LNK4065). Repeatable. Adds "_data" to the
# output tag (tagged outputs).
ORDER_DATA = []
# --order-data also orders every data name the source audit's records give exactly one eqgame data
# address: named data (the "checked" relocations), string literals ??_C@ and FP constants __real@ (the "verified" ones;
# both are "pick any" COMDATs already), vtables ??_7 (pick-any COMDATs). Import slots (__imp_) are the linker's, left out.
# Data range = TAKPv0.1's .rdata start .. .rsrc start (its .rdata / .data equal TAKPv22's, which the audit reads: 0
# differing bytes).
DATA_LO, DATA_HI = 0x005E3000, 0x0080D000
# --order-map FILE: extra "0xADDR symbol" lines for the --order-data order file (a literal the
# data placement sandbox creates has no eqgame address in the audit records yet). Needs --order-data.
ORDER_MAP = []
# --ui-lib FILE (test links only): eqgame linked its UI code (0x0056e060..0x005c5f2f) from a
# library searched after dinput8.lib, so the UI's code and data come after the plain DirectInput
# records / formats. FILE = '0xADDR object.obj KEYSYMBOL' lines in load order: those objects go into BUILD/ui_sandbox.lib
# (searched right after dxguid.lib), loaded in FILE's order by /INCLUDE, and the UI regions are left out of the order
# file (placed by load order). A sandbox link; also without --order-data (then the link is the
# normal one + the UI library, and only the UI code is left out of the order file).
# EVERY link: the UI library is built AT LINK TIME
# (UI_AUTO) from the link's own objects -- every function object with an address in UI_TEXT, in address order, plus
# 51 UI data files at their positions (names + positions from UI_DATA_MEMBERS; a data file listed there just before the
# first UI function of its class folder) -- each member keyed by a symbol only it defines (first such code symbol, else
# first such symbol; a key other members also define loads the wrong member, measured: 0x00578880 +320,656 B), so a
# rename / retire in the UI region cannot break the link. The list used is written to BUILD/ui_members<tag>.txt.
# `--ui-lib FILE` replaces it with FILE's list (tag _uilib).
UI_AUTO = "auto"
UI_DATA_MEMBERS = os.path.join(ROOT, "src", "ui_members.txt")
UI_LIB = UI_AUTO
UI_TEXT = (0x0056E060, 0x005C5F30)
# data left to load order: none (measured: load order over one-object-per-function members does not give
# eqgame's UI vtable / .data order -- 72 .rdata drift changes vs 51 ordered; the UI's data stays in the order file and
# the DirectInput formats become orderable instead). Was ((0x005EA91C, 0x005EBEB0), (0x0062A790, 0x0062C43C)).
UI_DATA = ()
UI_KEEP = []   # UI-region data names left out of the order file: still kept by /INCLUDE on REF links
# --lib-sub NAME=PATH (sandbox only, with --order-data): library NAME on the link line replaced by PATH, e.g. the
# data placement sandbox's dinput8.lib whose dilib1 / dilib2 are written again with orderable formats (dilibfix.py)
LIB_SUB = []
# --order-cut LO:HI (sandbox only, with --order-data): data names with an eqgame address in [LO, HI) left out of the
# order file (placed by object order; still /INCLUDE'd on REF links) -- e.g. to test object order after compiler statics
# (SEH scope tables) that /ORDER cannot name
ORDER_CUT = []
# --extra-obj PATH (sandbox only, with --order-data): an extra link input, e.g. the data placement sandbox's
# symbols-only weak-alias object (aliasobj.py)
EXTRA_SB = []
# Data placement in every link:
# every link object's g_0x data names in the order file (+ /INCLUDE on REF links, /MERGE:.datz=.data: the sources put
# game zero-fill data in .datz$<address> sections, so without the merge the image gets a 5th section),
# the literal names of data_placement/order_map.txt, dinput8.lib rebuilt with src/lib_dinput8's two C++ members (the
# DirectInput formats orderable, dilibfix.py) and COPIES of the objects with an SEH scope table whose static leader is
# made the public `_g_0x<eqgame address>` (scopefix.py; /ORDER cannot name a static).
# An explicit --order-data link (the sandbox) does its own; --no-data-placement makes a tagged test link without it.
DATA_PLACEMENT = True
DP_ORDER_MAP = os.path.join(ROOT, "src", "order_map.txt")
DINPUT8_SRC = os.path.join(WS, "src", "lib_dinput8")
DINPUT8_MEMBERS = {"obj\\i386\\dilib1.obj": "dilib1_sb", "obj\\i386\\dilib2.obj": "dilib2_sb"}
# Link facts: the
# build reads no eqgame image and no audit report. The names / addresses it orders by are checked-in facts in
# src/link_facts/ (a --root sandbox reads <root>/../link_facts/); the audit keeps producing its reports as a CHECK, and a
# change to the facts is an explicit, reviewed edit. scope_tables.txt: object, its static $T scope-table leader, the
# public name; data_order.txt: data name -> eqgame address; name_va.txt: name -> eqgame address (+ kind).
def link_facts(name):
    return os.path.join(os.path.dirname(FUN), "link_facts", name)


def _fact_lines(name):
    with open(link_facts(name), encoding="utf-8") as f:
        return [ln.split() for ln in f if ln.strip() and not ln.startswith("#")]


_SCOPE_FACTS = {}


def _scope_facts():
    if not _SCOPE_FACTS:
        for o, tname, new in _fact_lines("scope_tables.txt"):
            _SCOPE_FACTS.setdefault(o.lower(), {})[tname] = new
    return _SCOPE_FACTS


def scope_patch(path, b):
    """scopefix.py's step: in a copy of the object, each SEH scope table's static `$T<n>` leader becomes the public
    `_g_0x<its eqgame address>` (found by its bytes: -1, then the function's eqgame address + each handler label's
    offset) and its associative COMDAT a plain SELECT_ANY one (an associative COMDAT cannot be ordered: LNK4065).
    The names come from src/link_facts/scope_tables.txt (no eqgame read). The image's bytes are unchanged.
    Returns (new bytes, [new names])."""
    import struct
    b = bytearray(b)
    ns = struct.unpack_from("<H", b, 2)[0]
    sp, nsym = struct.unpack_from("<II", b, 8)
    oh = struct.unpack_from("<H", b, 16)[0]
    st = sp + 18 * nsym
    secs = [struct.unpack_from("<8sIIIIIIHHI", b, 20 + oh + 40 * i) for i in range(ns)]
    syms, i = [], 0
    while i < nsym:
        e = b[sp + 18 * i:sp + 18 * i + 18]
        nm = (bytes(b[st + struct.unpack_from("<I", e, 4)[0]:]).split(b"\0")[0] if e[:4] == b"\0\0\0\0"
              else bytes(e[:8]).rstrip(b"\0")).decode("latin-1")
        syms.append((i, nm, struct.unpack_from("<h", e, 12)[0], struct.unpack_from("<I", e, 8)[0], e[16]))
        i += 1 + e[17]
    facts = _scope_facts().get(os.path.basename(path).lower(), {})   # link facts: the names, no eqgame read
    new_names = []
    for k, nm, sec, val, cls in syms:
        if cls != 3 or not nm.startswith("$T") or sec <= 0 or nm not in facts:
            continue
        s = secs[sec - 1]
        if s[0].rstrip(b"\0") != b".rdata" or not s[9] & 0x1000:
            continue
        new = facts[nm]
        off = len(b) - st
        assert struct.unpack_from("<I", b, st)[0] == len(b) - st, "string table not at the end of %s" % path
        b += new.encode("ascii") + b"\0"
        struct.pack_into("<I", b, st, len(b) - st)
        e = sp + 18 * k
        b[e:e + 8] = struct.pack("<II", 0, off)
        b[e + 16] = 2   # IMAGE_SYM_CLASS_EXTERNAL
        for kk, nm2, sec2, _v2, cls2 in syms:
            if nm2 == ".rdata" and sec2 == sec and cls2 == 3:
                a = sp + 18 * (kk + 1)
                _num, sel = struct.unpack_from("<HB", b, a + 12)
                if sel == 5:
                    struct.pack_into("<HB", b, a + 12, 0, 2)
        new_names.append(new)
    return bytes(b), new_names


def build_dinput8():
    """dinput8.lib with its dilib1 / dilib2 members replaced by src/lib_dinput8's C++ (compiled like every source);
    returns the library's path, None (with a message) on failure"""
    import compile as qv   # was quick_verify (the folder's own compile step, tools/compile.py)
    from util import run_subprocess
    odir = os.path.join(BUILD, "lib_dinput8")
    os.makedirs(odir, exist_ok=True)
    qv.SRC_INCLUDE = _SNAP_INC or INC
    objs = []
    for stem in DINPUT8_MEMBERS.values():
        obj = os.path.join(odir, stem + ".obj")
        ok, out = qv.compile_o1(os.path.join(DINPUT8_SRC, stem + ".cpp"), obj)
        if not ok or not os.path.exists(obj):
            print("dinput8: compiling %s failed: %s" % (stem, (out or "").strip()[-300:]))
            return None
        objs.append(obj)
    lib = os.path.join(BUILD, "dinput8_ws%s.lib" % OUT_TAG)
    if os.path.exists(lib):
        os.remove(lib)
    r = run_subprocess([LINKER, "/LIB", "/NOLOGO", "/OUT:" + lib, os.path.join(LIBDIR, "dinput8.lib")]
                       + ["/REMOVE:" + m for m in DINPUT8_MEMBERS] + objs, capture_output=True, text=True,
                       cwd=BUILD, timeout=600)
    if not os.path.exists(lib):
        print("dinput8: building the library failed: %s" % ((r.stdout or "") + (r.stderr or "")).strip()[-300:])
        return None
    return lib


def dp_prepare(objs):
    """DATA_PLACEMENT for a link without --order-data: scope-table copies, the data order inputs, dinput8.lib.
    Returns the link's object list (None on failure)."""
    global ORDER_DATA
    sdir = os.path.join(BUILD, "scopefix")
    os.makedirs(sdir, exist_ok=True)
    out, fixed = [], []
    for o in objs:
        if re.match(r"0x[0-9a-fA-F]{8}_.*\.obj$", os.path.basename(o)):
            b = open(o, "rb").read()
            if b"$T" in b and b"__except_handler3" in b:
                nb, names = scope_patch(o, b)
                if names:
                    p = os.path.join(sdir, os.path.basename(o))
                    with open(p, "wb") as f:
                        f.write(nb)
                    out.append(p)
                    fixed += names
                    continue
        out.append(o)
    ORDER_DATA = [o for o in out if o.lower().endswith(".obj")]
    have = set(s for _a, s in ORDER_MAP)
    n_map = 0
    for line in open(DP_ORDER_MAP, encoding="utf-8"):
        p = line.split()
        if len(p) >= 2 and p[0].lower().startswith("0x") and p[1] not in have:
            ORDER_MAP.append((int(p[0], 16), p[1]))
            have.add(p[1])
            n_map += 1
    lib = build_dinput8()
    if lib is None:
        return None
    LIB_SUB.append(("dinput8.lib", lib))
    print("data placement: %d objects' data names ordered, %d order-map names, scope tables named in %d copies (%s), "
          "dinput8.lib -> %s" % (len(ORDER_DATA), n_map, len(fixed), ", ".join(fixed), os.path.basename(lib)))
    return out


def audit_data_names():
    """(eqgame address, symbol) for every data symbol with exactly one eqgame data address: src/link_facts/data_order.txt
    (frozen from the audit's records; the build reads no audit report)."""
    return [(int(a, 16), s) for a, s in _fact_lines("data_order.txt")]


def coff_data_names(obj):
    """(eqgame address, symbol) for each external symbol OBJ defines in a non-code section whose name is g_0x<8 hex>."""
    import struct
    b = open(obj, "rb").read()
    nsec, symptr, nsym, opthdr = struct.unpack_from("<H", b, 2)[0], *struct.unpack_from("<II", b, 8), struct.unpack_from("<H", b, 16)[0]
    chars = [struct.unpack_from("<I", b, 20 + opthdr + 40 * i + 36)[0] for i in range(nsec)]
    strtab = symptr + 18 * nsym
    rows = []
    i = 0
    while i < nsym:
        e = b[symptr + 18 * i:symptr + 18 * i + 18]
        if e[:4] == b"\0\0\0\0":
            o = strtab + struct.unpack_from("<I", e, 4)[0]
            name = b[o:b.index(b"\0", o)].decode("ascii", "replace")
        else:
            name = e[:8].rstrip(b"\0").decode("ascii", "replace")
        sec, cls, naux = struct.unpack_from("<h", e, 12)[0], e[16], e[17]
        m = re.match(r"^\??_?g_0x([0-9a-f]{8})(?:@|$)", name)
        if cls == 2 and sec > 0 and not (chars[sec - 1] & 0x20) and m:
            rows.append((int(m.group(1), 16), name))
        i += 1 + naux
    return rows


def coff_common_names(obj):
    """every name OBJ defines as a C common (external, section 0, value = size > 0)"""
    import struct
    b = open(obj, "rb").read()
    if b[:2] == b"\0\0":
        return set()
    symptr, nsym = struct.unpack_from("<II", b, 8)
    strtab = symptr + 18 * nsym
    out, i = set(), 0
    while i < nsym:
        e = b[symptr + 18 * i:symptr + 18 * i + 18]
        val, sec = struct.unpack_from("<Ih", e, 8)
        if e[16] == 2 and sec == 0 and val > 0:
            if e[:4] == b"\0\0\0\0":
                o = strtab + struct.unpack_from("<I", e, 4)[0]
                out.add(b[o:b.index(b"\0", o)].decode("ascii", "replace"))
            else:
                out.add(e[:8].rstrip(b"\0").decode("ascii", "replace"))
        i += 1 + e[17]
    return out


ORDER_DATA_NAMES = []   # the data names of the last order file (--order-data)


def coff_defined_data(path):
    """every external symbol an object DEFINES in a section that is not code"""
    import struct
    b = open(path, "rb").read()
    if b[:2] == b"\0\0":   # an import object / anonymous object: nothing to keep here
        return set()
    ns = struct.unpack_from("<H", b, 2)[0]
    symptr, nsym = struct.unpack_from("<II", b, 8)
    oh = struct.unpack_from("<H", b, 16)[0]
    chars = [struct.unpack_from("<I", b, 20 + oh + 40 * i + 36)[0] for i in range(ns)]
    strtab = symptr + 18 * nsym
    out, i = set(), 0
    while i < nsym:
        e = b[symptr + 18 * i:symptr + 18 * i + 18]
        sec, cls, naux = struct.unpack_from("<h", e, 12)[0], e[16], e[17]
        if cls == 2 and 0 < sec <= ns and not (chars[sec - 1] & 0x20):
            if e[:4] == b"\0\0\0\0":
                o = strtab + struct.unpack_from("<I", e, 4)[0]
                out.add(b[o:b.index(b"\0", o)].decode("ascii", "replace"))
            else:
                out.add(e[:8].rstrip(b"\0").decode("ascii", "replace"))
        i += 1 + naux
    return out


def coff_externals(path):
    """[(name, is_code)] for every external symbol an object defines in a section of its own, in symbol-table order"""
    import struct
    b = open(path, "rb").read()
    if b[:2] == b"\0\0":
        return []
    ns = struct.unpack_from("<H", b, 2)[0]
    symptr, nsym = struct.unpack_from("<II", b, 8)
    oh = struct.unpack_from("<H", b, 16)[0]
    chars = [struct.unpack_from("<I", b, 20 + oh + 40 * i + 36)[0] for i in range(ns)]
    strtab = symptr + 18 * nsym
    out, i = [], 0
    while i < nsym:
        e = b[symptr + 18 * i:symptr + 18 * i + 18]
        sec, cls, naux = struct.unpack_from("<h", e, 12)[0], e[16], e[17]
        if cls == 2 and 0 < sec <= ns:
            if e[:4] == b"\0\0\0\0":
                o = strtab + struct.unpack_from("<I", e, 4)[0]
                name = b[o:b.index(b"\0", o)].decode("ascii", "replace")
            else:
                name = e[:8].rstrip(b"\0").decode("ascii", "replace")
            out.append((name, bool(chars[sec - 1] & 0x20)))
        i += 1 + naux
    return out


def ui_members_auto(objs):
    """the UI library's members from the link's objects -- [('0xADDR', object.obj, KEY)] in load order
    (see UI_AUTO above). None (with a message) if a member defines no symbol."""
    rows = []
    for o in objs:
        m = re.match(r"0x([0-9a-fA-F]{8})_", os.path.basename(o))
        if m and UI_TEXT[0] <= int(m.group(1), 16) < UI_TEXT[1]:
            rows.append((int(m.group(1), 16), 0, os.path.basename(o).lower(), o))
    by = {os.path.basename(o).lower(): o for o in objs}
    skipped = []
    for ln in open(UI_DATA_MEMBERS, encoding="utf-8"):
        p = ln.split()
        if len(p) >= 2 and p[0].lower().startswith("0x") and not p[1].lower().startswith("0x"):
            o = by.get(p[1].lower())
            if o is None:
                skipped.append(p[1])
            else:
                rows.append((int(p[0], 16), -1, p[1].lower(), o))
    rows.sort()
    ex = {o: coff_externals(o) for _a, _k, _b, o in rows}
    cnt = collections.Counter(n for o in ex for n in set(x for x, _c in ex[o]))
    out, shared = [], []
    try:   # the name map's VA for each symbol, to prefer the member's own-address function as its key
        nmva = {s: int(a_, 16) for a_, _k, s in _fact_lines("name_va.txt")}   # link facts (no audit report)
    except OSError:
        nmva = {}
    changed = []
    for a, _k, _b, o in rows:
        # a `?tu_context_` helper is never the key (as the key, /INCLUDE kept it in
        # the exe); the member's next unique code symbol, else its first non-helper code symbol (the real function)
        # a `_g_ctx_pad*` pad is never the key either (as the key,
        # /INCLUDE kept all 31 pads in the exe; eqgame has none). The pads stay in the source where the main needs them.
        live = [(n, c) for n, c in ex[o] if not n.startswith(DEDEFINE_DEAD)]   # a de-defined copy is never the key
        cand = [(n, c) for n, c in live if not n.startswith("?tu_context_") and not n.startswith("_g_ctx_pad")] or live
        uniq = [(n, c) for n, c in cand if cnt[n] == 1]
        old_key = next((n for n, c in uniq if c), None) or (uniq[0][0] if uniq else None)
        own = next((n for n, c in uniq if c and nmva.get(n) == a), None)   # the function at the member's own address
        key = own or old_key
        if key != old_key:
            changed.append((os.path.basename(o), old_key, key))
        if key is None and ex[o]:   # every symbol it defines is defined by another member
            # too: NO /INCLUDE (key "-"), so it never pulls another member in out of order; it loads only if a reference resolves to it
            key = "-"
            shared.append(os.path.basename(o))
        if key is None:
            print("ui library: %s defines no symbol" % o)
            return None
        out.append(("0x%08x" % a, os.path.basename(o), key))
    print("ui library: %d member key(s) = the member's own-address function (instead of its first unique code symbol)" % len(changed))
    for x in changed:
        print("   key change: %s  %s -> %s" % x)
    nd = sum(1 for r in rows if r[1] == -1)
    print("ui library (built at link time): %d members (%d function objects in 0x%08x..0x%08x, %d data files from %s)%s%s" % (
        len(out), len(out) - nd, UI_TEXT[0], UI_TEXT[1], nd, os.path.relpath(UI_DATA_MEMBERS, ROOT),
        "; data files not in the link: %s" % skipped if skipped else "",
        "; no key of their own: %s" % shared if shared else ""))
    return out


def write_order_file():
    rows = sorted((int(a, 16), s) for a, k, s in _fact_lines("name_va.txt") if k == "function")   # link facts (no audit report)
    # compiler-made functions the name map leaves out (compiler_generated.txt lines "not a callgraph start",
    # fold-only addresses) (e.g. 0x00402460 / 0x00402465, 0x00555022 / 0x00555026) are added here: every
    # compiler_generated.txt name the order file lacks, at its eqgame address; zlib producers are left to the data placement;
    # the UI-range cut below still applies. The file is read next to the functions folder (a --root sandbox reads its own).
    have = set(s for _, s in rows)
    for line in open(os.path.join(os.path.dirname(FUN), "compiler_generated.txt"), encoding="utf-8"):
        m = re.match(r"^(0x[0-9a-fA-F]{8})\s+(\S+)\s+(\S+)", line)
        if m and not m.group(3).startswith("zlib/") and m.group(2) not in have:
            have.add(m.group(2))
            rows.append((int(m.group(1), 16), m.group(2)))
    rows.sort()
    if ORDER_CRT:
        have = set(s for _, s in rows)
        for e in json.load(open(CRT_MAP, encoding="utf-8"))["entries"]:
            if e.get("code") and e.get("symbols"):
                for s in e["symbols"]:
                    if s not in have:
                        have.add(s)
                        rows.append((int(e["address"], 16), s))
        rows.sort()
    if ORDER_DATA:
        have = set(s for _, s in rows)
        for o in ORDER_DATA:
            for a, s in coff_data_names(o):
                if s not in have:
                    have.add(s)
                    rows.append((a, s))
        for a, s in audit_data_names():
            if s not in have:
                have.add(s)
                rows.append((a, s))
        for a, s in ORDER_MAP:   # --order-map: addresses the sandbox knows that the audit records do not (yet)
            if s not in have:
                have.add(s)
                rows.append((a, s))
        # C commons stay OUT of the order file (the linker allocates commons after
        # every object's .bss -- the C runtime's too -- as eqgame has rdplib's (rdplib_commons.c); an ordered common goes
        # ahead of every .bss contribution instead (measured). (the project kept a backup from before this change)
        commons = set()
        for o in ORDER_DATA + EXTRA_SB:   # (EXTRA_SB: a sandbox's new object, --extra-obj)
            commons |= coff_common_names(o)
        if commons:
            rows = [(a, s) for a, s in rows if s not in commons]
        rows.sort()
        if UI_LIB or ORDER_CUT:   # ranges placed by load / object order instead of the order file
            cut = (UI_DATA if UI_LIB else ()) + tuple(ORDER_CUT)
            ui_data = lambda a: any(lo <= a < hi for lo, hi in cut)
            UI_KEEP[:] = [s for a, s in rows if ui_data(a)]
            rows = [(a, s) for a, s in rows if not ((UI_LIB and UI_TEXT[0] <= a < UI_TEXT[1]) or ui_data(a))]
        ORDER_DATA_NAMES[:] = [s for a, s in rows if DATA_LO <= a < DATA_HI]
    elif UI_LIB:   # --ui-lib without --order-data (only the UI code is left out
        rows = [(a, s) for a, s in rows if not UI_TEXT[0] <= a < UI_TEXT[1]]   # of the order file (placed by load order)
    p = os.path.join(BUILD, "link_order%s.txt" % OUT_TAG)
    with open(p, "w", encoding="ascii", newline="\n") as f:
        for _, s in rows:
            # a C name is written without its leading underscore: the linker adds one (measured: "_g_0x004020d2"
            # was looked up as "__g_0x004020d2", LNK4037, and the function went unplaced to the end)
            f.write((s[1:] if s.startswith("_") else s) + "\n")
    return p, len(rows)
# Linker-object docs: lists of the unresolved, duplicate and stand-in references.
LINKER_DOCS = os.path.join(BUILD, "linker_docs")   # never written by this folder's build (see "if False" below)
# Live link tables (data/link_live.js + its stamp
# data/link_live_ver.js, for a page that shows them).
WM_DATA = os.path.join(BUILD, "world_map")   # never written by this folder's build (see "if False" below)
_REAL_PATHS = (FUN, BUILD, REPORTS)


def sources():
    # Address order: the function files (0xADDR_*) in eqgame address
    # order, one object each; then the files without an address (the <Class>_data.cpp files,
    # no .text), by class folder and file name.
    out = []
    for d in sorted(os.listdir(FUN)):
        for f in sorted(os.listdir(os.path.join(FUN, d))):
            if f.lower().endswith((".cpp", ".c")):
                out.append(os.path.join(FUN, d, f))
    def key(p):
        m = re.match(r"0x([0-9a-fA-F]{8})_", os.path.basename(p))
        return (0, int(m.group(1), 16)) if m else (1, 0)
    return sorted(out, key=key)


def obj_for(src):
    return os.path.join(OBJ, os.path.splitext(os.path.basename(src))[0] + ".obj")


# Lock rework (the source lock is held only by _read_step
# list the sources, decide what to compile, copy those sources and the include dir to a private folder -- and every
# compile (and the declared-data file) reads the copy, so installs no longer wait for a link. Each object is stamped with the
# time _read_step started reading, so an edit made after that is newer than the object and gets recompiled next run.
_SNAP = {}          # real source path -> its private copy
_SNAP_INC = None    # the include dir's private copy
_T_READ = None      # when _read_step started reading the source


def _read_step(step):
    import shutil
    from util import tool_lock, private_obj_path
    global _SNAP_INC, _T_READ
    t0 = time.time()
    with tool_lock("workspace", shared=True, what="link.py %s (reading the sources)" % step):
        _T_READ = time.time()
        srcs = sources()
        todo = _todo(srcs) if step in ("compile", "all") else []
        root = os.path.join(os.path.dirname(private_obj_path("link_snapshot")), "snapshot")
        shutil.rmtree(root, ignore_errors=True)
        os.makedirs(root)
        _SNAP_INC = os.path.join(root, "include")
        shutil.copytree(INC, _SNAP_INC)
        folders = {}
        for s in todo:
            d = os.path.dirname(s)
            if d not in folders:
                folders[d] = os.path.join(root, "f%d" % len(folders))
                os.makedirs(folders[d])
                for fn in os.listdir(d):
                    p = os.path.join(d, fn)
                    if os.path.isfile(p) and not fn.lower().endswith((".cpp", ".c")):
                        shutil.copy2(p, folders[d])
            _SNAP[s] = os.path.join(folders[d], os.path.basename(s))
            shutil.copy2(s, _SNAP[s])
    print("workspace read: %d sources listed, %d to compile copied with the include dir (lock held %.1f s)"
          % (len(srcs), len(todo), time.time() - _T_READ), flush=True)
    return srcs, todo


def do_compile(jobs, srcs, todo):
    import compile as qv   # was quick_verify (the folder's own compile step, tools/compile.py)
    qv.SRC_INCLUDE = _SNAP_INC
    os.makedirs(OBJ, exist_ok=True)
    print("sources %d | to compile %d (object older than its source or one of its workspace headers)" % (len(srcs), len(todo)))
    fails = []
    t0 = time.time()

    def one(s):
        obj = obj_for(s)
        ok, out = qv.compile_o1(_SNAP[s], obj)
        if ok and os.path.exists(obj):
            os.utime(obj, (_T_READ, _T_READ))   # the object describes the source as read at _T_READ
        return s, ok, out

    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as ex:
        for k, (s, ok, out) in enumerate(ex.map(one, todo), 1):
            if not ok:
                fails.append((os.path.relpath(s, WS), (out or "").strip().splitlines()[-1:] or [""]))
            if k % 500 == 0:
                print("  %d / %d  (%.0f s)" % (k, len(todo), time.time() - t0))
    print("compiled %d in %.0f s | failures %d" % (len(todo), time.time() - t0, len(fails)))
    for f in fails[:20]:
        print("  FAIL", f)
    return not fails


def _todo(srcs):
    # Up to date = the object is newer than its source AND every workspace header the source reaches (directly or
    # through other headers).
    inc_rx = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
    hdr_inc, hdr_time = {}, {}
    for h in os.listdir(INC):
        if h.lower().endswith((".h", ".hpp")):
            p = os.path.join(INC, h)
            hdr_inc[h] = set(inc_rx.findall(open(p, encoding="latin-1").read()))
            hdr_time[h] = os.path.getmtime(p)

    def newest_input(src):
        t = os.path.getmtime(src)
        todo_h = [h for h in inc_rx.findall(open(src, encoding="latin-1").read()) if h in hdr_inc]
        seen = set()
        while todo_h:
            h = todo_h.pop()
            if h in seen:
                continue
            seen.add(h)
            t = max(t, hdr_time[h])
            todo_h.extend(x for x in hdr_inc[h] if x in hdr_inc and x not in seen)
        return t

    return [s for s in srcs if not (os.path.exists(obj_for(s)) and os.path.getmtime(obj_for(s)) >= newest_input(s))]


def symbol_targets():
    """symbol -> set of target VAs, from the source audit report (checked + masked + verified relocations)."""
    m = collections.defaultdict(set)
    if not os.path.exists(os.path.join(REPORTS, "double_validated_masked.json")):   # the link report only; not a build input
        return m
    rep = json.load(open(os.path.join(REPORTS, "double_validated_masked.json")))
    for r in rep["files"]:
        for c in r.get("checked") or []:
            m[c[2]].add(int(c[4], 16))
        for f in (r.get("fields") or []) + (r.get("verified") or []):
            if f.get("symbol") and f.get("orig_value"):
                m[f["symbol"]].add(int(f["orig_value"], 16))
    return m


def target_kind(va, game_funcs):
    if va in game_funcs:
        return "game function (a PASS file starts there)"
    if 0x005c5f30 <= va < 0x005e0000:
        return "library code"
    if 0x00401000 <= va < 0x005c5f30:
        return "game .text, no PASS file starts there"
    if 0x005e0000 <= va < 0x00900000:
        return "data"
    return "other"


def obj_defined(path, cache={}):
    """External symbols an object defines (COFF symbol table; aux records skipped)."""
    if path in cache:
        return cache[path]
    import struct
    from verify import get_coff_symbol_name
    out = set()
    try:
        d = open(path, "rb").read()
        so = struct.unpack_from("<I", d, 8)[0]; ns = struct.unpack_from("<I", d, 12)[0]; s = 0
        while s < ns:
            e = so + s * 18
            if struct.unpack_from("<h", d, e + 12)[0] > 0 and d[e + 16] == 2:
                n = get_coff_symbol_name(d, e, so, ns)
                if n:
                    out.add(n)
            s += 1 + d[e + 17]
    except (OSError, struct.error):
        pass
    cache[path] = out
    return out


def resolution_check(mapf, srcs):
    """For every reference the audit records from one game function to another: which object the linker took the
    symbol from (map) -- the target's own object, another object although the target's own defines it too, a registered
    fold's producer (compiler_generated.txt `fold` line), or another object that the target's own does NOT
    define (resolved to a stand-in)."""
    chosen, chosen_va, at_va = {}, {}, collections.defaultdict(list)
    rx = re.compile(r"^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$")
    for line in open(mapf, encoding="latin-1"):
        m = rx.match(line)
        if m:
            o = m.group(3).split(":")[-1].lower()
            chosen.setdefault(m.group(1), o)
            chosen_va.setdefault(m.group(1), int(m.group(2), 16))
            at_va[int(m.group(2), 16)].append((m.group(1), o))
    # --dedefine: the audit records name a de-defined / renamed group name; the link resolved it as the keeper
    remap = {n: k for v in dedefine_read(DEDEFINE).values() for op, n, k in v if op != "alias"} if DEDEFINE else {}
    # (identical-code folds (/OPT:ICF). The map lists a folded name at the kept
    # copy's address under the KEPT copy's object, which does not define that name (a same-name COMDAT pick always lists
    # an object that does). Such a reference is a fold: the same eqgame address as the name the link kept there = a fold
    # eqgame has too; another eqgame address = a merge eqgame does not have. eqgame addresses: name map + compiler_generated.
    eqva = collections.defaultdict(set)
    try:
        for s_, v_ in json.load(open(os.path.join(REPORTS, "name_map.json"), encoding="utf-8")).get("map", {}).items():
            if isinstance(v_, dict) and v_.get("va"):
                eqva[s_].add(int(v_["va"], 16))
    except (OSError, ValueError):
        pass
    for line in open(os.path.join(WS, "src", "compiler_generated.txt"), encoding="utf-8"):
        m = re.match(r"\s*(0x[0-9a-fA-F]{8})\s+(\S+)\s", line)
        if m:
            eqva[m.group(2)].add(int(m.group(1), 16))
    own = {}
    for s in srcs:
        mm = re.match(r"(0x[0-9a-f]{8})_", os.path.basename(s))
        if mm:
            own[int(mm.group(1), 16)] = obj_for(s)
    # Registered folds (user, "go ahead with option 1"): a compiler_generated.txt line marked `fold` is a
    # second name at an address that has its own file, emitted by the line's producer, whose copy the audit checks
    # against the binary. A reference to that name that the linker takes from that producer is not a stand-in.
    # Every producer of a fold line counts (one name can be
    # registered by several producers (??4HashTable_ct at 0x00592040: 0x0058c700 and 0x0058d440, each copy exact-checked);
    # keeping only the last line's producer counted the linker's pick of the other one as a stand-in.
    folds = collections.defaultdict(set)
    for line in open(os.path.join(WS, "src", "compiler_generated.txt"), encoding="utf-8"):
        m = re.match(r"\s*(0x[0-9a-fA-F]{8})\s+(\S+)\s+(\S+)\s+fold\b", line)
        if m:
            folds[(int(m.group(1), 16), m.group(2))].add(os.path.basename(obj_for(m.group(3))).lower())
    rep = json.load(open(os.path.join(REPORTS, "double_validated_masked.json")))
    c = collections.Counter(); ex = collections.defaultdict(list)
    recs = []   # every reference with its verdict, for the linker-object docs; counts above unchanged
    for r in rep["files"]:
        caller_obj = os.path.basename(obj_for(r["path"])) if r.get("path") else r["addr"]
        for rec in r.get("checked") or []:
            sym, tgt = rec[2], int(rec[4], 16)
            if tgt not in own or tgt == int(r["addr"], 16):
                continue
            if sym not in chosen:   # --dedefine: see remap above
                sym = remap.get(sym, sym)
            src_obj = chosen.get(sym)
            if src_obj is None:
                k = "not in the map (unresolved)"
            elif src_obj == os.path.basename(own[tgt]).lower():
                k = "correct: the target's own object"
            elif os.path.isfile(os.path.join(os.path.dirname(own[tgt]), src_obj)) \
                    and sym not in obj_defined(os.path.join(os.path.dirname(own[tgt]), src_obj)):
                # an identical-code fold: judged by the name the link kept at that address
                sp = os.path.join(os.path.dirname(own[tgt]), src_obj)
                kept = [s_ for s_, o_ in at_va.get(chosen_va.get(sym), []) if o_ == src_obj and s_ in obj_defined(sp)]
                k = ("identical-code fold: the link kept another object's identical copy (same eqgame address)"
                     if any(tgt in eqva.get(s_, ()) for s_ in kept) else
                     "identical-code fold onto another eqgame function's code (eqgame keeps them apart)")
            elif sym in obj_defined(own[tgt]):
                k = "same symbol, another object's copy chosen"
            elif src_obj in folds.get((tgt, sym), ()):
                k = "registered fold: the producer's checked copy (compiler_generated.txt)"
            else:
                k = "resolved to a stand-in (the target's object does not define it)"
            c[k] += 1
            if len(ex[k]) < 6:
                ex[k].append("%s -> 0x%08x via %s (from %s)" % (r["addr"], tgt, sym, src_obj))
            recs.append({"kind": k, "caller": r["addr"], "caller_obj": caller_obj, "target": tgt, "symbol": sym,
                         "chosen": src_obj, "own": os.path.basename(own[tgt])})
    return dict(c), {k: v for k, v in ex.items()}, recs


def make_declared_data():
    """build/declared_data.cpp defines every datum the headers declare (`extern T g_0xADDR[...]?;`, no
    parentheses), with the declared type, so each definition's symbol equals the declaration's by construction.
    Contents / placement are set elsewhere. Returns the object's path, or None if nothing is declared yet."""
    import compile as qv   # was quick_verify (the folder's own compile step, tools/compile.py)
    qv.SRC_INCLUDE = _SNAP_INC   # the include dir as _read_step read it (lock rework)
    rx = re.compile(r"^\s*extern\s+(?!\"C\")([^;(]*?)\b(g_0x[0-9a-f]{8})\s*((?:\[[^\]]*\])?)\s*;")
    hdrs, defs = [], []
    for h in sorted(os.listdir(_SNAP_INC)):
        if not h.endswith(".h"):
            continue
        found = False
        for line in open(os.path.join(_SNAP_INC, h), encoding="latin-1"):
            m = rx.match(line)
            if m:
                found = True
                dim = m.group(3)
                typ = m.group(1).strip()
                init = " = {0}" if typ.startswith("const ") else ""   # a const definition needs an initializer
                defs.append("%s %s%s%s;" % (typ, m.group(2), "[1]" if dim == "[]" else dim, init))
        if found:
            hdrs.append(h)
    if not defs:
        return None
    os.makedirs(BUILD, exist_ok=True)
    src = os.path.join(BUILD, "declared_data.cpp")
    with open(src, "w", encoding="latin-1") as f:
        f.write("// declared_data.cpp -- GENERATED by tools/link.py (minimal): one definition per datum the\n"
                "// headers declare. Not hand-edited; contents and placement are set elsewhere.\n")
        for h in hdrs:
            f.write('#include "%s"\n' % h)
        f.write("\n".join(defs) + "\n")
    obj = os.path.join(BUILD, "declared_data.obj")
    ok, out = qv.compile_o1(src, obj)
    if not ok:
        print("declared data failed to compile:", (out or "").strip().splitlines()[-3:])
        return None
    print("declared data: %d definitions from %s" % (len(defs), ", ".join(hdrs)))
    return obj


def _doc_write(name, text):
    os.makedirs(LINKER_DOCS, exist_ok=True)
    p = os.path.join(LINKER_DOCS, name)
    with open(p + ".tmp", "w", encoding="utf-8") as f:
        f.write(text)
    os.replace(p + ".tmp", p)


def write_linker_object_docs(recs, unres_detail, dup_detail, by_kind, finished, n_unres, n_dup):
    """The six linker-object docs of the project's docs folder (user; never written by this folder's build). Docs 1-4 count REFERENCES between game
    functions from the audit's records (one per recorded call site, the same units as the report's resolution counts);
    docs 5-6 count SYMBOLS, as the linker does."""
    names_at = collections.defaultdict(set)   # address -> function names the source defines there (name map)
    try:
        for s, v in json.load(open(os.path.join(REPORTS, "name_map.json")))["map"].items():
            if v.get("kind") == "function" and v.get("va"):
                names_at[int(v["va"], 16)].add(s)
    except (OSError, ValueError, KeyError):
        pass
    head = ("Generated by `tools/link.py` from the link finished %s -- rewritten on every real-workspace link; "
            "do not edit by hand. Fix recipe: `linker_object_resolving_recipe.md`.\n\n"
            "Link totals: unresolved symbols %d, duplicate symbols %d.\n\n" % (finished, n_unres, n_dup))
    by = collections.defaultdict(list)
    for r in recs:
        by[r["kind"]].append(r)

    def defines(t):
        n = sorted(names_at.get(t, ()))
        return ", ".join("`%s`" % s for s in n) if n else "**no function name at this address in the name map**"

    def callers(cnt):
        return ", ".join("%s (%d)" % (o, n) for o, n in sorted(cnt.items()))

    # 1. references that reach the target's own object
    rs = by["correct: the target's own object"]
    g = collections.defaultdict(lambda: [None, set(), 0, set()])
    for r in rs:
        e = g[r["target"]]; e[0] = r["own"]; e[1].add(r["symbol"]); e[2] += 1; e[3].add(r["caller_obj"])
    out = ["# Linker: references that reach the target's own object\n\n", head,
           "**%d references** to %d definers link to the function's own object.\n\n" % (len(rs), len(g)),
           "| target | definer object | name the callers use | references | caller objects |\n|---|---|---|---|---|\n"]
    for t in sorted(g):
        e = g[t]
        out.append("| 0x%08x | %s | %s | %d | %d |\n" % (
            t, e[0], ", ".join("`%s`" % s for s in sorted(e[1])), e[2], len(e[3])))
    _doc_write("linker_object_own_object_references.md", "".join(out))

    # 2. game-function references left unresolved, per definer
    rs = by["not in the map (unresolved)"]
    g = collections.defaultdict(lambda: [None, collections.Counter()])
    for r in rs:
        e = g[r["target"]]; e[0] = r["own"]; e[1][(r["caller_obj"], r["symbol"])] += 1
    nodef = sum(1 for t in g if not names_at.get(t))
    out = ["# Linker: game-function references left unresolved\n\n", head,
           "**%d references** to %d definers do not link: the caller spells a name the definer does not define. Per "
           "definer: the name(s) it defines at its address (name map), then each caller object and the name it spells. "
           "Definers with no function name at their address in the name map: %d.\n\n" % (len(rs), len(g), nodef)]
    for t in sorted(g):
        e = g[t]
        out.append("## 0x%08x  %s\n\ndefines: %s\n\n| caller object | caller spells | references |\n|---|---|---|\n"
                   % (t, e[0], defines(t)))
        for (co, s), n in sorted(e[1].items()):
            out.append("| %s | `%s` | %d |\n" % (co, s, n))
        out.append("\n")
    _doc_write("linker_object_unresolved_object_references.md", "".join(out))

    # 3 / 4. references that link, but not to the target's own body
    for kind, fname, title, why in (
            ("same symbol, another object's copy chosen", "linker_object_other_copy_references.md",
             "Linker: references that reach another object's copy",
             "the definer defines the name, but the linker took another object's copy of it (inline / COMDAT body)"),
            ("resolved to a stand-in (the target's object does not define it)", "linker_object_stand_in_references.md",
             "Linker: references that reach a stand-in body",
             "the definer does not define the name the caller spells; another object (often the caller itself) "
             "holds a private body under that name")):
        rs = by[kind]
        g = collections.defaultdict(lambda: [None, None, collections.Counter()])
        for r in rs:
            e = g[(r["target"], r["symbol"])]; e[0] = r["own"]; e[1] = r["chosen"]; e[2][r["caller_obj"]] += 1
        out = ["# %s\n\n" % title, head, "**%d references** link, but %s.\n\n" % (len(rs), why),
               "| target | name the callers use | definer object | definer defines | object the linker took | "
               "caller objects (references) |\n|---|---|---|---|---|---|\n"]
        for (t, s) in sorted(g):
            e = g[(t, s)]
            out.append("| 0x%08x | `%s` | %s | %s | %s | %s |\n" % (t, s, e[0], defines(t), e[1], callers(e[2])))
        if fname == "linker_object_stand_in_references.md":   # registered folds, apart
            fr = by["registered fold: the producer's checked copy (compiler_generated.txt)"]
            fg = collections.defaultdict(lambda: [None, None, collections.Counter()])
            for r in fr:
                e = fg[(r["target"], r["symbol"])]; e[0] = r["own"]; e[1] = r["chosen"]; e[2][r["caller_obj"]] += 1
            out.append("\n## Registered folds (not counted above)\n\n**%d references** link to a second name that "
                       "`compiler_generated.txt` registers at the target as a `fold`; the object the linker took is that "
                       "line's producer, whose copy the audit checks against the binary.\n\n" % len(fr))
            out.append("| target | name the callers use | definer object | definer defines | object the linker took "
                       "(the fold's producer) | caller objects (references) |\n|---|---|---|---|---|---|\n")
            for (t, s) in sorted(fg):
                e = fg[(t, s)]
                out.append("| 0x%08x | `%s` | %s | %s | %s | %s |\n" % (t, s, e[0], defines(t), e[1], callers(e[2])))
        _doc_write(fname, "".join(out))

    # 5. every other unresolved symbol, by target kind
    out = ["# Linker: unresolved symbols by target kind\n\n", head,
           "Counts are SYMBOLS (the linker's unit), not references. The game-function kind is listed per reference "
           "in `linker_object_unresolved_object_references.md`; the other kinds are listed here.\n\n",
           "| target kind | symbols |\n|---|---|\n"]
    for k, n in sorted(by_kind.items(), key=lambda x: -x[1]):
        out.append("| %s | %d |\n" % (k, n))
    out.append("| **total** | **%d** |\n\n" % sum(by_kind.values()))
    for k, _n in sorted(by_kind.items(), key=lambda x: -x[1]):
        if k == "game function (a PASS file starts there)":
            continue
        syms = sorted(s for s, d in unres_detail.items() if d["target"] == k)
        out.append("## %s (%d)\n\n| name | address(es) | referencing objects |\n|---|---|---|\n" % (k, len(syms)))
        for s in syms:
            d = unres_detail[s]
            fr = d.get("from", [])
            out.append("| `%s` | %s | %d: %s%s |\n" % (s, ", ".join(d.get("va", [])) or "-", len(fr), ", ".join(fr[:3]),
                                                    " ..." if len(fr) > 3 else ""))
        out.append("\n")
    _doc_write("linker_object_unresolved_other.md", "".join(out))

    # 6. duplicate symbols
    out = ["# Linker: duplicate symbols\n\n", head,
           "**%d names** are defined by more than one object (the linker's LNK2005 / LNK4006 lines; this link runs "
           "with /FORCE so it still writes the map).\n\n" % len(dup_detail),
           "| name | target kind | address(es) | objects that define it |\n|---|---|---|---|\n"]
    for s in sorted(dup_detail):
        d = dup_detail[s]
        out.append("| `%s` | %s | %s | %s |\n" % (s, d["target"], ", ".join(d.get("va", [])) or "-", ", ".join(d["objects"])))
    _doc_write("linker_object_duplicate_symbols.md", "".join(out))
    return 6


def write_world_map_live(unres_detail, dup_detail, by_kind, finished, n_objects, linker_exit):
    """The World Map's Unresolved / Duplicate symbols tables, rows and wording exactly as
    the project's World Map builder builds them from the link report, so those two tabs update on every
    link without a World Map build. Writes data/link_live.js (the tables), then data/link_live_ver.js (a stamp the page
    polls every 3 s; it loads link_live.js only when the stamp changes). cls_of / name_of below mirror the builder's
    cg / ws_files / cgen / dv_folder and cls_of / name_of -- keep them in step with it."""
    import csv
    import glob
    cg = {}
    for r in csv.DictReader(open(os.path.join(ROOT, "refs", "eq_callgraph.csv"), encoding="utf-8")):
        cg[int(r["address"], 16)] = r["name"]
    ws_files = {}
    for f in glob.glob(os.path.join(FUN, "*", "0x*.cpp")):
        ws_files[int(os.path.basename(f)[:10], 16)] = os.path.basename(os.path.dirname(f)) + "/" + os.path.basename(f)
    cgen = collections.defaultdict(list)
    for line in open(os.path.join(WS, "src", "compiler_generated.txt"), encoding="utf-8"):
        m = re.match(r"\s*(0x[0-9a-fA-F]{8})\s+(\S+)", line)
        if m:
            cgen[int(m.group(1), 16)].append(m.group(2))
    dv_folder = {}
    for f in glob.glob(os.path.join(ROOT, "src", "double_validated", "*", "0x*.cpp")):
        dv_folder[int(os.path.basename(f)[:10], 16)] = os.path.basename(os.path.dirname(f))

    def cls_from_sym(s):
        m = re.match(r"\?\?(?:_[GE]|[01])(?:\?\$)?([A-Za-z_]\w*)@", s) or re.match(r"\?[A-Za-z_]\w*@(?:\?\$)?([A-Za-z_]\w*)@", s)
        return m.group(1) if m else ""

    def cls_of(a):
        f = ws_files.get(a)
        if f:
            return f.split("/")[0]
        if a in cgen:
            c = cls_from_sym(cgen[a][0])
            if c:
                return c
        return dv_folder.get(a, "")

    def name_of(a):
        f = ws_files.get(a)
        if f:
            lab = f.split("/", 1)[1][11:-4]; c = f.split("/")[0]
            return lab[len(c) + 1:] if lab.startswith(c + "_") else lab
        return cg.get(a, "")

    def target(vas):
        vv = [int(v, 16) for v in vas]
        return [", ".join("0x%08x" % v for v in vv), ", ".join(sorted(set(c for c in map(cls_of, vv) if c))),
                ", ".join(sorted(set(n for n in map(name_of, vv) if n)))]

    def obj(x):
        return x[:-4] if x.lower().endswith(".obj") else x
    lk_t = "link %s: %d objects, linker exit %d" % (finished, n_objects, linker_exit)
    urows =[[sym, u["target"]] + target(u["va"]) + [len(u["from"]), "; ".join(map(obj, u["from"][:3])) + (
        " ... (+%d)" % (len(u["from"]) - 3) if len(u["from"]) > 3 else "")] for sym, u in sorted(unres_detail.items())]
    xrows = [[sym, x["target"]] + target(x["va"]) + [len(x["objects"]), "; ".join(map(obj, x["objects"]))]
             for sym, x in sorted(dup_detail.items())]
    o = {"finished": finished,
         "unresolved": {"title": "Unresolved symbols", "live": finished,
                        "desc": "The linker's unresolved external symbols (tools/link.py, %s): %d symbols. By target: %s." % (
                            lk_t, len(urows), "; ".join("%s %d" % kv for kv in sorted(by_kind.items(), key=lambda x: -x[1]))),
                        "columns": ["symbol", "target", "target address", "target class", "target name", "objects referencing it", "referenced from"],
                        "groups": "ppbpppp", "rows": urows,
                        "help": ["the symbol the linker could not resolve (decorated)", "what the symbol refers to, by the audit's records (the link tool's sorting)",
                                 "the address(es) the audit's records give for it", "workspace class at that address", "workspace name at that address",
                                 "objects that reference it (one linker error each)", "the referencing objects (first 3)"]},
         "duplicates": {"title": "Duplicate symbols", "live": finished,
                        "desc": "Symbols that more than one object defines (linker LNK2005 / LNK4006; tools/link.py, %s): %d symbols. By target: %s." % (
                            lk_t, len(xrows), "; ".join("%s %d" % kv for kv in collections.Counter(r[1] for r in xrows).most_common())),
                        "columns": ["symbol", "target", "target address", "target class", "target name", "objects defining it", "defined in"],
                        "groups": "ppbpppp", "rows": xrows,
                        "help": ["the symbol defined more than once (decorated)", "what the symbol refers to, by the audit's records (the link tool's sorting)",
                                 "the address(es) the audit's records give for it", "workspace class at that address", "workspace name at that address",
                                 "how many objects define it", "every object that defines it"]}}
    for name, text in (("link_live.js", "WM.setLink(%s);\n" % json.dumps(o, ensure_ascii=True, separators=(",", ":"))),
                       ("link_live_ver.js", "WM.linkVer(%s);\n" % json.dumps(finished))):   # tables first, then the stamp
        p = os.path.join(WM_DATA, name)
        with open(p + ".tmp", "w", encoding="ascii", newline="\n") as f:
            f.write(text)
        os.replace(p + ".tmp", p)
    return len(urows), len(xrows)


# --dedefine LIST: a link-input step
# that makes a moved pick-any copy (or a fold group of names with ONE eqgame address) come only from its keeper object. For the
# listed objects, COPIES in BUILD/obj_dedefine are rewritten (BUILD/obj is never touched) and replace them in the link; the
# raw section bytes are never changed. LIST lines (one operation each; '#' comments):
#   dedefine OBJ NAME KEEPER  -- OBJ's definition of NAME is renamed __w1dead_NAME and OBJ's own references to it (outside
#                                that dead copy and its associative EH sections) go to an undefined KEEPER symbol, so
#                                /OPT:REF drops the dead copy and every reference resolves to the keeper's copy
#   rename   OBJ NAME KEEPER  -- OBJ's UNDEFINED reference NAME (another name of the same group) becomes KEEPER
#   alias    OBJ NAME KEEPER  -- KEEPER becomes a second public name of the section that defines NAME in OBJ (a twin
#                                at the right place carries the real name)
#   order    OBJ NAME_A NAME_B -- the section that defines NAME_A moves to right before the one that defines NAME_B in
#                                OBJ's section table (the linker lays an object's sections out in that order); only the
#                                headers are permuted, symbol and associative section numbers remapped
#                                (COMDATs a source form cannot order, e.g. 0x0057ec00's ??_G)
#   export   OBJ NAME EXTNAME -- OBJ's C static NAME (class 3) becomes the external EXTNAME (the keeper of a fold group
#                                whose copies are statics)
#   sdedefine OBJ NAME EXTNAME -- OBJ's C static NAME is renamed dead and its references (outside the dead copy and its
#                                associative sections) go to an undefined EXTNAME, i.e. the keeper's exported copy
#   align    OBJ NAME N        -- the section that defines NAME in OBJ gets alignment N bytes (its header's IMAGE_SCN_ALIGN
#                                bits; N a power of two, 1..8192); raw bytes, relocations and symbols untouched
#                                (libcpmt xlock.obj's first .text, 1 -> 16)
#   anchor   OBJ NAME -        -- appends an ABSOLUTE external NAME (section -1, value 0) to OBJ: an /INCLUDE of it loads
#                                OBJ without keeping any of its sections
# OBJ may be a C runtime library member (crtlib/crt_main.rsp / crt_late.rsp): its library is then rebuilt as
# BUILD/<lib>_dedef<tag>.lib from the member list with the rewritten COPIES and linked instead (the live crtlib is never
# written), and an /INCLUDE of a name the list de-defines in a member becomes an anchor __w1load_<name> in that member, so
# the member still loads.
# None = off. ui_members_auto reads the rewritten copies, so a definer whose names were shared gets its own key.
DEDEFINE = None
DEDEFINE_DEAD = "__w1dead_"

# the import libraries' search slots replaced by one-member import pieces in a computed
# order. The linker sorts the IAT by DLL name with a median-of-three qsort over the import
# members in their load order, so the load order decides each DLL's IAT order; FILE's order makes that sort give eqgame's.
# FILE lines: 'piece <path relative to FILE>' = a one-member library (a byte copy of one member of an original import
# library), 'lib <stem>' = the next of this link's own other libraries, in the order this tool computes them (<stem> must
# start its file name; checked). dinput8 stays this link's own library. None = off; the default link reads
# src/import_order.txt (next to dedefine.txt; a --root sandbox reads its own) when it exists; --import-order FILE|none.
IMPORT_ORDER = None
IMPORT_LIBS = ("shell32.lib", "advapi32.lib", "mss32.lib", "winmm.lib", "user32.lib", "gdi32.lib", "ole32.lib",
               "wsock32.lib", "imm32.lib", "kernel32.lib")


def import_order_libs(libs):
    """IMPORT_ORDER: this link's library list with the import libraries' slots replaced by FILE's order; None = error."""
    keep = [l for l in libs if os.path.basename(l).lower() not in IMPORT_LIBS]
    d = os.path.dirname(IMPORT_ORDER)
    out, k = [], 0
    for n, ln in enumerate(open(IMPORT_ORDER, encoding="utf-8"), 1):
        w = ln.split(None, 1)
        if not w:
            continue
        if w[0] == "piece" and len(w) == 2:
            p = os.path.normpath(os.path.join(d, w[1].strip()))
            if not os.path.isfile(p):
                print("--import-order: line %d: no such piece %s" % (n, p))
                return None
            out.append(p)
        elif w[0] == "lib" and len(w) == 2:
            stem = w[1].strip().lower()
            if k >= len(keep) or not os.path.basename(keep[k]).lower().startswith(stem):
                print("--import-order: line %d: 'lib %s', but the link's next library is %s"
                      % (n, w[1].strip(), os.path.basename(keep[k]) if k < len(keep) else "(none left)"))
                return None
            out.append(keep[k])
            k += 1
        else:
            print("--import-order: line %d: neither 'piece <path>' nor 'lib <stem>': %s" % (n, ln.strip()))
            return None
    if k != len(keep):
        print("--import-order: the link's libraries %s are not placed" % ", ".join(os.path.basename(l) for l in keep[k:]))
        return None
    print("--import-order: %s: %d import pieces, %d of the link's libraries" % (IMPORT_ORDER, len(out) - k, k))
    return out


def dedefine_read(path):
    ops = collections.defaultdict(list)
    for ln in open(path, encoding="utf-8"):
        p = ln.split("#")[0].split()
        if not p:
            continue
        if len(p) != 4 or p[0] not in ("dedefine", "rename", "alias", "order", "export", "sdedefine", "anchor", "align"):
            raise SystemExit("--dedefine %s: bad line: %s" % (path, ln.strip()))
        ops[p[1].lower()].append((p[0], p[2], p[3]))
    return ops


def coff_dedefine(data, ops):
    """Apply one object's operations to its COFF bytes; returns (new bytes, notes). Raw section data is not touched."""
    import struct
    d = bytearray(data)
    nsec = struct.unpack_from("<H", d, 2)[0]
    symptr, nsym = struct.unpack_from("<II", d, 8)
    strtab = symptr + 18 * nsym
    strings = bytearray(d[strtab:strtab + struct.unpack_from("<I", d, strtab)[0]])

    def name(i):
        o = symptr + 18 * i
        nb = d[o:o + 8]
        if nb[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", nb, 4)[0]
            return strings[off:strings.index(b"\0", off)].decode("latin-1")
        return nb.rstrip(b"\0").decode("latin-1")

    def setname(i, s):
        o = symptr + 18 * i
        d[o:o + 8] = b"\0\0\0\0" + struct.pack("<I", len(strings))
        strings.extend(s.encode("latin-1") + b"\0")

    syms, assoc, i = [], {}, 0
    while i < nsym:
        o = symptr + 18 * i
        sec, cls, aux = struct.unpack_from("<h", d, o + 12)[0], d[o + 16], d[o + 17]
        syms.append((i, name(i), sec, cls))
        if aux and cls == 3 and sec > 0 and d[o + 18 + 14] == 5:   # an associative section (selection 5) -> its primary
            assoc.setdefault(struct.unpack_from("<H", d, o + 18 + 12)[0], set()).add(sec)
        i += 1 + aux

    def find(n, defined, cls_=2):
        for i, s, sec, cls in syms:
            if s == n and cls == cls_ and ((sec > 0) if defined else (sec == 0)):
                return i, sec
        return None

    appended, notes, repoint, dead, moves = [], [], {}, set(), []

    def undefined(n):   # an existing undefined external named n, else a new one
        f = find(n, False)
        if f:
            return f[0]
        appended.append(n)
        return nsym + len(appended) - 1

    for op, n, k in ops:
        if op in ("dedefine", "sdedefine"):   # sdedefine: the same for a C static copy
            f = find(n, True, 2 if op == "dedefine" else 3)
            if not f:
                notes.append("%s %s: no definition" % (op, n))
                continue
            setname(f[0], DEDEFINE_DEAD + n)
            repoint[f[0]] = undefined(k)
            dead |= {f[1]} | assoc.get(f[1], set())
        elif op == "align":   # the section that defines n: alignment k bytes (IMAGE_SCN_ALIGN = log2(k) + 1, bits 20..23)
            f = find(n, True) or find(n, True, 3)
            if not f or not k.isdigit() or int(k) not in [1 << j for j in range(14)]:
                notes.append("align %s %s: %s" % (n, k, "no definition" if not f else "not a power of two 1..8192"))
                continue
            h = 20 + 40 * (f[1] - 1) + 36
            ch = struct.unpack_from("<I", d, h)[0]
            struct.pack_into("<I", d, h, (ch & ~0x00F00000) | ((int(k).bit_length()) << 20))
        elif op == "anchor":   # an absolute external n: /INCLUDE n loads this object and keeps none of its sections
            appended.append(("abs", n))
        elif op == "export":   # the keeper's C static becomes the external k (same symbol record, so its references follow)
            f = find(n, True, 3)
            if not f:
                notes.append("export %s: no static definition" % n)
                continue
            setname(f[0], k)
            d[symptr + 18 * f[0] + 16] = 2
        elif op == "rename":
            f = find(n, False)
            if not f:
                notes.append("rename %s: no undefined reference" % n)
                continue
            setname(f[0], k)
        elif op == "order":
            fa, fb = find(n, True), find(k, True)
            if not fa or not fb or fa[1] == fb[1]:
                notes.append("order %s before %s: %s" % (n, k, "the same section" if fa and fb else "no definition"))
                continue
            moves.append((fa[1], fb[1]))
        else:   # alias
            f = find(n, True)
            if not f:
                notes.append("alias %s: no definition" % n)
                continue
            u = find(k, False)
            if u:
                o = symptr + 18 * u[0]
                struct.pack_into("<I", d, o + 8, struct.unpack_from("<I", d, symptr + 18 * f[0] + 8)[0])
                struct.pack_into("<h", d, o + 12, f[1])
            else:
                appended.append((k, f[0]))
    n_rel = 0
    for s in range(nsec):
        if s + 1 in dead:
            continue
        o = 20 + 40 * s
        rp, nr = struct.unpack_from("<I", d, o + 24)[0], struct.unpack_from("<H", d, o + 32)[0]
        for j in range(nr):
            r = rp + 10 * j
            si = struct.unpack_from("<I", d, r + 4)[0]
            if si in repoint:
                struct.pack_into("<I", d, r + 4, repoint[si])
                n_rel += 1
    new = b""
    for a in appended:   # an undefined external, (KEEPER, symbol index) = a defined alias, or ("abs", NAME) = an anchor
        if isinstance(a, tuple) and a[0] == "abs":
            off = len(strings)
            strings.extend(a[1].encode("latin-1") + b"\0")
            new += b"\0\0\0\0" + struct.pack("<IIhHBB", off, 0, -1, 0, 2, 0)
            continue
        k, src = (a, None) if isinstance(a, str) else a
        off = len(strings)
        strings.extend(k.encode("latin-1") + b"\0")
        if src is None:
            new += b"\0\0\0\0" + struct.pack("<IIhHBB", off, 0, 0, 0x20, 2, 0)
        else:
            so = symptr + 18 * src
            new += b"\0\0\0\0" + struct.pack("<IIhHBB", off, struct.unpack_from("<I", d, so + 8)[0],
                                              struct.unpack_from("<h", d, so + 12)[0], 0x20, 2, 0)
    struct.pack_into("<I", strings, 0, len(strings))
    out = bytearray(bytes(d[:strtab]) + new + bytes(strings))
    struct.pack_into("<I", out, 12, nsym + len(appended))
    notes.append("%d relocation(s) repointed, %d symbol(s) added" % (n_rel, len(appended)))
    if moves:   # order: permute the section headers; every section number in the symbol table follows
        seq = list(range(1, nsec + 1))
        for a, b in moves:
            seq.remove(a)
            seq.insert(seq.index(b), a)
        new_of = {old: i + 1 for i, old in enumerate(seq)}
        hdr = bytes(out[20:20 + 40 * nsec])
        out[20:20 + 40 * nsec] = b"".join(hdr[40 * (old - 1):40 * old] for old in seq)
        i = 0
        while i < nsym + len(appended):
            o = symptr + 18 * i
            sec, aux = struct.unpack_from("<h", out, o + 12)[0], out[o + 17]
            if sec > 0:
                struct.pack_into("<h", out, o + 12, new_of[sec])
                if aux and out[o + 16] == 3 and out[o + 18 + 14] == 5:   # associative: its primary's number
                    struct.pack_into("<H", out, o + 18 + 12, new_of[struct.unpack_from("<H", out, o + 18 + 12)[0]])
            i += 1 + aux
        notes.append("%d section(s) moved" % len(moves))
    return bytes(out), notes


def dedefine_objects(objs):
    """--dedefine: the listed objects' rewritten copies (BUILD/obj_dedefine) replace them in the object list."""
    import shutil
    ops = dedefine_read(DEDEFINE)
    out_dir = os.path.join(BUILD, "obj_dedefine")
    if os.path.isdir(out_dir):
        shutil.rmtree(out_dir)
    os.makedirs(out_dir)
    new, done, problems = [], set(), []
    for o in objs:
        b = os.path.basename(o).lower()
        if b in ops:
            data, notes = coff_dedefine(open(o, "rb").read(), ops[b])
            p = os.path.join(out_dir, os.path.basename(o))
            open(p, "wb").write(data)
            new.append(p)
            done.add(b)
            problems += ["%s: %s" % (os.path.basename(o), n) for n in notes if not n[0].isdigit()]
        else:
            new.append(o)
    crt = set(os.path.basename(m).lower() for lib in ("crt_main", "crt_late") for m in crt_lib_members(lib))
    missing = sorted(set(ops) - done - crt)
    print("dedefine: %d operation(s) on %d object(s) -> %s%s" % (sum(len(v) for v in ops.values()), len(done), out_dir,
                                                               "; objects not in the link: %s" % missing[:5] if missing else ""))
    for p in problems[:20]:
        print("dedefine: %s" % p)
    return new


def crt_lib_members(lib):
    """The member objects of crtlib/<lib>.lib in library order, from crtlib/<lib>.rsp (what built it)."""
    rsp = os.path.join(CRT_INC_DIR, lib + ".rsp")
    # Version_Builds: the .rsp lists the members relative to libs/crtlib/ (members/, w3steer/)
    return [os.path.join(CRT_INC_DIR, m) for m in re.findall(r'"([^"]+\.obj)"', open(rsp, encoding="latin-1").read())] if os.path.exists(rsp) else []


def lib_member_names(path):
    """A library's member object names (base names, lower case) in archive order (long names resolved)."""
    b = open(path, "rb").read()
    p, longnames, out = 8, b"", []
    while p + 60 <= len(b):
        h = b[p:p + 60]
        name, size = h[:16].decode("latin-1").strip(), int(h[48:58])
        data = b[p + 60:p + 60 + size]
        if name == "//":
            longnames = data
        elif name != "/":
            if name.startswith("/") and name[1:].isdigit():
                o = int(name[1:])
                e = longnames.find(b"\0", o)
                name = longnames[o:e if e >= 0 else len(longnames)].decode("latin-1")
            out.append(os.path.basename(name.rstrip("/").replace("\\", "/")).lower())
        p += 60 + size + (size & 1)
    return out


def dedefine_crt(inc):
    """--dedefine on C runtime members: their libraries are rebuilt from rewritten COPIES as BUILD/<lib>_dedef<tag>.lib
    (crtlib is never written); an /INCLUDE of a name the list de-defines in a member becomes the dead name, so that member
    still loads. Returns ({library file name: copy}, the /INCLUDE list), or None if a library build failed."""
    from util import run_subprocess
    ops = dedefine_read(DEDEFINE)
    subs, dead = {}, {}
    for lib in ("crt_main", "crt_late"):   # r4: an /INCLUDE'd name a member op de-defines -> an anchor in that member
        for m in crt_lib_members(lib):
            b = os.path.basename(m).lower()
            for op, nm, _k in list(ops.get(b, [])):
                if op == "dedefine" and nm in inc:
                    ops[b].append(("anchor", "__w1load_" + nm, "-"))
                    dead[nm] = "__w1load_" + nm
    for lib in ("crt_main", "crt_late"):
        members = crt_lib_members(lib)
        if not any(os.path.basename(m).lower() in ops for m in members):
            continue
        out_dir = os.path.join(BUILD, "obj_dedefine", lib)
        os.makedirs(out_dir, exist_ok=True)
        paths, n = [], 0
        for m in members:
            b = os.path.basename(m).lower()
            if b not in ops:
                paths.append(m)
                continue
            data, notes = coff_dedefine(open(m, "rb").read(), ops[b])
            p = os.path.join(out_dir, os.path.basename(m))
            open(p, "wb").write(data)
            paths.append(p)
            n += 1
            for x in notes:
                if not x[0].isdigit():
                    print("dedefine: %s: %s" % (os.path.basename(m), x))
        lp = os.path.join(BUILD, "%s_dedef%s.lib" % (lib, OUT_TAG))
        rp = lp[:-4] + ".rsp"
        want = lib_member_names(os.path.join(CRT_INC_DIR, lib + ".lib"))   # the live library's archive order
        # the librarian can write the members in the reverse of the list's order, and an /INCLUDE
        # of a name several members define resolves by archive order -- so build, read the order back, and rebuild reversed
        for attempt in (paths, paths[::-1]):
            with open(rp, "w") as f:
                f.write("/NOLOGO /OUT:\"%s\"\n" % lp)
                for p in attempt:
                    f.write("\"%s\"\n" % p)
            if os.path.exists(lp):
                os.remove(lp)
            r = run_subprocess([LINKER, "/LIB", "@" + rp], capture_output=True, text=True, cwd=BUILD, timeout=3600)
            if not os.path.exists(lp):
                print("dedefine: building %s failed: %s" % (lp, ((r.stdout or "") + (r.stderr or "")).strip()[-400:]))
                return None
            if lib_member_names(lp) == want:
                break
        else:
            print("dedefine: %s: the member order of the copy does not match the live library's" % lp)
            return None
        subs[lib + ".lib"] = lp
        print("dedefine: %s.lib -> %s (%d of %d members rewritten; member order = the live library's)" % (lib, lp, n, len(members)))
    out = [dead.get(s, s) for s in inc]
    for a, b in zip(inc, out):
        if a != b:
            print("dedefine: /INCLUDE:%s -> /INCLUDE:%s (an absolute anchor in its member: it keeps loading, no section kept)" % (a, b))
    return subs, out


def dedefine_check(mapf):
    """After the link: no dead copy in the map, and each keeper name defined once."""
    ops = dedefine_read(DEDEFINE)
    keepers = set(k for v in ops.values() for op, n, k in v if op not in ("anchor", "align"))
    txt = open(mapf, encoding="latin-1").read() if os.path.exists(mapf) else ""
    dead = len(re.findall(r"\s" + re.escape(DEDEFINE_DEAD), txt))
    absent = [k for k in keepers if (" %s " % k) not in txt]
    print("dedefine check: %d dead copy name(s) in the map (want 0); keeper names absent from the map: %d%s"
          % (dead, len(absent), " e.g. %s" % absent[:3] if absent else ""))


def do_link(srcs):
    # srcs: the source list _read_step read under the source lock (lock rework)
    objs = [obj_for(s) for s in srcs if os.path.exists(obj_for(s))]
    if len(objs) != len(srcs):
        print("missing objects: %d -- run compile first" % (len(srcs) - len(objs)))
        return False
    for o in ORDER_DATA:   # --order-data: the sandbox object replaces the source object of the same file name
        hits = [i for i, x in enumerate(objs) if os.path.basename(x).lower() == os.path.basename(o).lower()]
        if len(hits) != 1:
            print("--order-data %s: %d workspace objects of that name (need exactly 1)" % (o, len(hits)))
            return False
        print("--order-data: %s replaces %s (%d g_0x data names)" % (o, objs[hits[0]], len(coff_data_names(o))))
        objs[hits[0]] = o
    if EXTRA_SB:   # --extra-obj (sandbox)
        objs = objs + EXTRA_SB
        print("--extra-obj: %s" % ", ".join(EXTRA_SB))
    os.makedirs(BUILD, exist_ok=True)
    if DATA_PLACEMENT and not ORDER_DATA:   # the data placement: see DATA_PLACEMENT above
        objs = dp_prepare(objs)
        if objs is None:
            return False
    if DEDEFINE:   # --dedefine: see DEDEFINE above; before the UI library, so its keys see the rewritten copies
        objs = dedefine_objects(objs)
    ui_lib, ui_keys = None, []
    if UI_LIB:   # the UI library (every link): its objects become BUILD/ui_sandbox<tag>.lib, loaded in the list's order
        if UI_LIB == UI_AUTO:
            members = ui_members_auto(objs)
            if members is None:
                return False
        else:   # --ui-lib FILE (sandbox)
            members = [ln.split() for ln in open(UI_LIB, encoding="utf-8") if ln.strip() and not ln.startswith("#")]
        with open(os.path.join(BUILD, "ui_members%s.txt" % OUT_TAG), "w", encoding="utf-8", newline="\n") as f:
            f.write("".join("%s %s %s\n" % tuple(m[:3]) for m in members))
        by = {os.path.basename(o).lower(): o for o in objs}
        paths, missing = [], []
        for m in members:
            p = by.get(m[1].lower())
            if p is None:
                missing.append(m[1])
            else:
                paths.append(p)
                if m[2] != "-":   # a member with no key of its own gets no /INCLUDE
                    ui_keys.append(m[2])
        if missing:
            print("--ui-lib: %d listed objects not in the link, e.g. %s" % (len(missing), missing[:3]))
            return False
        take = set(p.lower() for p in paths)
        objs = [o for o in objs if o.lower() not in take]
        ui_lib = os.path.join(BUILD, "ui_sandbox%s.lib" % OUT_TAG)
        lrsp = os.path.join(BUILD, "ui_sandbox%s.rsp" % OUT_TAG)
        with open(lrsp, "w") as f:
            f.write("/NOLOGO /OUT:\"%s\"\n" % ui_lib)
            for p in paths:
                f.write("\"%s\"\n" % p)
        from util import run_subprocess
        if os.path.exists(ui_lib):
            os.remove(ui_lib)
        # link.exe is the librarian when /LIB is its FIRST argument (inside the response file it is ignored)
        r = run_subprocess([LINKER, "/LIB", "@" + lrsp], capture_output=True, text=True, cwd=BUILD, timeout=3600)
        if not os.path.exists(ui_lib):
            print("--ui-lib: building the library failed: %s" % ((r.stdout or "") + (r.stderr or "")).strip()[-400:])
            return False
        print("--ui-lib: %d objects -> %s (searched after dxguid.lib, loaded in the list's order)" % (len(paths), ui_lib))
    decl_obj = make_declared_data()
    if decl_obj:
        objs = objs + [decl_obj]
    res = make_res()
    if not res:
        return False
    objs = objs + [res]
    for name in OBJECT_FIRST:   # see OBJECT_FIRST
        hits = [i for i, x in enumerate(objs) if os.path.basename(x).lower() == name.lower()]
        if len(hits) != 1:
            print("object order: %s: %d objects of that name in the link (need exactly 1)" % (name, len(hits)))
            return False
        objs.insert(0, objs.pop(hits[0]))
        print("object order: %s moved to the first object position (OBJECT_FIRST)" % name)
    rsp = os.path.join(BUILD, "link%s.rsp" % OUT_TAG)
    mapf = os.path.join(BUILD, "eqgame%s.map" % OUT_TAG)
    if os.path.exists(mapf):
        os.remove(mapf)
    with open(rsp, "w") as f:
        # /FORCE only so the linker still writes the map (every error is still reported and counted);
        # the image it writes is not used for anything.
        f.write("/NOLOGO /NODEFAULTLIB /FIXED /BASE:0x00400000 /SUBSYSTEM:WINDOWS,4.0 %s /FORCE\n" % OPT_FLAGS)
        for s in ui_keys:   # --ui-lib: the members' load order (first, so no later /INCLUDE loads one out of turn)
            f.write("/INCLUDE:%s\n" % s)
        for s in STEERING_KEEP:   # see STEERING_KEEP (after the member keys: no load-order change)
            f.write("/INCLUDE:%s\n" % s)
        if STEERING_KEEP:
            print("steering keep: %d twin(s) kept alive by /INCLUDE (STEERING_KEEP)" % len(STEERING_KEEP))
        if ORDER:
            op, n_order = write_order_file()
            f.write("/ORDER:@\"%s\"\n" % op)
            print("order file: %d function names in eqgame address order -> %s" % (n_order, op))
        if ORDER_DATA:
            # the data placement sandbox puts game zero-fill data in .datz$<address> sections: merged
            # into .data they sort by name after the stored data and before the runtime's .bss
            f.write("/MERGE:.datz=.data\n")
            if "/OPT:REF" in OPT_FLAGS.split():
                # selectany data is a COMDAT, and /OPT:REF drops a COMDAT nothing kept references; eqgame's data was
                # plain (never dropped) -- so every ordered data name an object defines is kept by /INCLUDE (measured
                # without it .data stored shrank 217,088 -> 172,032 and 1,796 order lines found nothing)
                defined = set()
                for o in objs + ([p for p in open(os.path.join(BUILD, "ui_sandbox%s.rsp" % OUT_TAG)).read().split('"')
                                  if p.lower().endswith(".obj")] if ui_lib else []):
                    if o.lower().endswith(".obj"):
                        defined |= coff_defined_data(o)
                for _n, lp in LIB_SUB:   # --lib-sub libraries' members too (measured: a member's own /include directive
                    import tempfile      # does not keep its COMDAT under /OPT:REF)
                    b = open(lp, "rb").read()
                    p = 8
                    while p < len(b):
                        size = int(b[p + 48:p + 58])
                        mem = b[p + 60:p + 60 + size]
                        hname = b[p:p + 16].decode("latin-1").strip()
                        if hname not in ("/", "//") and mem[:2] not in (b"\0\0",) and len(mem) > 20:
                            with tempfile.NamedTemporaryFile(delete=False, suffix=".obj") as t:
                                t.write(mem)
                            try:
                                defined |= coff_defined_data(t.name)
                            except Exception:
                                pass
                            os.remove(t.name)
                        p += 60 + size + (size & 1)
                inc = [s for s in ORDER_DATA_NAMES + UI_KEEP if s in defined]
                # DINPUT8.dll's import member must load before
                # dinput8.lib's DirectInput data members (eqgame: the DINPUT8 thunk at 0x0056cfea, then the records
                # 0x0056cff0..); the ordered-data /INCLUDEs below name those tables (_g_0x005ea510 / _g_0x005ea718),
                # so name the import first. (test t24l_dinput8_thunk)
                f.write("/INCLUDE:_DirectInput8Create@20\n")
                for s in inc:
                    f.write("/INCLUDE:%s\n" % s)
                print("--order-data under /OPT:REF: %d /INCLUDE lines (ordered data names an object defines)" % len(inc))
        if "/OPT:REF" in OPT_FLAGS.split():
            # (eqgame's import block keeps an orphan "ADVAPI32.dll"
            # string after SHELL32's name, no ADVAPI32 descriptor; under /OPT:REF this /INCLUDE gives exactly that (+ the
            # Rich (19, 8034) +2); under NOREF it would give an empty descriptor, so REF links only.
            # ADVAPI32.LIB in LIBS alone loads nothing.
            f.write("/INCLUDE:__IMPORT_DESCRIPTOR_ADVAPI32\n")
        f.write("/MAP:\"%s\"\n" % mapf)
        f.write("/OUT:\"%s\"\n" % os.path.join(BUILD, "eqgame%s.exe" % OUT_TAG))
        for o in objs:
            f.write("\"%s\"\n" % o)
        for o in EXTRA_OBJS:
            f.write("\"%s\"\n" % os.path.join(LIBDIR, o))
        if CRT_OBJECTS:   # --crt-objects: 'libcmt(sprintf.obj)' -> members/libcmt__sprintf.obj, in order.json's order
            order = json.load(open(os.path.join(CRT_OBJ_DIR, "order.json"), encoding="utf-8"))["order"]
            paths = [os.path.join(CRT_OBJ_DIR, "members", re.sub(r"^(\w+)\((.+)\)$", r"\1__\2", m)) for m in order]
            missing = [p for p in paths if not os.path.exists(p)]
            if missing:
                print("--crt-objects: %d member objects missing, e.g. %s" % (len(missing), missing[:3]))
                return False
            for p in paths:
                f.write("\"%s\"\n" % p)
            print("--crt-objects: %d C runtime members as objects, eqgame's order (%s)" % (len(paths), CRT_OBJ_DIR))
        libs = [os.path.join(LIBDIR, l) for l in LIBS]
        if CRT_INCLUDE:   # --crt-include: /INCLUDE in eqgame's order, crt_main.lib for libcmt / libcpmt, crt_late.lib after KERNEL32
            inc = [ln.split()[0] for ln in open(CRT_INC_FILE, encoding="utf-8") if ln.strip()]
            crt_sub = {}
            if DEDEFINE:   # --dedefine: C runtime members -> rewritten library copies; see dedefine_crt
                got = dedefine_crt(inc)
                if got is None:
                    return False
                crt_sub, inc = got
            for s in inc:
                f.write("/INCLUDE:%s\n" % s)
            libs = [l for l in libs if os.path.basename(l).lower() not in ("libcmt.lib", "libcpmt.lib")]
            k = [os.path.basename(l).upper() for l in libs].index("KERNEL32.LIB")
            # crt_main.lib right before KERNEL32.LIB, i.e. after IMM32.LIB (eqgame: mss32 / WSOCK32 / dinput8 / IMM32 content
            # before the C runtime, t24_thunks); crt_late.lib right after KERNEL32.LIB
            libs = libs[:k] + [crt_sub.get("crt_main.lib", os.path.join(CRT_INC_DIR, "crt_main.lib")), libs[k],
                               crt_sub.get("crt_late.lib", os.path.join(CRT_INC_DIR, "crt_late.lib"))] + libs[k + 1:]
            print("--crt-include: %d /INCLUDE lines; libraries %s" % (len(inc), ", ".join(os.path.basename(l) for l in libs)))
        for name, path in LIB_SUB:   # --lib-sub (sandbox): a library replaced by a sandbox copy, same place in the search
            k = [os.path.basename(l).lower() for l in libs].index(name.lower())
            libs[k] = path
            print("--lib-sub: %s -> %s" % (name, path))
        if ui_lib:   # --ui-lib: searched right after dxguid.lib (eqgame: dinput8 -> the DirectInput GUIDs -> the UI code)
            k = [os.path.basename(l).lower() for l in libs].index("dxguid.lib")
            libs = libs[:k + 1] + [ui_lib] + libs[k + 1:]
        if IMPORT_ORDER:   # see IMPORT_ORDER; last, after the CRT anchor, --lib-sub and --ui-lib placed theirs
            libs = import_order_libs(libs)
            if libs is None:
                return False
        for l in libs:
            f.write("\"%s\"\n" % l)
    from util import run_subprocess
    t0 = time.time()
    r = run_subprocess([LINKER, "@" + rsp], capture_output=True, text=True, cwd=BUILD, timeout=3600)
    out = (r.stdout or "") + (r.stderr or "")
    with open(os.path.join(BUILD, "link_output%s.txt" % OUT_TAG), "w", encoding="utf-8") as f:
        f.write(out)
    if DEDEFINE:   # --dedefine: the post-link check
        dedefine_check(mapf)
    unres = collections.Counter(); dup = collections.defaultdict(set)
    refby = collections.defaultdict(set)   # unresolved symbol -> the objects whose references it leaves open (World Map tab)
    SYM = r'(?:"[^"]*" \((\S+?)\)|(\S+))'   # C++: "readable name" (decorated); C: the name itself
    for line in out.splitlines():
        m = re.search(r"(?:error|warning) LNK20(?:01|19): unresolved external symbol " + SYM, line)
        if m:
            unres[m.group(1) or m.group(2)] += 1
            refby[m.group(1) or m.group(2)].add(line.split(" : ")[0].strip())
            continue
        m = re.search(r"^(\S+?)\s*:\s*(?:error LNK2005|warning LNK4006): " + SYM + r" already defined in (\S+?)(?:;|$)", line)
        if m:
            dup[m.group(2) or m.group(3)].update([m.group(1), m.group(4)])
    st = symbol_targets()
    game_funcs = set()
    for s in srcs:
        mm = re.match(r"(0x[0-9a-f]{8})_", os.path.basename(s))
        if mm:
            game_funcs.add(int(mm.group(1), 16))
    by_kind = collections.Counter(); examples = collections.defaultdict(list)

    def kind_of(sym):
        if re.match(r"_?_imp__?_?AIL_|^__imp___AIL", sym) or "AIL_" in sym:
            return "mss32 import (mss32.lib)"   # was: IAT from the binary -- stale (user)
        kinds = {target_kind(v, game_funcs) for v in st.get(sym, set())} or {"not in the audit's records"}
        return sorted(kinds)[0] if len(kinds) == 1 else "several target kinds"

    unres_detail = {}; dup_detail = {}   # per symbol, for the World Map tabs
    for sym, n in unres.items():
        k = kind_of(sym)
        by_kind[k] += 1
        if len(examples[k]) < 8:
            examples[k].append(sym)
        unres_detail[sym] = {"target": k, "va": ["0x%08x" % v for v in sorted(st.get(sym, set()))], "from": sorted(refby[sym])}
    for sym, definers in dup.items():
        dup_detail[sym] = {"target": kind_of(sym), "va": ["0x%08x" % v for v in sorted(st.get(sym, set()))], "objects": sorted(definers)}
    resolution, res_ex, res_recs = (resolution_check(mapf, srcs) if os.path.exists(mapf)
                                    and os.path.exists(os.path.join(REPORTS, "double_validated_masked.json"))
                                    and os.path.exists(os.path.join(REPORTS, "name_map.json"))
                                    else ({"map not written" if not os.path.exists(mapf) else
                                           "audit reports not present: reference check skipped (a check, not a build input)": 1}, {}, []))
    res = {
        "resolution_of_game_function_references": resolution, "resolution_examples": res_ex,
        "finished": datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S"),
        "objects": len(objs), "linker_exit": r.returncode, "seconds": round(time.time() - t0),
        "unresolved_symbols": len(unres), "unresolved_by_target": dict(by_kind),
        "duplicate_symbols": len(dup),
        "examples": {k: v for k, v in examples.items()},
        "duplicates": {k: sorted(v)[:4] for k, v in sorted(dup.items())[:400]},
        "unresolved": sorted(unres),
        "unresolved_detail": dict(sorted(unres_detail.items())),   # symbol -> target kind, target address(es) (audit records), referencing objects
        "duplicate_detail": dict(sorted(dup_detail.items())),      # symbol -> target kind, target address(es), every object that defines it
    }
    res["opt"] = OPT_FLAGS
    json.dump(res, open(os.path.join(REPORTS, "link_report%s.json" % OUT_TAG), "w"), indent=1)
    with open(os.path.join(REPORTS, "link_report%s.md" % OUT_TAG), "w", encoding="utf-8") as f:
        f.write("# Link -- %s%s\n\n" % (res["finished"], ("  (" + OPT_FLAGS + ")") if OUT_TAG else ""))
        f.write("objects %d | linker exit %d | unresolved symbols **%d** | duplicate symbols **%d**\n\n" % (
            len(objs), r.returncode, len(unres), len(dup)))
        f.write("| unresolved, by target | symbols |\n|---|---|\n")
        for k, n in by_kind.most_common():
            f.write("| %s | %d |\n" % (k, n))
        f.write("\n| references between game functions (audit records), resolved to | count |\n|---|---|\n")
        for k, n in sorted(resolution.items(), key=lambda x: -x[1]):
            f.write("| %s | %d |\n" % (k, n))
        f.write("\nFull lists: `link_report.json`; raw linker output: `build/link_output.txt`.\n")
    print("linker exit %d in %d s | unresolved %d | duplicates %d" % (r.returncode, res["seconds"], len(unres), len(dup)))
    for k, n in by_kind.most_common():
        print("  %6d  %s   e.g. %s" % (n, k, examples[k][:3]))
    print("references between game functions, resolved to:")
    for k, n in sorted(resolution.items(), key=lambda x: -x[1]):
        print("  %6d  %s   e.g. %s" % (n, k, res_ex.get(k, [""])[:1]))
    if False:   # off: this folder's build writes no docs / tables (they need the project's callgraph and frozen tree, which are not in this folder)
        n = write_linker_object_docs(res_recs, unres_detail, dup_detail, by_kind, res["finished"], len(unres), len(dup))
        print("linker-object docs: %d written to %s" % (n, LINKER_DOCS))
        nu, nd = write_world_map_live(unres_detail, dup_detail, by_kind, res["finished"], len(objs), r.returncode)
        print("World Map live link tables: %d unresolved, %d duplicate rows -> %s" % (nu, nd, os.path.join(WM_DATA, "link_live.js")))
    else:
        print("linker-object docs: not written (sandbox link)")
    return True


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("step", choices=["compile", "link", "all"])
    ap.add_argument("--jobs", type=int, default=8)
    # Test link (a copy of the functions folder without touching the real build or
    # reports. --root = the copy's functions folder; --build = where its objects / map / linker output go; --reports =
    # the folder holding the double_validated_masked.json to resolve against (e.g. the sandbox audit's variants/<id>/),
    # which also receives the link report. Defaults = the real workspace, as before.
    ap.add_argument("--root", help="functions folder to link instead of src/functions")
    ap.add_argument("--build", help="build folder instead of build/ (needed with --root)")
    ap.add_argument("--reports", help="reports folder instead of build/reports/ (needed with --root)")
    # (a sandbox link's own include folder, so edited header copies
    # can be tested; only with --root (and so --build / --reports), never on the real workspace
    ap.add_argument("--include", help="sandbox only (with --root): include folder instead of src/include")
    ap.add_argument("--opt", help="the link's /OPT values, comma-separated (e.g. NOREF,ICF or REF,ICF); writes tagged "
                                  "outputs and no shared docs (default: REF,ICF)")
    ap.add_argument("--order", action="store_true", help="test link with an /ORDER file of the name map's functions in "
                                                          "eqgame address order; adds _order to the output tag")
    ap.add_argument("--order-crt", action="store_true", help="--order plus the C runtime's code symbols from "
                                                              "libs/crt_map.json (not in this folder) at their eqgame addresses; "
                                                              "adds _order_crt to the output tag")
    ap.add_argument("--order-data", action="append", metavar="OBJ", help="--order plus data: OBJ (a sandbox-compiled data "
                                                                         "object) replaces the workspace object of the same name "
                                                                         "and its g_0x data names go in the order file at their "
                                                                         "eqgame addresses; repeatable; adds _data to the output tag")
    ap.add_argument("--order-map", metavar="FILE", help="with --order-data: extra '0xADDR symbol' lines for the order file")
    ap.add_argument("--extra-obj", action="append", metavar="PATH", help="with --order-data (sandbox only): an extra "
                                                                          "object for the link; repeatable; adds _xobj")
    ap.add_argument("--order-cut", action="append", metavar="LO:HI", help="with --order-data (sandbox only): data with an "
                                                                          "eqgame address in [LO,HI) left out of the order "
                                                                          "file; repeatable; adds _cut to the tag")
    ap.add_argument("--lib-sub", action="append", metavar="NAME=PATH", help="with --order-data (sandbox only): library NAME "
                                                                             "replaced by PATH; repeatable; adds _libsub to the tag")
    ap.add_argument("--ui-lib", metavar="FILE", help="test link (sandbox only; with or without --order-data): the UI "
                                                      "library's members from FILE ('0xADDR object.obj KEYSYMBOL' lines, "
                                                      "loaded in the file's order) instead of the list every link builds "
                                                      "itself (UI-range function objects + the UI data "
                                                      "files, after dxguid.lib, UI code left out of the order file); adds "
                                                      "_uilib to the output tag")
    ap.add_argument("--crt-library", action="store_true", help="test link with libcmt as a library only ("
                                                                "every link otherwise takes the C runtime from "
                                                                "crt_main.lib in eqgame's order); adds _crtlib to the "
                                                                "output tag")
    ap.add_argument("--crt-objects", action="store_true", help="test link with the 233 C runtime members as objects in "
                                                                "eqgame's order; adds "
                                                                "_crtobj to the output tag")
    ap.add_argument("--crt-include-file", metavar="FILE", help="test link reading this /INCLUDE list for the C runtime "
                                                                 "instead of crtlib/crt_include.txt; adds _crtinc_<stem> "
                                                                 "to the output tag")
    ap.add_argument("--no-data-placement", action="store_true", help="test link without the data placement every link "
                                                                      "carries (data names ordered, "
                                                                      ".datz merged, dinput8 C++ members, scope-table "
                                                                      "copies); adds _nodp to the output tag")
    ap.add_argument("--object-first", metavar="LIST", help="test link: these objects (comma-separated file names, or "
                                                          "none) go first instead of OBJECT_FIRST; adds _objfirst to "
                                                          "the output tag")
    ap.add_argument("--steering-keep", metavar="LIST", help="test link: these twin symbols (comma-separated, or none) are kept "
                                                             "alive instead of STEERING_KEEP; adds _keep to the output tag")
    ap.add_argument("--dedefine", metavar="LIST", help="test link: rewrite the listed objects' copies per LIST (dedefine / "
                                                        "rename / alias lines; see DEDEFINE), or none; adds _dedef to the "
                                                        "output tag")
    ap.add_argument("--import-order", metavar="FILE", help="test link: the import libraries' slots replaced by FILE's "
                                                            "one-member pieces (see IMPORT_ORDER), or none; adds _imp to "
                                                            "the output tag")
    a = ap.parse_args()
    global FUN, INC, BUILD, OBJ, REPORTS, OPT_FLAGS, OUT_TAG, ORDER, ORDER_CRT, ORDER_DATA, ORDER_MAP, CRT_OBJECTS, CRT_INCLUDE, CRT_INC_FILE, DATA_PLACEMENT
    global OBJECT_FIRST, STEERING_KEEP, DEDEFINE
    if a.dedefine:   # see DEDEFINE (its "_dedef" tag goes last, after every other tag, as the compare reads it)
        DEDEFINE = None if a.dedefine.strip().lower() == "none" else os.path.abspath(a.dedefine)
    if a.opt:
        vals = [v.strip().upper() for v in a.opt.split(",") if v.strip()]
        if not vals or any(not re.match(r"^(NO)?(REF|ICF)(,\d+)?$|^ICF,\d+$", v) for v in vals):
            print("--opt takes REF / NOREF / ICF / NOICF values, comma-separated")
            return 2
        OPT_FLAGS = " ".join("/OPT:%s" % v for v in vals)
        OUT_TAG = "_opt_" + "_".join(v.lower() for v in vals)
    if a.steering_keep:   # see STEERING_KEEP
        STEERING_KEEP = [] if a.steering_keep.strip().lower() == "none" else [v.strip() for v in a.steering_keep.split(",") if v.strip()]
        OUT_TAG += "_keep"
    if a.object_first:   # see OBJECT_FIRST
        OBJECT_FIRST = [] if a.object_first.strip().lower() == "none" else [v.strip() for v in a.object_first.split(",") if v.strip()]
        OUT_TAG += "_objfirst"
    if a.order or a.order_crt or a.order_data:
        ORDER = True
        OUT_TAG += "_order"
    if a.order_crt:
        ORDER_CRT = True
        OUT_TAG += "_crt"
    if a.no_data_placement:
        DATA_PLACEMENT = False
        OUT_TAG += "_nodp"
    if a.crt_library:
        CRT_OBJECTS = False
        CRT_INCLUDE = False
        OUT_TAG += "_crtlib"
    if a.crt_objects:
        CRT_OBJECTS = True
        CRT_INCLUDE = False
        OUT_TAG += "_crtobj"
    if a.crt_include_file:
        if not os.path.isfile(a.crt_include_file):
            print("--crt-include-file: no such file %s" % a.crt_include_file)
            return 2
        CRT_INC_FILE = os.path.abspath(a.crt_include_file)
        OUT_TAG += "_crtinc_" + re.sub(r"\W", "_", os.path.splitext(os.path.basename(a.crt_include_file))[0])
    if a.order_data:
        if a.step == "compile":
            print("--order-data is for a link")
            return 2
        objs = []
        for o in a.order_data:   # an object, or a folder = every .obj in it (480 objects overflow the command line)
            if os.path.isdir(o):
                objs += sorted(os.path.join(o, f) for f in os.listdir(o) if f.lower().endswith(".obj"))
            elif os.path.isfile(o):
                objs.append(o)
            else:
                print("--order-data: no such object or folder %s" % o)
                return 2
        ORDER_DATA = [os.path.abspath(o) for o in objs]
        OUT_TAG += "_data"
    if a.order_map:
        if not a.order_data:
            print("--order-map needs --order-data")
            return 2
        for line in open(a.order_map, encoding="utf-8"):
            p = line.split()
            if len(p) >= 2 and p[0].lower().startswith("0x"):
                ORDER_MAP.append((int(p[0], 16), p[1]))
    if a.extra_obj:
        if not a.order_data:
            print("--extra-obj needs --order-data (a sandbox link)")
            return 2
        for p in a.extra_obj:
            if not os.path.isfile(p):
                print("--extra-obj: no such file %s" % p)
                return 2
            EXTRA_SB.append(os.path.abspath(p))
        OUT_TAG += "_xobj"
    if a.order_cut:
        if not a.order_data:
            print("--order-cut needs --order-data (a sandbox link)")
            return 2
        for v in a.order_cut:
            lo, _c, hi = v.partition(":")
            ORDER_CUT.append((int(lo, 16), int(hi, 16)))
        OUT_TAG += "_cut"
    if a.lib_sub:
        if not a.order_data:
            print("--lib-sub needs --order-data (a sandbox link)")
            return 2
        for v in a.lib_sub:
            n, _eq, p = v.partition("=")
            if not p or not os.path.isfile(p):
                print("--lib-sub: NAME=PATH with an existing PATH, got %s" % v)
                return 2
            LIB_SUB.append((n, os.path.abspath(p)))
        OUT_TAG += "_libsub"
    if a.ui_lib:   # without --order-data: today's link + the UI library only; tagged, no shared docs
        if a.step == "compile":
            print("--ui-lib is for a link")
            return 2
        if not os.path.isfile(a.ui_lib):
            print("--ui-lib: no such file %s" % a.ui_lib)
            return 2
        global UI_LIB
        UI_LIB = os.path.abspath(a.ui_lib)
        OUT_TAG += "_uilib"
    global IMPORT_ORDER
    if a.import_order:   # see IMPORT_ORDER; tagged before _dedef (which goes last)
        IMPORT_ORDER = None if a.import_order.strip().lower() == "none" else os.path.abspath(a.import_order)
        if IMPORT_ORDER and not os.path.isfile(IMPORT_ORDER):
            print("--import-order: no such file %s" % IMPORT_ORDER)
            return 2
        OUT_TAG += "_imp"
    if a.dedefine:   # see DEDEFINE; last, so `compare --dedefine` finds the link by the same tag
        OUT_TAG += "_dedef"
    if a.root:
        if not (a.build and a.reports):
            print("--root needs --build and --reports (so the real build and reports are never written)")
            return 2
        FUN = os.path.abspath(a.root)
    if a.build:
        BUILD = os.path.abspath(a.build)
        OBJ = os.path.join(BUILD, "obj")
    if a.reports:
        REPORTS = os.path.abspath(a.reports)
    if not a.dedefine:   # the default link runs the de-define step with the list
        # src/dedefine.txt, next to compiler_generated.txt (a --root sandbox reads its own); no file = the step is off
        p = os.path.join(os.path.dirname(FUN), "dedefine.txt")
        DEDEFINE = p if os.path.isfile(p) else None
        if DEDEFINE:
            print("dedefine: the default list %s" % DEDEFINE)
    if not a.import_order:   # the default link reads src/import_order.txt (a --root sandbox its own); none = off
        p = os.path.join(os.path.dirname(FUN), "import_order.txt")
        IMPORT_ORDER = p if os.path.isfile(p) else None
        if IMPORT_ORDER:
            print("import order: the default file %s" % IMPORT_ORDER)
    if a.include:
        if not a.root:
            print("--include is for sandbox links only: it needs --root (with --build and --reports)")
            return 2
        INC = os.path.abspath(a.include)
    srcs, todo = _read_step(a.step)   # the only part that holds the source lock
    if a.step in ("compile", "all"):
        if not do_compile(a.jobs, srcs, todo) and a.step == "all":
            return 1
    if a.step in ("link", "all"):
        do_link(srcs)
    return 0


if __name__ == "__main__":
    # Multi-window change: one link at a time (the build folder is shared). Lock
    # rework the same day ("fix it so windows stop blocking"): the source lock is held only while
    # _read_step reads and copies the source; compiles read the copy, so installs never wait for a link.
    from util import tool_lock
    if any(a in ("-h", "--help") for a in sys.argv[1:]):
        sys.exit(main())
    # compare: the linked exe vs eqgame through the map, read-only. It takes the link lock
    # itself, only while it copies the exe + map, so it never holds up another window's link while comparing.
    if sys.argv[1:2] == ["compare"]:
        print("compare: not part of this folder's build (it reads eqgame)")
        sys.exit(2)
    _what = ("link.py " + " ".join(sys.argv[1:]))[:200]
    with tool_lock("link", what=_what):
        sys.exit(main())
