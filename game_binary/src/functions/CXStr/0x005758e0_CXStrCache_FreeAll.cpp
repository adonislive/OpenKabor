extern int g_CXStrCache[]; // 0x0062a950; best guess: Defaultis32 (a table, was spelled as its first int -- X3)
extern char g_0x00809c74; // best guess: null_00h_00809c74
extern int g_0x0080a0ec; // best guess: EQReferenceCounter

// 0x005758e0 CXStrCache_FreeAll: under the CXStr lock, frees the nodes of each list in the string cache table g_CXStrCache 0x0062a950.
// Source shape: the walk keeps an int* and a char* to the same table, as the original keeps two registers.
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

void CXStrCache_FreeAll()  // 0x005758e0
{
    CXStrLock lock(&g_CXStrCriticalSection);   // 0x00809c58
    if (g_CXStrCache[0] > 0) {   // 0x0062a950
        int* p_inner = g_CXStrCache;   // 0x0062a950
        char* p_outer = (char*)g_CXStrCache;   // 0x0062a950
        int next_count;
        do {
            void* currentNode = (void*)p_inner[1];
            while (currentNode != 0) {
                p_inner[1] = *(int*)((char*)currentNode + 0x14);
                ::operator delete(currentNode);  // 0x005c63b3
                currentNode = (void*)p_inner[1];
            }
            next_count = *(int*)(p_outer + 8);
            p_outer += 8;
            p_inner = (int*)p_outer;
        } while (next_count > 0);
    }
}
