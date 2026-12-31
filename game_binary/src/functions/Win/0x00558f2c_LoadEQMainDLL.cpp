// 0x00558f2c LoadEQMainDLL
// __cdecl, ESI callee-saved (holds GetProcAddress IAT ptr across 2 calls)
// Twin: 0x00559c27 init_advapi32_dll -- IAT fn-ptr typedefs + cache GetProcAddress into local for CSE

#include "EQMisc.h"   // g_hEQMainDLL, new_dll_main, dll_main
typedef int          (__stdcall *PROC_t)();
typedef PROC_t       (__stdcall *PGETPROC)(void*, const char*);

extern "C" __declspec(dllimport) void*         __stdcall LoadLibraryA(const char*);   // 0x005e3120 LoadLibraryA
extern "C" __declspec(dllimport) PROC_t        __stdcall GetProcAddress(void*, const char*);   // 0x005e3124 GetProcAddress
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);   // 0x005e314c GetLastError
extern "C" __declspec(dllimport) int           __stdcall MessageBoxA(void*, const char*, const char*, unsigned int);   // 0x005e3284 MessageBoxA
extern "C" int g_0x00807410; // new_dll_main: this file stores GetProcAddress's result in it
extern "C" int g_0x00807dfc; // dll_main: as new_dll_main
extern int g_0x00809480; // hModule (EQMainDLLHandle)

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

extern "C" int g_0x00807e04;   // hWnd


extern "C" int __cdecl LoadEQMainDLL()   // 0x00558f2c
{
    g_hEQMainDLL = (int)LoadLibraryA("eqmain.dll"); // 0x00809480; 0x005e3120; 0x00625c10
    if (g_hEQMainDLL == 0) {   // 0x00809480
        fdebug("ERROR: Couldn't load eqmain.dll (error %d)\n", GetLastError()); // 0x00564b10; 0x005e314c; 0x00625be4
        MessageBoxA((void*)g_0x00807e04, "ERROR: Couldn't load eqmain.dll", "Fatal Error", 0); // 0x005e3284; 0x00625bb8; 0x00625bd8
        return 0;
    }

    PGETPROC pGP = GetProcAddress; // 0x005e3124
    new_dll_main = (int)pGP((void*)g_hEQMainDLL, "new_dll_main");   // 0x00807410, 0x00809480; 0x00625ba8
    if (new_dll_main == 0) {   // 0x00807410
        dll_main = (int)pGP((void*)g_hEQMainDLL, "dll_main");   // 0x00807dfc, 0x00809480; 0x00625b9c
        if (dll_main == 0) {   // 0x00807dfc
            fdebug("ERROR: Couldn't get dll_main (error %d)\n", GetLastError()); // 0x00564b10; 0x005e314c; 0x00625b70
            return 0;
        }
    }
    return 1;
}
