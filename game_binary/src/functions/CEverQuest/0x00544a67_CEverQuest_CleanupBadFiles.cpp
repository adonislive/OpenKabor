// 0x00544a67 CEverQuest_CleanupBadFiles (PPC CEverQuest::CleanupBadFiles, in this slot; MMOBUGS EQClasses.h:1719 the same;
// Mac has no such name; our earlier name backupMilesSoundSystemFiles named only its first half): it moves the obsolete
// Miles mss*.* drivers into the backup folder, then deletes a list of bad files. A free function here, in the
// class-prefixed form of our stand-ins for CEverQuest members: tried as the member CEverQuest::CleanupBadFiles
//, the new member in CEverQuest.h renamed MainThread's (0x005589d1) and EventThread's (0x00558d39) $T scope tables, which
// link_facts/scope_tables.txt pins, and moved code 8 bytes from 0x00505cfd: 0 of 4, put back.
// __cdecl void, EBP frame, EBX/ESI/EDI callee-saved
// Two loops: (1) FindFirstFile/MoveFileA loop, (2) array-of-strings loop
//
// IAT-style: Win32 APIs are function-pointer globals at fixed addresses (0x5e3130/34/78/7c/3200).
// MoveFileA is called twice -> compiler caches it in EBX before the first loop.

#include <stdio.h>  // remove (the real C runtime header)
#include <direct.h>  // _mkdir (the real C runtime header)
extern "C" int __cdecl sprintf(char*, const char*, ...);

// Minimal Win32 types (no windows.h)
typedef int                BOOL;
typedef void *             HANDLE;
typedef unsigned short     WORD;
typedef unsigned long      DWORD;
typedef const char *       LPCSTR;

#define MAX_PATH 260
#define WINAPI __stdcall

struct FILETIME { DWORD dwLowDateTime; DWORD dwHighDateTime; };
struct SYSTEMTIME { WORD wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds; };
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
    // IAT-style Win32 function pointer globals (these live at fixed addresses)
    extern __declspec(dllimport) HANDLE WINAPI FindFirstFileA(LPCSTR, WIN32_FIND_DATAA*); // 0x005e317c FindFirstFileA
    extern __declspec(dllimport) BOOL   WINAPI FileTimeToSystemTime(const FILETIME*, SYSTEMTIME*); // 0x005e3134 FileTimeToSystemTime
    extern __declspec(dllimport) BOOL   WINAPI FindNextFileA(HANDLE, WIN32_FIND_DATAA*); // 0x005e3178 FindNextFileA
    extern __declspec(dllimport) BOOL   WINAPI FindClose(HANDLE);                    // 0x005e3200 FindClose
    extern __declspec(dllimport) BOOL   WINAPI MoveFileA(LPCSTR, LPCSTR);            // 0x005e3130 MoveFileA


}
extern char* g_0x006117e4[]; // best guess: lpExistingFileName_006117e4
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

extern "C" void __cdecl CEverQuest_CleanupBadFiles()   // 0x00544a67
{
    SYSTEMTIME fileTime;
    WIN32_FIND_DATAA findData;
    char backupPath[512];

    _mkdir("backup");  // 0x005d81c2; 0x00613c64
    fdebug("Deleting obsolete sound drivers.\n");   // 0x00564b10; 0x00613c40

    HANDLE h = FindFirstFileA("mss*.*", &findData); // 0x005e317c; 0x00613c38
    BOOL (WINAPI* const pMoveFile)(LPCSTR, LPCSTR) = MoveFileA; // 0x005e3130
    if (h) {
        do {
            FileTimeToSystemTime(&findData.ftLastWriteTime, &fileTime); // 0x005e3134
            if (fileTime.wYear < 0x7d2 ||
                (fileTime.wYear == 0x7d2 && fileTime.wMonth < 7)) {
                sprintf(backupPath, "backup\\%s", findData.cFileName);  // 0x00613c2c
                if (!pMoveFile(findData.cFileName, backupPath)) {
                    remove(findData.cFileName);  // 0x005ca27d
                }
            }
        } while (FindNextFileA(h, &findData)); // 0x005e3178
        FindClose(h); // 0x005e3200
    }

    fdebug("Deleting bad files list.\n");   // 0x00564b10; 0x00613c10

    char* str = *g_0x006117e4;
    if (str[0] != 0) {
        char** p = g_0x006117e4;
        char** next = p;
        do {
            sprintf(backupPath, "backup\\%s", str);  // 0x00613c2c
            pMoveFile(*p, backupPath);
            remove(*p);  // 0x005ca27d
            ++next;
            str = *next;
            p = next;
        } while (str[0] != 0);
    }
}

// Link-steering item, NOT recovered source: a never-called function that names WideCharToMultiByte + GetLocaleInfoA, so the
// link resolves it at eqgame's place in its DLL's import order; /OPT:REF drops the function itself.
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int, unsigned long, const unsigned short*, int, char*, int, const char*, int*);
extern "C" __declspec(dllimport) int __stdcall GetLocaleInfoA(unsigned long, unsigned long, char*, int);
void tu_context_00544a67_1() { GetLocaleInfoA(0, 0, 0, 0); WideCharToMultiByte(0, 0, 0, 0, 0, 0, 0, 0); }   // named in reverse: within one function the later name resolves first (t24k)
