struct SpellParticleRecord;   // EQ_Spell.h
extern SpellParticleRecord* g_0x006ec6dc;   // 0x006ec6dc the spell particle table (SpellsNew.eff, loaded by 0x004d77a6)
// ===== REFERENCE IMAGE OVERRIDE =====
// This function was verified byte-exact against
//   
//   md5 407c65c30fa4e1791d8fbebb8422d5f3
// NOT against TAKPv22\eqgame.exe. Every byte was compared and
// nothing was masked; 17 byte(s) in this range are post-link hand
// edits in v22 and are not compiler output:
//   0x00559c87  v22=e9  reference=55
//   0x00559c88  v22=4c  reference=8b
//   0x00559c89  v22=87  reference=ec
//   0x00559c8a  v22=08  reference=81
//   0x00559c8b  v22=00  reference=ec
//   0x00559c8c  v22=90  reference=88
//   0x00559c8d  v22=90  reference=00
//   0x00559c8e  v22=90  reference=00
//   0x00559c8f  v22=90  reference=00
//   0x00559c90  v22=90  reference=53
//   0x00559c91  v22=90  reference=e8
//   0x00559c92  v22=90  reference=91
//   0x00559c93  v22=90  reference=ff
//   0x00559c94  v22=90  reference=ff
//   0x00559c95  v22=90  reference=ff
//   0x00559c96  v22=90  reference=33
//   0x00559c97  v22=90  reference=db
// Evidence: 
// Table: tools/ref_image.py (audit: py -3 tools/ref_image.py)
// ====================================
// 0x00559c87 WinMain

#include <string.h>  // strcpy, strlen, memset, _stricmp (the real C runtime header)
#include <time.h>  // time (the real C runtime header)
#include <stdlib.h>  // abs, free, exit (the real C runtime header)
#include "EQMisc.h"   // g_i64CPUTicksPerMillisecond
extern "C" unsigned char g_0x008092d8[];   // the container of g_bNewUI .. g_bOleInitFailed (EQMisc.h)
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
extern "C" void init_advapi32_dll();                // 0x00559c27; init_advapi32_dll -- void __cdecl, no args
extern "C" char g_0x0080640c;                  // typed global
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, int, const char*); // 0x005e3218 GetPrivateProfileStringA
int __cdecl Init_EQGfx_Dx8(char* dllName);   // definer's C++ declaration; 0x0054999c
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(int, const char*, const char*, int); // 0x005e3284 MessageBoxA
extern "C" __declspec(noreturn) void exit(int);  // 0x005c8e8b; exit (noreturn)
__int64 GetCpuTicks2();             // 0x00559bf4
extern "C" __int64 g_0x008092c8;               // 64-bit tick global (absolute addressing)
#include "EQGfx_Dx8.h"   // GetCpuSpeed2, GetCpuSpeed3
extern "C" char g_0x007f6f78[];   // 0x007f6f78, its own symbol
extern "C" char g_0x00807824[];   // 0x00807824, its own symbol
extern "C" char g_0x008078a4[];   // 0x008078a4, its own symbol
extern "C" char g_0x00807a24[];   // 0x00807a24, its own symbol
extern "C" char g_0x00807aa4[];   // 0x00807aa4, its own symbol
extern "C" char g_0x008092cc[];   // 0x008092cc, its own symbol
extern char g_0x008079ac;   // 0x008079ac (the block; uses below at offsets into it)
extern int g_0x00807dd8;   // 0x00807dd8
extern int g_0x00807dcc;   // 0x00807dcc
extern int g_0x007f95bc;   // 0x007f95bc
extern int g_0x0063beb8;   // 0x0063beb8
extern char g_0x00807e08;   // 0x00807e08
extern "C" int g_0x00807e04;   // 0x00807e04
extern "C" int g_0x00807820;   // 0x00807820
extern "C" int g_0x00798528;   // 0x00798528
extern "C" char strings_StartingEverQuest[];   // 0x00626298
extern "C" char string_SETD[];   // 0x0062627c
extern "C" char g_0x008079a4[];   // 0x008079a4
extern "C" char g_0x007984a4[];   // 0x007984a4
extern "C" char g_0x007983a4[];   // 0x007983a4
extern "C" char g_0x00798324[];   // 0x00798324
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4
int PreInitEverQuest(char* commandLine, struct HINSTANCE__* hInstance);   // definer's C++ declaration; 0x00559113
extern "C" __declspec(dllimport) int __stdcall CoInitialize(void*); // 0x005e341c CoInitialize
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
void __cdecl EmptyFunction(void);   // definer's C++ declaration; 0x0043777e
int ExecuteFrontend();                 // 0x00558fb7
int ExecuteEverQuest(struct HINSTANCE__* hInstance, struct HINSTANCE__*, char*, int);   // definer's C++ declaration; 0x00559f7a
extern "C" int MaximizeOrRestoreWindow(int);              // 0x0055ae2e; SendMessageA wrapper -- ONE arg (add esp,0x14 = 4+1)
extern "C" __declspec(dllimport) int __stdcall CoUninitialize();    // 0x005e3418 CoUninitialize
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(int); // 0x005e3280 DestroyWindow
int __cdecl Init_EQGfx_Dx8_freememory();   // definer's C++ declaration; 0x0054be1e
extern "C" __declspec(dllimport) int __stdcall ExitProcess(int); // 0x005e30fc ExitProcess
extern char g_0x00807414; // typed global

