#include "EQPlayer.h"
#include "EQ_PC.h"
#include <sys/types.h>  // for <sys/stat.h>
#include <sys/stat.h>  // _stat (the real C runtime header)
#include <stdlib.h>  // exit (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fread (the real C runtime header)
#include <string.h>  // strcmp (the real C runtime header)
#include <time.h>  // time (the real C runtime header)
#include "EQWorldData.h"
// 0x005589d1 MainThread
// CreateThread 0x005e30f8's lpStartAddress (__stdcall), with a __try / __except
typedef unsigned long DWORD;

struct tagMSG {
    void* hwnd;
    unsigned int message;
    unsigned int wParam;
    long lParam;
    DWORD time;
    long pt_x;
    long pt_y;
};

struct MEMORYSTATUS {
    DWORD dwLength;
    DWORD dwMemoryLoad;
    DWORD dwTotalPhys;
    DWORD dwAvailPhys;
    DWORD dwTotalPageFile;
    DWORD dwAvailPageFile;
    DWORD dwTotalVirtual;
    DWORD dwAvailVirtual;
};

struct LocalInfo {       // SYSTEM_INFO (36B): +0x14 nProcessors, +0x18 processorType
    int f00, f04, f08, f0c, f10, f14, f18, f1c;
};

struct FileInfo {        // filled by g_0x005c99a7; size at +0x14; 44 bytes (-0xcc..-0xa0)
    int f00, f04, f08, f0c, f10, size, f18, f1c, f20, f24, f28;
};

// All 4 handler buffers as ONE struct -> contiguous frame layout in field order.
// Field order info,zoneName,ms,li -> info@-0xcc, zoneName@-0xa0, ms@-0x80, li@-0x60.
struct HandlerBufs {
    FileInfo info;
    char zoneName[0x20];
    MEMORYSTATUS ms;
    LocalInfo li;
};

struct ExceptionRecord_co {
    unsigned int ExceptionCode;
    unsigned int ExceptionFlags;
    void* prev;
    void* ExceptionAddress;
    unsigned int NumberParameters;
    unsigned int ExceptionInformation[15];
};
struct ExceptionPointers_co {
    ExceptionRecord_co* ExceptionRecord;
    void* ContextRecord;
};

extern "C" void* _exception_info(void);

// --- direct callees (relative call) ---
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" int  __cdecl logCrashInfo(ExceptionPointers_co*, int); // 0x0055895b; crash info logger
void __cdecl KillMouse(void);                   // 0x0055b79a
extern "C" __declspec(noreturn) void __cdecl exit(int);  // 0x005c8e8b; exit (noreturn)

// --- indirect callees (call dword ptr [addr]) as fn-pointer globals ---
extern "C" __declspec(dllimport) int   __stdcall PeekMessageA(tagMSG*, void*, unsigned int, unsigned int, unsigned int); // 0x005e326c PeekMessageA
extern "C" __declspec(dllimport) int   __stdcall PostMessageA(void*, unsigned int, unsigned int, long);                  // 0x005e3274 PostMessageA
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);  // 0x5e3104
extern "C" __declspec(dllimport) void  __stdcall GetSystemInfo(void*);            // 0x005e3108 GetSystemInfo
extern "C" __declspec(dllimport) void  __stdcall GlobalMemoryStatus(MEMORYSTATUS*);    // 0x005e3160 GlobalMemoryStatus
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int, unsigned int);  // 0x005e3150 GlobalAlloc
extern "C" __declspec(dllimport) int   __stdcall DestroyWindow(void*);            // 0x005e3280 DestroyWindow
extern "C" __declspec(dllimport) int   __stdcall MessageBoxA(void*, const char*, const char*, unsigned int); // 0x005e3284 MessageBoxA
extern "C" __declspec(dllimport) void  __stdcall GlobalFree(void*);            // 0x005e3158 GlobalFree
extern "C" int g_0x00807dd4;  // g_hInstance (EQMisc.h:648)
extern "C" int g_0x00807e6c;  // hWnd
extern int g_0x0080947c; // MainThreadDone

// --- data globals ---
extern "C" int  g_0x00807e04;
extern "C" int g_0x00799770;  // languageId
#include "EQ_Main.h"
#include "CDisplay.h"   // g_pDisplay
#include "EQ_Main3.h"   // g_pMain3
extern "C" char g_0x007f95d0;   // version buffer

// string literals

// critical sections
extern "C" char g_0x007914b8;
extern "C" char g_0x0078bd00;
extern "C" char g_0x00795400;

#include "CEverQuest.h"
#include "EQMisc.h"   // g_LocaleIndex
#include "EQGfx_Dx8.h"   // t3dGetCPUName, t3dGetCPUSpeed, t3dReleaseDevice


