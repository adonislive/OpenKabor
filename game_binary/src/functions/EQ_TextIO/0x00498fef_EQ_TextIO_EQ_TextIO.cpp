#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x00799734; // best guess: g_gameStateTimer
// 0x00498fef EQ_TextIO_EQ_TextIO
// __thiscall, this=ESI, RET 4, callee-saved EBX/ESI/EDI/EBP
// SEH __EH_prolog frame (base EQ_Overlay has dtor), EBX zero cache
// Twins: 0x0049bed6 (same-class small ctor, PASSED), 0x00452912 EQ_LoadingS (bigger shape, PASSED)


extern "C" unsigned char g_0x008092d8;          // is_new_ui

extern "C" int g_0x00809444;
extern "C" int g_0x00809448;
extern "C" int g_0x0080944c;
extern "C" int g_0x00809450;
extern "C" int g_0x00809454;
extern "C" int g_0x00809458;

int __cdecl MakeFont(long size, long weight, char* face);  // 0x0055ae55
int* __cdecl GetChrWidths(struct HDC__* hdc, struct HFONT__* hFont, int defaultPxs);   // GetChrWidths -- the definer's C++ declaration; 0x0055aed3
void __cdecl KillFont(struct HFONT__* fontHandle);   // KillFont -- the definer's C++ declaration; 0x0055aec1
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "EQ_TextIO.h"
typedef long LONG;
struct RECT_t { LONG left, top, right, bottom; };
extern "C" __declspec(dllimport) int __stdcall SetRect(RECT_t*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall CreateICA(const char*, const char*, const char*, const void*);
extern "C" __declspec(dllimport) int __stdcall DeleteDC(int);

#include "EQ_Overlay.h"
#include "EQMisc.h"   // g_bNewUI


// 0x00498fef EQ_TextIO_EQ_TextIO
EQ_TextIO::EQ_TextIO(int)   // 0x00498fef
{
    // Parent ctor implicit (EQ_Overlay::EQ_Overlay())

    Unknown1E8 = -1;
    PressedButton = -1;
    Active = 0;
    ThumbDragging = 0;
    Unknown204 = 0;
    Unknown1F0 = 1;
    Unknown1E6 = 0;
    InputActive = 0;
    ChatTextX = 0x9b;
    ChatTextY = 0x1ab;
    InputAltX = 0x9b;
    InputY = 0x1c2;
    ThumbRect = 0;
    CursorPos = 0;
    CursorMax = 0;
    Buttons = 0;
    MouseDown = 0;
    IgnoreBounds = 0;

    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70
    strcpy(BitmapFile, "main4.bmp");  // 0x005c63c0; 0x00602290

    SetRect((RECT_t*)DestRect, 0, 0, 0x400, 0x300);
    SetRect((RECT_t*)SourceRect, 0, 0, 0x280, 0x1e0);

    if (!g_bNewUI) {
        load(1, 0);
    }

    DefineImages(); // 0x00499341

    SetRect((RECT_t*)DestRect, 0x8c, 0x147, 0x208, 0x1dc);

    Unknown1E4 = -1;
    NeedsRedraw = 1;
    InputSlide = 0;

    SetRect((RECT_t*)Unknown08C, 0x1fd, 0x15e, 0x207, 0x1c5);
    SetRect((RECT_t*)InputSlideRect, 0x6f, 0x1b7, 0x1fb, 0x1df);

    int hdc = CreateICA("Display", 0, 0, 0);  // 0x005fd244
    if (!hdc) {
        fdebug("* * * ERROR: UNABLE TO GET DEVICE CONTEXT FOR FONT CREATION!!!!\n");   // 0x00564b10; 0x0060224c
    }

    int hf;
    hf = MakeFont(0xa, 100, "Arial");   // 0x0055ae55; 0x00602244
    g_0x00809444 = ((int (__cdecl*)(int, int, int))GetChrWidths)(hdc, hf, 0xa);   // 0x0055aed3 (called in this file's own int form)
    ((void (__cdecl*)(int))KillFont)(hf);   // 0x0055aec1 (called in this file's own int form)

    hf = MakeFont(0xc, 100, "Arial");   // 0x0055ae55; 0x00602244
    g_0x00809448 = ((int (__cdecl*)(int, int, int))GetChrWidths)(hdc, hf, 0xc);   // 0x0055aed3 (called in this file's own int form)
    ((void (__cdecl*)(int))KillFont)(hf);   // 0x0055aec1 (called in this file's own int form)

    hf = MakeFont(0xe, 100, "Arial");   // 0x0055ae55; 0x00602244
    g_0x0080944c = ((int (__cdecl*)(int, int, int))GetChrWidths)(hdc, hf, 0xe);   // 0x0055aed3 (called in this file's own int form)
    ((void (__cdecl*)(int))KillFont)(hf);   // 0x0055aec1 (called in this file's own int form)

    hf = MakeFont(0xf, 100, "Arial");   // 0x0055ae55; 0x00602244
    g_0x00809450 = ((int (__cdecl*)(int, int, int))GetChrWidths)(hdc, hf, 0xf);   // 0x0055aed3 (called in this file's own int form)
    ((void (__cdecl*)(int))KillFont)(hf);   // 0x0055aec1 (called in this file's own int form)

    hf = MakeFont(0x10, 100, "Arial");   // 0x0055ae55; 0x00602244
    g_0x00809454 = ((int (__cdecl*)(int, int, int))GetChrWidths)(hdc, hf, 0x10);   // 0x0055aed3 (called in this file's own int form)
    ((void (__cdecl*)(int))KillFont)(hf);   // 0x0055aec1 (called in this file's own int form)

    hf = MakeFont(0x14, 100, "Arial");   // 0x0055ae55; 0x00602244
    g_0x00809458 = ((int (__cdecl*)(int, int, int))GetChrWidths)(hdc, hf, 0x14);   // 0x0055aed3 (called in this file's own int form)
    ((void (__cdecl*)(int))KillFont)(hf);   // 0x0055aec1 (called in this file's own int form)

    DeleteDC(hdc);
    g_0x00799734 = 1;
}