// 0x00559c87 -- the program entry WinMain: the C runtime's WinMainCRTStartup calls it as _WinMain@16 (C linkage)
extern "C" int __stdcall WinMain(int hInstance, int hPrevInstance, int lpCmdLine, int nShowCmd)
{
    char buf[0x80];           // [ebp-0x88]

    init_advapi32_dll();   // 0x00559c27

    int counter = 0;          // [ebp-4]
    g_0x00807dd8 = time(0);  // 0x005c664d; 0x00807dd8
    g_0x00807414 = 0;
    g_0x0080640c = 0;
    GetPrivateProfileStringA(g_0x005fb6b4, strings_StartingEverQuest + 148, "*NULL*", // 0x005e3218; 0x005fb6b4; 0x005fbec0; 0x0062632c
                 buf, 0x80, ".\\eqclient.ini");   // 0x005fb6d8

    if (buf[0] == '*' && buf[5] == '*') {
        strcpy(buf, strings_StartingEverQuest + 132);  // 0x005c63c0; 0x0062631c
    }

    if (Init_EQGfx_Dx8(buf) == -1) {   // 0x0054999c
        fdebug(strings_StartingEverQuest + 80);   // 0x00564b10; 0x006262e8
        MessageBoxA(0, strings_StartingEverQuest + 36, strings_StartingEverQuest + 72, 0); // 0x005e3284; 0x006262bc; 0x006262e0
        exit(-0x2a);  // 0x005c8e8b
    }

    *(int*)&g_0x008092c8 = 0;   // 0x008092c8
    *(int*)g_0x008092cc = 0;   // 0x008092cc
    g_0x008092c8 = GetCpuTicks2();   // 0x00559bf4

    int t1 = GetCpuSpeed3();   // 0x007f97e8
    int t2 = GetCpuSpeed2();   // 0x007f97e4
    if (abs(t2 - t1) < t1 / 0x32) {  // 0x005c7180
        g_i64CPUTicksPerMillisecond = t2;       // spilled to [ebp-8] across the sub, reloaded here
    } else {
        g_i64CPUTicksPerMillisecond =t1;        // cdq + store eax/edx
        fdebug(strings_StartingEverQuest + 24, abs(t2 - t1));  // 0x00564b10; 0x005c7180; 0x006262b0
        if (t1 == 0)
            goto tickMerge;   // the taken edge is the fall-through
    }
tickMerge:
    fdebug(strings_StartingEverQuest);   // 0x00564b10; 0x00626298
    memset(&g_EverQuestinfo, 0, sizeof(_EverQuestinfo));  // 0x005c6810; the whole object, 0x5EAC0 bytes
    PreInitEverQuest((char*)(lpCmdLine), (struct HINSTANCE__*)hInstance);   // 0x00559113

    if (CoInitialize(0) < 0) { // 0x005e341c
        EQTRACE("OLE initialization failed.\n");   // 0x00402314; 0x00624ff4
        fdebug("OLE initialization failed.\n");   // 0x00564b10; 0x00624ff4
        g_bOleInitFailed = 1;   // was *(char*)0x008092db
    }

    int gfxResult = 1;
    while (gfxResult != 0) {
        EmptyFunction();   // 0x0043777e
        gfxResult = ExecuteFrontend();   // 0x00558fb7
        EmptyFunction();   // 0x0043777e
        if (gfxResult == -1 || (counter > 0 && gfxResult == 0))
            goto cleanup;

        g_0x00807e08 = (char)gfxResult;   // 0x00807e08
        if (gfxResult != 0) {
            strcpy(g_0x00798324, (const char*)g_0x00807824);  // 0x005c63c0; 0x00798324; 0x00807824
            strcpy(g_0x007983a4, (const char*)g_0x008078a4);  // 0x005c63c0; 0x007983a4; 0x008078a4
            strcpy(g_ServerHost, g_0x008079a4);  // 0x005c63c0; 0x00798424; 0x008079a4
            strcpy(g_0x007984a4, (const char*)g_0x00807a24);  // 0x005c63c0; 0x007984a4; 0x00807a24
            if (strlen(g_0x007984a4) < 0x19)  // 0x005c69d0; 0x007984a4
                *(char*)g_0x007984a4 = 0;   // 0x007984a4
            g_0x0063beb8 = *(int*)g_0x00807aa4;   // 0x0063beb8; 0x00807aa4
            if (_stricmp(g_0x00798324, "login") == 0)  // 0x005ca3d0; 0x00798324; 0x00626290
                *(char*)g_0x00798324 = 0;   // 0x00798324
            if (_stricmp(g_0x007983a4, "password") == 0)  // 0x005ca3d0; 0x007983a4; 0x00626284
                *(char*)g_0x007983a4 = 0;   // 0x007983a4
            if (strlen(g_0x00798324) > 0 && strlen(g_0x007983a4) > 0)  // 0x005c69d0; 0x00798324; 0x007983a4
                g_0x00798528 = 1;   // 0x00798528
            *(int*)g_0x007f6f78 = g_0x00807dcc;   // 0x00807dcc; 0x007f6f78
        }

        g_0x00807820 = ExecuteEverQuest((struct HINSTANCE__*)hInstance, (struct HINSTANCE__*)hPrevInstance, (char*)lpCmdLine, nShowCmd);   // 0x00559f7a; 0x00807820
        MaximizeOrRestoreWindow(1);   // 0x0055ae2e
        if (g_0x007f95bc == 1)   // 0x007f95bc
            goto loopBreak;
        counter++;
    }
    goto cleanup;
loopBreak:
    fdebug(string_SETD);   // 0x00564b10; 0x0062627c

cleanup:
    if (g_0x006ec6dc != 0) {
        free(g_0x006ec6dc);  // 0x005c7bed
        g_0x006ec6dc = 0;
    }
    EmptyFunction();   // 0x0043777e
    CoUninitialize(); // 0x005e3418
    DestroyWindow(g_0x00807e04); // 0x005e3280; 0x00807e04
    Init_EQGfx_Dx8_freememory();   // 0x0054be1e
    ExitProcess(0); // 0x005e30fc
    return 1;
}
