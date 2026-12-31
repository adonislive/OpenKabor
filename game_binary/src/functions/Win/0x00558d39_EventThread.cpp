// 0x00558d39 EventThread
// The form: (1) the goto arm carries `time(0)` (time 0x005c664d) and the loop's first message call, then jumps into the loop body;
// the copy is straight-line (call + test + branch), so tail-merge can fold it. (2) `g = 0` is written inline in
// both delete arms.
#include <time.h>  // time (the real C runtime header)
#include <stdlib.h>  // exit (the real C runtime header)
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

extern "C" int g_0x00807e04;


extern "C" char g_0x007914b8;
extern "C" char g_0x0078bd00;
extern "C" char g_0x00795400;

#include "CEverQuest.h"
class CEverQuest;

extern "C" __declspec(dllimport) int __stdcall PeekMessageA(tagMSG*, void*, unsigned int, unsigned int, unsigned int); // 0x005e326c PeekMessageA
extern "C" __declspec(dllimport) int __stdcall GetMessageA(tagMSG*, void*, unsigned int, unsigned int); // 0x005e32bc GetMessageA
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(tagMSG*); // 0x005e3264 TranslateMessage
extern "C" __declspec(dllimport) int __stdcall DispatchMessageA(tagMSG*); // 0x005e3268 DispatchMessageA
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(void*); // 0x005e3280 DestroyWindow
extern "C" int g_0x00799770;  // g_LocaleIndex (EQMisc.h:374)
extern int g_0x0080947c; // MainThreadDone (Mac's data symbol _MainThreadDone, by use): MainThread 0x005589d1 sets it to 1 when it ends; this loop runs until then

#include "EQMisc.h"
#include "EQGfx_Dx8.h"   // t3dReleaseDevice
int __cdecl ChatPrintf(const char* fmt, ...);   // definer's C++ declaration; 0x0052440d
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" __declspec(noreturn) void __cdecl exit(int);  // 0x005c8e8b

struct Locals {
    int startTime;
    unsigned int elapsed;
    tagMSG mainMsg;
    int mainCounter;
    tagMSG langMsg;
};

void __cdecl EventThread(void*)   // 0x00558d39
   // 1 unused trailing parameter(s): every caller passes 1 (cdecl, caller cleans up) -
{
    Locals L;
    int langCounter;

    if (g_LocaleIndex != 0) {
        langCounter = 0;
        __try {
            while (1) {
                if (PeekMessageA(&L.langMsg, 0, 0, 0, 0) == 0) break; // 0x005e326c
                GetMessageA(&L.langMsg, 0, 0, 0); // 0x005e32bc
                TranslateMessage(&L.langMsg); // 0x005e3264
                DispatchMessageA(&L.langMsg); // 0x005e3268
                if (g_0x0080947c == 0) {
                    if (langCounter > 10) { langCounter = 0; RandNbr(); }
                    else langCounter++;
                }
            }
        } __except( (ChatPrintf("Fatal Error Occurred in winMain/Eventthread"), 1) ) {   // 0x0052440d; 0x00625b44
            t3dReleaseDevice();   // 0x007f9aa4
            DestroyWindow((void*)g_0x00807e04); // 0x005e3280
            exit(0);  // 0x005c8e8b
        }
    } else {
        L.mainCounter = 0;
        __try {
            while (g_pEverQuest == 0) Sleep(0x20);
            while (g_pEverQuest->GameState == 6) Sleep(0x20);
            do {
                while (1) {
                    if (GetMessageA(&L.mainMsg, 0, 0, 0) == 0) break; // 0x005e32bc
                    TranslateMessage(&L.mainMsg); // 0x005e3264
                    DispatchMessageA(&L.mainMsg); // 0x005e3268
                    if (g_0x0080947c != 0) {
                        L.startTime = time(0);  // 0x005c664d
                        if (PeekMessageA(&L.mainMsg, 0, 0, 0, 1) == 0) goto LAB_after; // 0x005e326c
                        goto LAB_body;
                    }
                    if (L.mainCounter > 10) { L.mainCounter = 0; RandNbr(); }
                    else L.mainCounter++;
                }
            } while (g_0x0080947c == 0);
            L.startTime = time(0);  // 0x005c664d
            do {
                if (PeekMessageA(&L.mainMsg, 0, 0, 0, 1) == 0) break; // 0x005e326c
LAB_body:
                L.elapsed = (unsigned int)time(0);  // 0x005c664d
                L.elapsed -= (unsigned int)L.startTime;
            } while (L.elapsed <= 5);
LAB_after:
            fdebug("MCP 1\n");   // 0x00564b10; 0x00625b3c
            if (g_pEverQuest != 0) {
                delete g_pEverQuest;
                g_pEverQuest = 0;
            } else {
                g_pEverQuest = 0;
            }
            DeleteCriticalSection(&g_0x007914b8);
            DeleteCriticalSection(&g_0x0078bd00);
            DeleteCriticalSection(&g_0x00795400);
        } __except( (ChatPrintf("Fatal Error Occurred in winMain/Eventthread"), 1) ) {   // 0x0052440d; 0x00625b44
            t3dReleaseDevice();   // 0x007f9aa4
            DestroyWindow((void*)g_0x00807e04); // 0x005e3280
            exit(0);  // 0x005c8e8b
        }
    }
}
