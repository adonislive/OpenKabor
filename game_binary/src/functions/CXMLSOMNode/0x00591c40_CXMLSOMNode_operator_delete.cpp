extern int g_CXMLSOMAllocLockDepth; // 0x00809d20; the lock's count (with g_CXMLSOMAllocLock, Mac / MMOBUGS's CXMLSOMNode::mutexAccess)
extern int g_0x0080a0ec; // raised by the lock's ctor, lowered by its dtor, tested by each lock (Mac / MMOBUGS's CMutexSync has one static int, isValid)

// 0x00591c40 CXMLSOMNode::operator delete (Mac / MMOBUGS operator delete(void*)): the slot back onto the free list

#include "Interlocked.h"

extern "C" void* g_0x00809d24;   // Mac / MMOBUGS's CXMLSOMNode::pFreeHead (the free slots)

// Left on purpose: CRITICAL_SECTION is Win32's (0x18 bytes), declared here by its size with the imports this file calls, so the
// file needs no <windows.h> (as rdplib.h spells its locks).
struct CRITICAL_SECTION { int dummy[6]; };
extern "C" CRITICAL_SECTION g_CXMLSOMAllocLock;   // 0x00809d08

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

#pragma optimize("t", on)

#include "CXMLSOMNode.h"
void __cdecl CXMLSOMNode::operator delete(void* objectPtr)   // 0x00591c40
{
    int zero;
    if (g_0x0080a0ec != 0) {
        EnterCriticalSection(&g_CXMLSOMAllocLock);   // 0x00809d08
        int* volatile vp = (int*)&g_CXMLSOMAllocLockDepth;   // 0x00809d20
        INTERLOCKED_INCREMENT(vp, zero);
    }
    *(void**)objectPtr = g_0x00809d24;
    g_0x00809d24 = objectPtr;
    if (g_0x0080a0ec != 0) {
        int* volatile vp = (int*)&g_CXMLSOMAllocLockDepth;   // 0x00809d20
        INTERLOCKED_DECREMENT(vp, zero);
        LeaveCriticalSection(&g_CXMLSOMAllocLock);   // 0x00809d08
    }
}
