"""util.py -- the shared helpers this folder's build tools use.

Trimmed from the project's tools/util.py ( to keeping only what the build uses): the project
copy also holds the solving / swarm / callgraph helpers, which the build never calls. Kept here, unchanged in behaviour:
  run_subprocess()    subprocess.run with CREATE_NO_WINDOW on Windows (every tool's child processes)
  private_obj_path()  a folder private to this process and thread, under build/private/ (link.py's compile snapshot)
  tool_lock()         a wait-your-turn lock between processes (Windows LockFileEx), under build/locks/
"""
import json
import os
import re
import subprocess
import sys
import time
import atexit as _atexit
import contextlib as _contextlib
import shutil as _shutil
import threading as _threading

CREATE_NO_WINDOW = 0x08000000

FOLDER = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
PRIVATE_OBJ_ROOT = os.path.join(FOLDER, "build", "private")
LOCKS_DIR = os.path.join(FOLDER, "build", "locks")
LOCK_LOG = os.path.join(LOCKS_DIR, "lock_log.jsonl")
_PRIVATE_DIRS = set()
_PRIVATE_MUTEX = _threading.Lock()
_PRIVATE_SWEPT = [False]


def run_subprocess(*args, **kwargs):
    """Wrapper around subprocess.run() that injects creationflags=CREATE_NO_WINDOW on Windows.

    Accepts the same arguments as subprocess.run().
    """
    if sys.platform == "win32":
        kwargs.setdefault("creationflags", CREATE_NO_WINDOW)
    return subprocess.run(*args, **kwargs)


def pid_alive(pid):
    """True if a process with this id is running."""
    if pid == os.getpid():
        return True
    if pid <= 0:
        return False
    if sys.platform != "win32":
        try:
            os.kill(pid, 0)   # POSIX probe only (on Windows os.kill would terminate the process)
            return True
        except OSError:
            return False
    import ctypes
    from ctypes import wintypes
    k32 = ctypes.WinDLL("kernel32", use_last_error=True)
    k32.OpenProcess.restype = wintypes.HANDLE
    k32.OpenProcess.argtypes = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
    k32.GetExitCodeProcess.argtypes = [wintypes.HANDLE, ctypes.POINTER(wintypes.DWORD)]
    k32.CloseHandle.argtypes = [wintypes.HANDLE]
    h = k32.OpenProcess(0x1000, False, pid)   # PROCESS_QUERY_LIMITED_INFORMATION
    if not h:
        return ctypes.get_last_error() == 5   # access denied: the process exists
    try:
        code = wintypes.DWORD()
        if not k32.GetExitCodeProcess(h, ctypes.byref(code)):
            return True
        return code.value == 259               # STILL_ACTIVE
    finally:
        k32.CloseHandle(h)


def _remove_private_dirs():
    for d in list(_PRIVATE_DIRS):
        _shutil.rmtree(d, ignore_errors=True)


def private_obj_path(source_path, suffix=""):
    """build/private/p<pid>_t<thread>/<source stem><suffix>.obj

    Private to this process and thread. The folder is removed when the process exits; folders
    left by processes that are no longer running are swept the first time a process asks."""
    d = os.path.join(PRIVATE_OBJ_ROOT, "p%d_t%d" % (os.getpid(), _threading.get_ident()))
    with _PRIVATE_MUTEX:
        if not _PRIVATE_SWEPT[0]:
            _PRIVATE_SWEPT[0] = True
            _atexit.register(_remove_private_dirs)
            try:
                for name in os.listdir(PRIVATE_OBJ_ROOT):
                    m = re.match(r"^p(\d+)_t\d+$", name)
                    if m and not pid_alive(int(m.group(1))):
                        _shutil.rmtree(os.path.join(PRIVATE_OBJ_ROOT, name), ignore_errors=True)
            except OSError:
                pass
        if d not in _PRIVATE_DIRS:
            os.makedirs(d, exist_ok=True)
            _PRIVATE_DIRS.add(d)
    return os.path.join(d, os.path.splitext(os.path.basename(source_path))[0] + suffix + ".obj")


def _win_lock_api():
    import ctypes
    from ctypes import wintypes

    class OVERLAPPED(ctypes.Structure):
        _fields_ = [("Internal", ctypes.c_size_t), ("InternalHigh", ctypes.c_size_t),
                    ("Offset", wintypes.DWORD), ("OffsetHigh", wintypes.DWORD),
                    ("hEvent", wintypes.HANDLE)]
    k32 = ctypes.WinDLL("kernel32", use_last_error=True)
    k32.LockFileEx.argtypes = [wintypes.HANDLE, wintypes.DWORD, wintypes.DWORD, wintypes.DWORD,
                               wintypes.DWORD, ctypes.POINTER(OVERLAPPED)]
    k32.LockFileEx.restype = wintypes.BOOL
    k32.UnlockFileEx.argtypes = [wintypes.HANDLE, wintypes.DWORD, wintypes.DWORD, wintypes.DWORD,
                                 ctypes.POINTER(OVERLAPPED)]
    k32.UnlockFileEx.restype = wintypes.BOOL
    return ctypes, k32, OVERLAPPED


