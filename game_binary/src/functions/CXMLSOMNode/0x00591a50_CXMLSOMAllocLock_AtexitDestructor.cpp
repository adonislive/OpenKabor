extern "C" unsigned char g_0x00809d00[];   // 0x00809d00, the 4 bytes after CScreenPieceTemplate_c_tiEmpty (split)
extern int g_0x0080a0ec; // raised by the lock's ctor, lowered by its dtor, tested by each lock (Mac / MMOBUGS's CMutexSync has one static int, isValid)
#include "Interlocked.h"

extern "C" char g_CXMLSOMAllocLock;   // 0x00809d08

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);

#pragma optimize("t", on)
void CXMLSOMAllocLock_AtexitDestructor()   // 0x00591a50
{
    // Left on purpose: FlagByte is the one-time flag at 0x00809d01, byte +0x1 of the 4-byte zero-fill g_0x00809d00 (CStmlWnd_data.cpp; split from the old g_0x00809ce8 block),
    // which has no symbol of its own, so it is reached by offset (0x00809d01).
    struct FlagByte { char b; };
    FlagByte* fb = (FlagByte*)((char*)((unsigned char*)&g_0x00809d00 + 0x1));   // 0x00809d01
    if (!(fb->b & 1)) {
        fb->b |= 1;
        DeleteCriticalSection((void*)&g_CXMLSOMAllocLock);   // 0x00809d08
        int zero;
        INTERLOCKED_DECREMENT_DIRECT(g_0x0080a0ec, zero);
    }
}
