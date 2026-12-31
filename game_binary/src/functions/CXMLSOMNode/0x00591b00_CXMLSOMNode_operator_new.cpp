extern int g_CXMLSOMAllocLockDepth; // 0x00809d20; the lock's count (with g_CXMLSOMAllocLock, Mac / MMOBUGS's CXMLSOMNode::mutexAccess)
extern int g_0x0080a0ec; // raised by the lock's ctor, lowered by its dtor, tested by each lock (Mac / MMOBUGS's CMutexSync has one static int, isValid)

// 0x00591b00 CXMLSOMNode::operator new (MMOBUGS operator new(unsigned int); Mac's (unsigned long) is its size_t, which VC6
// refuses: C2821, 'first formal parameter to operator new must be unsigned int', measured)
#include "Interlocked.h"

extern "C" int* g_0x00809d24;    // Mac / MMOBUGS's CXMLSOMNode::pFreeHead (the free slots)
extern "C" void* g_0x00809d28;   // Mac / MMOBUGS's CXMLSOMNode::pAllAlloc (the blocks)

typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" CRITICAL_SECTION g_CXMLSOMAllocLock;  // 0x00809d08; with g_CXMLSOMAllocLockDepth Mac / MMOBUGS's CXMLSOMNode::mutexAccess (a CMutexSync)

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);


#pragma optimize("t", on)

// Left on purpose: CMutexLock is MMOBUGS's name (EQClasses.h:2917-2921; its EQClasses.cpp:8182 lists ~CMutexLock between operator new
// 0x00591b00 and operator delete 0x00591c40, where 0x00591c00 is): the scope lock on g_CXMLSOMAllocLock (it enters the section in its
// ctor, the definer 0x00591c00's form in its dtor). No source header declares it; MMOBUGS gives only its dtor.
class CMutexLock {
public:
    CRITICAL_SECTION* cs;
    CMutexLock(CRITICAL_SECTION* p) : cs(p) {
        if (g_0x0080a0ec) {
            EnterCriticalSection(cs);
            int* volatile vp = (int*)&g_CXMLSOMAllocLockDepth;   // 0x00809d20
            int zero;
            INTERLOCKED_INCREMENT(vp, zero);
        }
    }
    ~CMutexLock() {   // the definer 0x00591c00's form (cs read first, its counter at +0x18 = g_CXMLSOMAllocLockDepth)
        CRITICAL_SECTION* c = cs;
        if (g_0x0080a0ec) {
            // Left on purpose (measured: as the absolute g_CXMLSOMAllocLockDepth the dtor is 51 bytes): the lock count is the word after the
            // CRITICAL_SECTION (0x18 bytes), g_CXMLSOMAllocLockDepth, read through the section's address as the definer 0x00591c00 does
            int* volatile vp = (int*)((char*)c + 0x18);
            int zero;
            INTERLOCKED_DECREMENT(vp, zero);
            LeaveCriticalSection(c);
        }
    }
};

#include "CXMLSOMNode.h"
// 0x00591b00 CXMLSOMNode::operator new (the node pool's allocator)
void* __cdecl CXMLSOMNode::operator new(unsigned int)   // 0x00591b00
   // 1 unused trailing parameter(s): every caller passes 1 (cdecl, caller cleans up) -
{
    CMutexLock lock(&g_CXMLSOMAllocLock);   // 0x00809d08
    if (g_0x00809d24 == 0) {
        // Left on purpose: the node pool's own block layout, not CXMLSOMNode fields: a block (0x5004 bytes) is a 4-byte link to the previously
        // allocated block (g_0x00809d28 heads that list), then 256 slots of 0x50 bytes (sizeof CXMLSOMNode); a free slot's first word links to the
        // next free slot (g_0x00809d24 heads that list). No node lives in a free slot, so these words have no CXMLSOMNode name.
        void* tempPtr = ::operator new(0x5004); // 0x005c675d
        *(void**)tempPtr = g_0x00809d28;
        g_0x00809d28 = tempPtr;
        int* allocatedObject = (int*)((char*)tempPtr + 4);
        g_0x00809d24 = allocatedObject;
        if (allocatedObject != allocatedObject + 0x13ec) {
            do {
                allocatedObject = (int*)((char*)(*(int**)allocatedObject = (int*)((char*)allocatedObject + 0x50)));
            } while (allocatedObject != g_0x00809d24 + 0x13ec);
        }
        *allocatedObject = 0;
    }
    int* result = g_0x00809d24;   // the first free slot (its first word links to the next; see the note above)
    if (g_0x00809d24) {
        g_0x00809d24 = (int*)*g_0x00809d24;   // Left on purpose: the free slot's first word, the next free slot (the pool's layout, see the note above)
    }
    return result;
}
