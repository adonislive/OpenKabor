#include "CLoadskinWnd.h"
// 0x00425f6a CLoadskinWnd_UpdateSkinList
// __thiscall, this=ESI (callee-saved ESI/EDI)
// Pattern: ClearAllSel + vtable[0x114] DeleteAll + FindFirstFileA loop + CXStr+AddString

#include "CListWnd.h"
#include "CButtonWnd.h"
typedef int                BOOL;
typedef void *             HANDLE;
typedef unsigned long      DWORD;
typedef const char *       LPCSTR;
#define WINAPI __stdcall
#define MAX_PATH 260

struct FILETIME { DWORD dwLowDateTime; DWORD dwHighDateTime; };
struct WIN32_FIND_DATAA {
    DWORD    dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD    nFileSizeHigh;
    DWORD    nFileSizeLow;
    DWORD    dwReserved0;
    DWORD    dwReserved1;
    char     cFileName[MAX_PATH];
    char     cAlternateFileName[14];
};

extern "C" {
    __declspec(dllimport) HANDLE WINAPI FindFirstFileA(LPCSTR, WIN32_FIND_DATAA*); // 0x005e317c FindFirstFileA
    __declspec(dllimport) BOOL   WINAPI FindNextFileA(HANDLE, WIN32_FIND_DATAA*); // 0x005e3178 FindNextFileA
    __declspec(dllimport) BOOL   WINAPI FindClose(HANDLE);                    // 0x005e3200 FindClose
}

#include "CXStr.h"




void CLoadskinWnd::UpdateSkinList()   // 0x00425f6a
{
    if (SkinList) {
        SkinList->ClearAllSel(); // 0x00579cc0
        SkinList->DeleteAll();
        WIN32_FIND_DATAA fd;
        HANDLE h = FindFirstFileA(".\\UIFiles\\*.*", &fd); // 0x005e317c; 0x005fd4b0
        if (h != (HANDLE)-1) {
            do {
                if ((fd.dwFileAttributes & 0x10) && fd.cFileName[0] != '.') {
                    SkinList->AddString(fd.cFileName, -1, 0, 0); // 0x005797a0
                }
            } while (FindNextFileA(h, &fd)); // 0x005e3178
        }
        FindClose(h); // 0x005e3200
    }
    if (LoadButton) {
        LoadButton->IsEnabled &= 0;
    }
}
