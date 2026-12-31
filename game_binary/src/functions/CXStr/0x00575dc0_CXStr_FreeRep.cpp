extern char g_0x00809c74; // best guess: null_00h_00809c74
extern int g_0x0080a0ec; // best guess: EQReferenceCounter
// 0x00575dc0 CXStr::FreeRep (Mac / PPC / MMOBUGS FreeRep(CStrRep*)). It takes int: as FreeRep(int*), with CXStr.h's inline destructor
// passing (int*)rep, CTrackingWnd::CTrackingWnd 0x00437f45 compiles to 0x352 bytes, not 0x350, and CDisplay::MovePlayer 0x00504765 to 0xD87,
// not 0xD7F; neither calls FreeRep itself (single-file compiles).
#include "Interlocked.h"

typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

extern "C" CRITICAL_SECTION g_CXStrCriticalSection;   // 0x00809c58

#pragma optimize("t", on)
#pragma optimize("y", off)

struct CXStrLock {
    CRITICAL_SECTION* cs;
    CXStrLock(CRITICAL_SECTION* p) : cs(p) {
        if (g_0x00809c74 && g_0x0080a0ec) {
            EnterCriticalSection(cs);
            int* volatile vp = (int*)((char*)cs + 0x18);
            int zero;
            INTERLOCKED_INCREMENT(vp, zero);
        }
    }
    ~CXStrLock() {
        if (g_0x00809c74) {
            CRITICAL_SECTION* c = cs;   // (placement): cs read once, between the two tests, as the binary's out-of-line copy 0x005759c0
            if (g_0x0080a0ec) {
                int* volatile vp = (int*)((char*)c + 0x18);   // the counter after the CRITICAL_SECTION (0x00809c58 + 0x18 = 0x00809c70), from the member as 0x005759c0
                int zero;
                INTERLOCKED_DECREMENT(vp, zero);
                LeaveCriticalSection(c);
            }
        }
    }
};

#include "CXStr.h"


void CXStr::FreeRep(int r) {   // 0x00575dc0
    CXStrLock lock(&g_CXStrCriticalSection);   // 0x00809c58
    FreeRepNoLock((int*)r);
}

#pragma optimize("", on)
