// The same code as eqgame 0x00564f30 (functions/PackFS/0x00564f30_PackFS_PackFS.cpp).
extern char _initCS; // 0x100f99d8
typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION*);

#include "PackFS.h"
extern "C" CRITICAL_SECTION _packfsCS;   // 0x10a4fa88
// 0x100825a0 PackFS::PackFS: the first one makes the critical section of the pack files ready.
PackFS::PackFS()   // 0x100825a0 the ctor
{
    if (_initCS) {   // 0x100f99d8
        InitializeCriticalSection(&_packfsCS);   // 0x10a4fa88
        _initCS = 0;   // 0x100f99d8
    }
}