#pragma optimize("s", on)
int __stdcall MainThread(void* lpParameter)   // 0x005589d1
{
    tagMSG msg;
    int startTime;
    unsigned int elapsed;

    __try {
        g_0x0080947c = 0;
        if (g_pEverQuest != 0 && g_pEverQuest->AbortRequested == 0) {
            g_pEverQuest->ProcessGameLoop(g_0x00807e6c, g_hInstance); // 0x00807dd4; 0x00543cb9
        }
        g_0x0080947c = 1;
        if (g_LocaleIndex != 0) {
            startTime = time(0);  // 0x005c664d
            do {
                if (PeekMessageA(&msg, 0, 0, 0, 1) == 0) break; // 0x005e326c
                elapsed = (unsigned int)time(0);  // 0x005c664d
                elapsed -= (unsigned int)startTime;
            } while (elapsed <= 5);
            fdebug("MCP 1\n");   // 0x00564b10; 0x00625b3c
            if (g_pEverQuest != 0) {
                delete g_pEverQuest;
            }
            g_pEverQuest = 0;
            DeleteCriticalSection(&g_0x007914b8);
            DeleteCriticalSection(&g_0x0078bd00);
            DeleteCriticalSection(&g_0x00795400);
        }
        PostMessageA((void*)g_0x00807e6c, 0x12, 0, 0); // 0x005e3274
        return 0;
    } __except( logCrashInfo((ExceptionPointers_co*)_exception_info(), (int)"Fatal Error Occurred in mainthread"), 1 ) {   // 0x0055895b; 0x00625b18
        char* buf;
        HandlerBufs hb;
        fdebug("Fatal error occurred in mainthread! (#628)\n");   // 0x00564b10; 0x00625aec
        if (strcmp(&g_0x007f95d0, "~*RPE") != 0) {  // 0x005c6940; 0x00613e8c
            fdebug("Graphics DLL Loaded: %s\n", &g_0x007f95d0);   // 0x00564b10; 0x00625ad0
        } else {
            fdebug("Graphics DLL NOT Loaded.\n");   // 0x00564b10; 0x00625ab4
        }
        if (g_pCharInfo != 0) {
            g_pEQWorldData->GetZoneNameFromIndex(g_pCharInfo->ZoneId, hb.zoneName);
            fdebug("Crash (char = %s, zone = %s)\n", g_pCharInfo->Name, hb.zoneName);   // 0x00564b10; 0x00625a94
        }
        if (g_pSelf != 0) {
            fdebug("Local Player's World location at time of crash: %f, %f, %f.\n",   // 0x00564b10; 0x00625a54
                (double)(g_pSelf)->Y,
                (double)(g_pSelf)->X,
                (double)(g_pSelf)->Z);
        }
        if (g_pEverQuest != 0) {
            if (g_pEQMain != 0) {
                if (g_pDisplay != 0) {   // 0x007f9510
                    fdebug("Gamestate at crash = %d, O_M3 = %08x, mode = %d, RC = %08x\n", g_pEverQuest->GameState, g_pMain3,   // 0x00564b10; 0x007f956c; 0x00625a18
                        (int)g_pEQMain->CurrentScreen, g_pDisplay->RenderContext);   // 0x007f9510
                } else {
                    fdebug("Gamestate at crash = %d, O_M3 = %08x, mode = %d\n",g_pEverQuest->GameState, g_pMain3,   // 0x00564b10; 0x007f956c; 0x006259e4
                        (int)g_pEQMain->CurrentScreen);
                }
            } else {
                fdebug("Gamestate at crash = %d\n",g_pEverQuest->GameState);   // 0x00564b10; 0x006259c8
            }
        }
        GetSystemInfo(&hb.li); // 0x005e3108
        hb.ms.dwLength = 0x20;
        GlobalMemoryStatus(&hb.ms); // 0x005e3160
        fdebug("%d processor(s) of type %d. Physical memory = %d Megs.\n",hb.li.f14, hb.li.f18, (hb.ms.dwTotalPhys + 0xfffff) >> 0x14);   // 0x00564b10; 0x00625990
        fdebug("%s %d\n",t3dGetCPUName(), t3dGetCPUSpeed());   // 0x00564b10; 0x007f99e4, 0x007f99e8; 0x00625988
        t3dReleaseDevice();   // 0x007f9aa4
        KillMouse();   // 0x0055b79a
        DestroyWindow((void*)g_0x00807e04); // 0x005e3280
        if (_stat("memory.txt", (struct _stat *)(&hb.info)) == 0) {  // 0x005c99a7; 0x0062597c
            buf = (char*)GlobalAlloc(0x40, hb.info.size); // 0x005e3150
            if (buf == 0) {
                MessageBoxA(0, "You are out of memory.  Free up a few hundred more megs of space on your hard drive and then try running EverQuest again.","EverQuest", 0x40000); // 0x005e3284; 0x00625900; 0x0060c7ac
            } else {
                void* fp = ((void*)fopen("memory.txt", "r"));  // 0x005c7486; 0x0062597c; 0x005fdec4
                if (fp != 0) {
                    ((int)fread(buf, (size_t)(hb.info.size), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                    MessageBoxA(0, buf, "EverQuest", 0x40000); // 0x005e3284; 0x0060c7ac
                    fclose((FILE *)(fp));  // 0x005c72c1
                } else {
                    MessageBoxA(0, "You are out of memory.  Free up a few hundred more megs of space on your hard drive and then try running EverQuest again.","EverQuest", 0x40000); // 0x005e3284; 0x00625900; 0x0060c7ac
                }
                GlobalFree(buf); // 0x005e3158
            }
        }
        exit(0);  // 0x005c8e8b
    }
}
#pragma optimize("", on)
