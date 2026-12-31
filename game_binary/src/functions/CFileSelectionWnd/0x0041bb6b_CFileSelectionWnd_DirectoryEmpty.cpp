// 0x0041bb6b CFileSelectionWnd_DirectoryEmpty -- a member (thiscall, RET 8; was the free __stdcall isDirectoryExists, which its
// caller already reached with this in ECX). MMOBUGS's list's name only (EQClasses.h:1907, bool DirectoryEmpty(IShellFolder*,
// _ITEMIDLIST*); ours keeps char and the int ids); ours: isDirectoryExists. It returns 1 when FindFirstFileA (IAT 0x005e317c)
// finds nothing in the folder, or its path can't be read; 0 when it finds a file, and for a "::" shell item. So it answers
// "empty", not "exists". Caller: UpdateFileList 0x0041bd2d.
// SEH __EH_prolog, path-building + FindFirstFileA directory check.
// Params: pSF (IShellFolder*), pidl (int) -- both dead after GetPath 0x0041c0f0,
// their home slots [EBP+8]/[EBP+0xc] get reused for the CXStr temporaries.
// NRVO named sub/sub2 -> correct [ebp+8]/[ebp+0xc] slot allocation.


extern "C" __declspec(dllimport) int __stdcall FindFirstFileA(const char*, void*);   // 0x005e317c FindFirstFileA IAT slot
extern "C" __declspec(dllimport) int __stdcall FindClose(int);                  // 0x005e3200 FindClose IAT slot

#include "CXStr.h"
#include "CFileSelectionWnd.h"
struct IShellFolder;   // 0x0041c0f0 definer's parameter type

struct FindData_idx { char data[0x140]; };

char CFileSelectionWnd::DirectoryEmpty(int pSF, int pidl)   // 0x0041bb6b
{
    char isDir = 1;
    int zero = 0;
    int h = 0;
    CXStr path;

    int hr = GetPath((IShellFolder*)pSF, pidl, 1, &path);   // 0x0041c0f0 (this still in ECX from the entry, as eqgame calls it)
    if (hr >= zero) {
        char eq = (path.Left(2).Compare(CXStr("::"), zero) == zero);   // 0x005fcf3c
        if (eq)
            return 0;

        char neq = (path.Right(1).Compare('\\', zero) != zero);
        if (neq)
            path += CXStr('\\');

        path += CXStr("*.*");   // 0x005fcf38

        FindData_idx findData;
        h = FindFirstFileA(path.operator char*(), &findData); // 0x005e317c
        if (h != -1) {
            FindClose(h); // 0x005e3200
            isDir = 0;
        }
    }

    return isDir;
}
