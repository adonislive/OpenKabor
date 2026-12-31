// COMPILE_FLAGS: /O2 /Ob2
/* CXStr's data; the section name gives each zero-filled one its address; data_names.csv has the first of the others.
   gCXStrAccess is the lock of the lists of unused strings. The compiler makes two functions from its definition:
   - 0x10070f00 (CXStrCriticalSection_StaticInit here before): the start-up code calls it, by the slot at 0x100da00c that the compiler makes
     too: sets the lock up, and has it taken down again at the exit. Without /Ob2 it comes out in pieces;
   - 0x10070f60 (CXStrCriticalSection_AtexitDestructor here before): called at the exit: takes the lock down. Strings that are freed later
     are freed without a lock. */
#include "CXStr.h"

extern "C" char emptyText[];            /* 0x1064658c: the empty text, below; the name is ours */

CXStrCacheEntry gFreeLists[5] = {       /* 0x100f9088: strings no longer used, by size */
    { 0x20, 0 },
    { 0x80, 0 },
    { 0x200, 0 },
    { 0x10000, 0 },
    { 0, 0 },
};
char* emptyStr = emptyText;             /* 0x100f90b0: no code of the DLL uses it; it points to 0x1064658c */
#pragma bss_seg(".datz$10646560")
CMutexSyncCounted gCXStrAccess;         /* 0x10646560: the lock */
#pragma bss_seg(".datz$10646580")
int gInErrorState;                      /* 0x10646580: 1 when memory has run out */
#pragma bss_seg(".datz$10646584")
int CXStrSingleton::active;             /* 0x10646584: 1 while the lists may be used: set at the start, taken back at the exit */
#pragma bss_seg(".datz$10646588")
wchar_t emptyUnicode[1];                /* 0x10646588: the empty wide text, L"" in the original; it has a name here to have its place */
#pragma bss_seg(".datz$1064658c")
extern "C" { char emptyText[1]; }       /* 0x1064658c: the empty text, "" in the original; zutil.c uses it too */
#pragma bss_seg(".datz$10646834")
int CMutexSync_isValid;                 /* 0x10646834: how many critical sections there are */
#pragma bss_seg()

/* unused: nothing in the DLL reads or writes the variables below; each fills the room between its neighbours */
#pragma bss_seg(".datz$10646590")
char g_0x10646590[632];                 /* 0x10646590 */
#pragma bss_seg()
