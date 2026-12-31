#include "CDisplay.h"
extern "C" __declspec(dllimport) int __stdcall LocalFree(int); // 0x005e3164 LocalFree
// 0x0049f1e6 CDisplay::~CDisplay
#include "CEverQuest.h"
#include "EQGfx_Dx8.h"   // t3dFreeReferenceList, t3dCleanUpLibrary
typedef void (__cdecl *ReleaseResFn)(ReferenceList*);
typedef int (__stdcall *LocalFreeFn2)(void*);
// 0x0049f1e6
CDisplay::~CDisplay() {
    g_pEverQuest->ChatServerDisconnect(); // 0x00524e0e
    if (DirectDrawInitialized) {
        g_pDisplay->CleanUpDDraw();
    }
    ReleaseResFn releaseFn = t3dFreeReferenceList;   // 0x007f99ac
    releaseFn(&NearbyActors);
    releaseFn(&VisibleReferenceList);
    ReferenceList* resPtr = ZoneList;
    ReferenceList** p = &ZoneList;
    if (resPtr) {
        releaseFn(resPtr);
        ((LocalFreeFn2)(int)LocalFree)(*p); // 0x005e3164; cast kept on purpose (measured): without it the expression is not a function (C2064)
        *p = 0;
    }
    t3dCleanUpLibrary();   // 0x007f98a4
}