def _try_lock(fh, shared):
    if sys.platform != "win32":
        import fcntl
        try:
            fcntl.flock(fh.fileno(), (fcntl.LOCK_SH if shared else fcntl.LOCK_EX) | fcntl.LOCK_NB)
            return True
        except OSError:
            return False
    import msvcrt
    ctypes, k32, OVERLAPPED = _win_lock_api()
    ov = OVERLAPPED()
    flags = 0x1 | (0 if shared else 0x2)   # LOCKFILE_FAIL_IMMEDIATELY | LOCKFILE_EXCLUSIVE_LOCK
    return bool(k32.LockFileEx(msvcrt.get_osfhandle(fh.fileno()), flags, 0, 1, 0, ctypes.byref(ov)))


def _unlock(fh):
    if sys.platform != "win32":
        import fcntl
        fcntl.flock(fh.fileno(), fcntl.LOCK_UN)
        return
    import msvcrt
    ctypes, k32, OVERLAPPED = _win_lock_api()
    ov = OVERLAPPED()
    k32.UnlockFileEx(msvcrt.get_osfhandle(fh.fileno()), 0, 1, 0, ctypes.byref(ov))


def lock_holders(name):
    """Who holds a tool lock now: the holder records of running processes (stale ones removed)."""
    d = os.path.join(LOCKS_DIR, name + ".holders")
    out = []
    try:
        names = os.listdir(d)
    except OSError:
        return out
    for fn in names:
        p = os.path.join(d, fn)
        try:
            with open(p, encoding="utf-8") as fh:
                info = json.load(fh)
        except (OSError, ValueError):
            continue
        if pid_alive(int(info.get("pid", 0))):
            out.append(info)
        else:
            try:
                os.remove(p)
            except OSError:
                pass
    return out


def _held_locks():
    return [n for n in os.environ.get("TAKP_TOOL_LOCKS", "").split(",") if n]


@_contextlib.contextmanager
def tool_lock(name, shared=False, what=None, poll=1.0):
    """Wait-your-turn lock between processes. While it waits it prints who holds the lock (every 30 s);
    a lock this process or a parent already holds is taken as held (TAKP_TOOL_LOCKS)."""
    held = _held_locks()
    if name in held:
        yield
        return
    os.makedirs(LOCKS_DIR, exist_ok=True)
    mode = "shared" if shared else "exclusive"
    fh = open(os.path.join(LOCKS_DIR, name + ".lock"), "a+b")
    t_asked = time.time()
    try:
        waited, last_note = 0.0, None
        while not _try_lock(fh, shared):
            now = time.time()
            if last_note is None or now - last_note >= 30:
                who = "; ".join("pid %s, %s, %s, since %s" % (h.get("pid"), h.get("mode"), h.get("what"),
                                                              h.get("since"))
                                for h in lock_holders(name)) or "holder not recorded"
                print("  waiting for the '%s' lock (%s) -- held by: %s" % (name, mode, who), flush=True)
                last_note = now
            time.sleep(poll)
            waited += poll
        if waited:
            print("  got the '%s' lock (%s) after %.0f s" % (name, mode, waited), flush=True)
        hp = os.path.join(LOCKS_DIR, name + ".holders", "%d.json" % os.getpid())
        try:
            os.makedirs(os.path.dirname(hp), exist_ok=True)
            with open(hp, "w", encoding="utf-8") as f:
                json.dump({"pid": os.getpid(), "mode": mode,
                           "what": what or " ".join([os.path.basename(sys.argv[0])] + sys.argv[1:])[:200],
                           "since": time.strftime("%Y-%m-%d %H:%M:%S")}, f)
        except OSError:
            hp = None
        os.environ["TAKP_TOOL_LOCKS"] = ",".join(held + [name])
        t_got = time.time()
        try:
            yield
        finally:
            os.environ["TAKP_TOOL_LOCKS"] = ",".join(n for n in _held_locks() if n != name)
            if hp:
                try:
                    os.remove(hp)
                except OSError:
                    pass
            _unlock(fh)
            _log_lock_use(name, mode, what, t_asked, t_got, time.time())
    finally:
        fh.close()


def _log_lock_use(name, mode, what, t_asked, t_got, t_released):
    """One line per lock use in build/locks/lock_log.jsonl (waited_s, held_s, which tool, which pid)."""
    try:
        line = json.dumps({"lock": name, "mode": mode, "pid": os.getpid(),
                           "what": (what or " ".join([os.path.basename(sys.argv[0])] + sys.argv[1:]))[:160],
                           "asked": time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(t_asked)),
                           "waited_s": round(t_got - t_asked, 1), "held_s": round(t_released - t_got, 1)})
        with open(LOCK_LOG, "a", encoding="utf-8") as f:
            f.write(line + "\n")
    except OSError:
        pass
