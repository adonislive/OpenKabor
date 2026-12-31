// 0x005504da Mp3Manager::loadMusicPlaylist (ours; MMOBUGS Add, a note: adds every file a wildcard path names; returns how many)
// Member function, ECX=this, 1 stack arg (char* filePath), RET 4
// The loadAudioFile calls keep this in [EBP-4]

// Minimal Win32 types (no windows.h)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strrchr (the real C runtime header)
typedef int                BOOL;
typedef void *             HANDLE;
typedef unsigned long      DWORD;
typedef const char *       LPCSTR;
typedef char *             LPSTR;

#define MAX_PATH 260
#define WINAPI __stdcall
#define INVALID_HANDLE_VALUE ((HANDLE)(-1))
#define NULL 0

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
    __declspec(selectany) int g_0x0060449c = 0x73257325;  // "%s%s" format string

    // IAT-style Win32 function pointer globals
    extern __declspec(dllimport) HANDLE WINAPI FindFirstFileA(LPCSTR, WIN32_FIND_DATAA*); // 0x005e317c FindFirstFileA
    extern __declspec(dllimport) DWORD  WINAPI GetFullPathNameA(LPCSTR, DWORD, LPSTR, LPSTR*); // 0x005e3114 GetFullPathNameA
    extern __declspec(dllimport) BOOL   WINAPI FindNextFileA(HANDLE, WIN32_FIND_DATAA*); // 0x005e3178 FindNextFileA
}

// Link steering, on purpose (Mp3Manager pass): an unused 3-argument member that returns 0, first in this
// object as the old stub (EQ_lmp_v::g_0x005505b3) was. Link 8447's identical-code fold picks each group's survivor
// from one array of the objects' code COMDATs (tools/link.py, OBJECT_FIRST); without this one, unreferenced as it is,
// CXStr::Empty's group left 0x00570af0 (build: 0 of 4).
struct tu_context_005504da_1 { int twin(char*, int, int); };
int tu_context_005504da_1::twin(char*, int, int) { return 0; }

#pragma optimize("y", off)
#include "Mp3Manager.h"
int Mp3Manager::loadMusicPlaylist(char* filePath)   // 0x005504da
{
    char directoryPath[512];
    WIN32_FIND_DATAA findData;
    char filePathBuffer[512];
    char fullPathBuffer[512];
    char* lastSeparator;
    HANDLE findHandle;
    int totalFilesLoaded;

    strcpy(directoryPath, filePath);  // 0x005c63c0
    lastSeparator = strrchr(directoryPath, '\\');  // 0x005c7090
    if (lastSeparator == NULL) {
        lastSeparator = strrchr(directoryPath, ':');  // 0x005c7090
        if (lastSeparator == NULL) {
            directoryPath[0] = '\0';
            goto LAB_skip;
        }
    }
    lastSeparator[1] = '\0';
LAB_skip:
    findHandle = FindFirstFileA(filePath, &findData); // 0x005e317c
    totalFilesLoaded = 0;
    if (findHandle != INVALID_HANDLE_VALUE) {
        do {
            sprintf(filePathBuffer, (const char*)&g_0x0060449c,  // 0x005c5f6c
                         directoryPath, findData.cFileName);
            GetFullPathNameA(filePathBuffer, 0x200, fullPathBuffer, // 0x005e3114
                         (LPSTR*)&filePath);
            totalFilesLoaded += loadAudioFile(fullPathBuffer, 0, 0); // 0x005505b3
        } while (FindNextFileA(findHandle, &findData)); // 0x005e3178
    }
    return totalFilesLoaded;
}
#pragma optimize("", on)
