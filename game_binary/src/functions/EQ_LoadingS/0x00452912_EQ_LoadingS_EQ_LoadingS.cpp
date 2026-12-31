#include "CDisplay.h"
#include <string.h>  // strcpy (the real C runtime header)
extern char strings_EqploadBmp[]; // "eqpload_bmp" (.data string, no const -- DC); 0x005ffee4
// 0x00452912 EQ_LoadingS_EQ_LoadingS
// __thiscall, this=ESI, callee-saved EBX/ESI/EDI/EBP
// SEH __EH_prolog frame, EBX zero cache (18 uses), EDI=SetRect cache, EBP=0x280 cache
// Twin: EQ_Guide_EQ_Guide (0x0044d630) same class, same dllimport SetRect pattern


typedef long LONG;
struct RECT_g { LONG left, top, right, bottom; };
extern "C" __declspec(dllimport) int __stdcall SetRect(RECT_g*, int, int, int, int);

#include "EQ_Overlay.h"

#include "EQ_LoadingS.h"

// 0x00452912 EQ_LoadingS_EQ_LoadingS
EQ_LoadingS::EQ_LoadingS()
{
    // Parent ctor implicit (calls EQ_Overlay::EQ_Overlay())

    // (the compiler's vptr store, ??_7EQ_LoadingS 0x005e77c0)
    Active = 0;
    ProgressText[0] = 0;
    Progress = 0;
    Buttons = 0;
    NeedsFullRedraw = 0;

    SetRect((RECT_g*)DestRect, 0, 0, 0x280, 0x1e0);
    SetRect((RECT_g*)SourceRect, 0, 0, 0x280, 0x1e0);

    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70

    // 4-way nested if for bmp selection -- separate strcpy per branch so compiler tail-merges call
    CDisplay* p = g_pDisplay;
    if (p->BmpWad[7] != 0)      strcpy(BitmapFile, strings_EqploadBmp);  // 0x005c63c0; 0x005ffee4
    else if (p->BmpWad[6] != 0) strcpy(BitmapFile, "eqlload.bmp");  // 0x005c63c0; 0x005ffed8
    else if (p->BmpWad[4] != 0) strcpy(BitmapFile, "eqvload.bmp");  // 0x005c63c0; 0x005ffecc
    else if (p->BmpWad[3] != 0) strcpy(BitmapFile, "eqkload.bmp");  // 0x005c63c0; 0x005ffec0
    else                              strcpy(BitmapFile, "logo03.bmp");  // 0x005c63c0; 0x005ffeb4

    load(0, 0);

    SetRect((RECT_g*)Unknown0A8, 0x19, 0x125, 0x259, 0x15d);

    IgnoreBounds = 0;
    Unknown084 = 0;
}
