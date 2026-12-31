// 0x00558fb7 ExecuteFrontend (Mac; our earlier name initializeEverQuestGraphics)
// The 5th / 6th const-0 argument nodes come free via a cross-jump whose merge point ALREADY
// has two predecessors in the original (+0x0044, target of the `eb 18` from the new-fn path
// and the fall-through from the old-fn path).

#include <stdlib.h>  // exit (the real C runtime header)



extern "C" __declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int); // 0x005e3284 MessageBoxA
extern "C" int (__cdecl *g_0x00807410)(int, int, int);   // new_dll_main
extern "C" int g_0x00807418;
extern "C" int (__cdecl *g_0x00807dfc)(int, int);   // dll_main
extern int g_0x00809480; // g_hEQMainDLL (EQMisc.h:688)
#include "EQGfx_Dx8.h"   // t3dReleaseDevice
#include "EQMisc.h"   // new_dll_main, g_hEQMainDLL, dll_main

extern "C" void LoadEQMainDLL(void);   // 0x00558f2c
void __cdecl UnloadEQMainDLL();   // definer's C++ declaration; 0x0055904f
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" __declspec(noreturn) void __cdecl exit(int);  // 0x005c8e8b

int __cdecl ExecuteFrontend(void)   // 0x00558fb7
{
    int returnStatus = 1;
    LoadEQMainDLL();   // 0x00558f2c

    if (new_dll_main != 0) {   // 0x00807410
        int initResult = new_dll_main(g_hEQMainDLL, (int)&g_0x00807418, 0x9b8);   // 0x00807410, 0x00809480
        if (initResult == -1) {
            returnStatus = -1;
        } else if (initResult == -2) {
            MessageBoxA(0, (int)"EverQuest was unable to initialize the file EQMAIN.DLL.  \n\nYou may wish to try rebooting, deleting EQMAIN.DLL and re-starting EverQuest.  \n\nIf this problem persists, please contact Technical Support at (858) 537-0898 or see the technical help forums at http://www.everquest.com", (int)"EverQuest Startup Error", 0); // 0x005e3284; 0x00625d68; 0x00625e80
        }
        UnloadEQMainDLL();   // 0x0055904f
        return returnStatus;
    } else if (dll_main != 0) {   // 0x00807dfc
        int initResult = dll_main(g_hEQMainDLL, (int)&g_0x00807418);   // 0x00807dfc, 0x00809480
        if (initResult == -1) {
            returnStatus = -1;
        } else if (initResult == -2) {
            MessageBoxA(0, (int)"EverQuest was unable to initialize the file EQMAIN.DLL.  \n\nYou may wish to try rebooting, deleting EQMAIN.DLL and re-starting EverQuest.  \n\nIf this problem persists, please contact Technical Support at (858) 537-0898 or see the technical help forums at http://www.everquest.com", (int)"EverQuest Startup Error", 0); // 0x005e3284; 0x00625d68; 0x00625e80
        }
        UnloadEQMainDLL();   // 0x0055904f
        return returnStatus;
    }

    fdebug((const char*)((int)"ERROR: Couldn't execute Frontend because dll_main is NULL\n"));   // 0x00564b10; 0x00625d2c
    t3dReleaseDevice();   // 0x007f9aa4
    MessageBoxA(0, (int)"EverQuest was unable to load the file EQMAIN.DLL.  \n\nYou may wish to try rebooting, deleting EQMAIN.DLL and re-starting EverQuest.  \n\nIf this problem persists, please contact Technical Support at (858) 537-0898 or see the technical help forums at http://www.everquest.com", (int)"EverQuest Startup Error", 0); // 0x005e3284; 0x00625c1c; 0x00625e80
    exit(-0x2d);  // 0x005c8e8b
    return returnStatus;
}
