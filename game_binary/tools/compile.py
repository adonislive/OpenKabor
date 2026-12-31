"""compile.py -- the build's compile step: one source file -> one object, with the matched VC6 compiler.

Every path is inside this folder. link.py uses compile_o1 and SRC_INCLUDE.

  cl.exe <flags> /MT /Gy [/GX] /I"<SRC_INCLUDE>" /c /Fo"<obj>" "<src>"

<flags> = the file's own `// COMPILE_FLAGS:` line (in its leading comment block), else /O1; /GX unless the flags
contain /GX-. Run in toolchain_matched/ with INCLUDE = toolchain_matched/include (the system headers) and
LIB = toolchain_matched/libs. link.py sets SRC_INCLUDE (the workspace headers) before it compiles.
"""
import os
import subprocess
import sys

sys.dont_write_bytecode = True   # no tools/__pycache__ when run directly, not through build.py
from util import run_subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
FOLDER = os.path.normpath(os.path.join(HERE, ".."))
MSVC_BIN = os.path.join(FOLDER, "toolchain_matched")
MSVC_INCLUDE = os.path.join(MSVC_BIN, "include")
MSVC_LIB = os.path.join(MSVC_BIN, "libs")
SRC_INCLUDE = os.path.join(FOLDER, "src", "include")


def compile_o1(source_path, obj_path):
    """Compile source_path to obj_path. Returns (success, compiler output)."""
    opt_flags = '/O1'
    try:
        with open(source_path, 'r', encoding='utf-8', errors='replace') as f:
            for line in f:
                stripped = line.strip()
                if stripped.startswith('// COMPILE_FLAGS:'):
                    opt_flags = stripped.split(':', 1)[1].strip()
                    break
                # Skip blank lines so a leading blank doesn't hide the directive.
                if not stripped:
                    continue
                if not stripped.startswith('//'):
                    break
    except Exception:
        pass
    gx_flag = '/GX' if '/GX-' not in opt_flags else ''
    cmd = (
        'cmd.exe /c "'
        'cd /d {bin} && '
        'set PATH={bin};%PATH% && '
        'set INCLUDE={inc}&& '
        'set LIB={lib} && '
        'cl.exe {opt} /MT /Gy {gx} /I"{srcinc}" /c /Fo"{obj}" "{src}"'
        '"'
    ).format(
        bin=MSVC_BIN,
        inc=MSVC_INCLUDE,
        lib=MSVC_LIB,
        srcinc=SRC_INCLUDE,
        obj=obj_path,
        src=source_path,
        opt=opt_flags,
        gx=gx_flag,
    )
    try:
        result = run_subprocess(
            cmd, capture_output=True, text=True, timeout=30, shell=True
        )
        success = result.returncode == 0 and os.path.exists(obj_path)
        return success, result.stdout + result.stderr
    except subprocess.TimeoutExpired:
        return False, "compile timeout"
    except Exception as e:
        return False, str(e)
