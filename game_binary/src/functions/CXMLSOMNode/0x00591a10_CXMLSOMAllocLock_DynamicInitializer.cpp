extern int g_CXMLSOMAllocLockDepth; // 0x00809d20; the lock's count (with g_CXMLSOMAllocLock, Mac / MMOBUGS's CXMLSOMNode::mutexAccess)
extern int g_0x0080a0ec; // raised by the lock's ctor, lowered by its dtor, tested by each lock (Mac / MMOBUGS's CMutexSync has one static int, isValid)
#include "Interlocked.h"

typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION*);

extern "C" CRITICAL_SECTION g_CXMLSOMAllocLock;   // 0x00809d08

#pragma optimize("t", on)
void __cdecl CXMLSOMAllocLock_DynamicInitializer()   // 0x00591a10
{
    InitializeCriticalSection(&g_CXMLSOMAllocLock);   // 0x00809d08
    int zero;
    INTERLOCKED_INCREMENT_DIRECT(g_0x0080a0ec, zero);
    g_CXMLSOMAllocLockDepth = 0;   // 0x00809d20
}
#pragma optimize("", on)
