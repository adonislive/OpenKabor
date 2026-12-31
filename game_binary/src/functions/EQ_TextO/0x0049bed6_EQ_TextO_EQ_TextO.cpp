#include <string.h>  // strcpy (the real C runtime header)
// 0x0049bed6 EQ_TextO_EQ_TextO
// The class's constructor (Mac __ZN8EQ_TextOC1Ev, PPC __ct__8EQ_TextOFv); the label had another class's name,
// EQ_TextIO_InitializeTextIOOverlay.
// __EH_prolog based constructor -- structurally identical to EQ_3DView_EQ_3DView

extern "C" unsigned char g_0x008092d8;

typedef long LONG;
struct RECT_ov { LONG left, top, right, bottom; };
extern "C" __declspec(dllimport) int __stdcall SetRect(RECT_ov*, int, int, int, int);

#include "EQ_TextO.h"
#include "EQMisc.h"   // g_bNewUI

EQ_TextO::EQ_TextO()   // 0x0049bed6
{
    Active = 0;
    Buttons = 0;
    SetRect((RECT_ov*)DestRect, 0, 0, 0x400, 0x1e);
    SetRect((RECT_ov*)SourceRect, 0, 0, 0x280, 0x1e);
    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70
    strcpy(BitmapFile, "TextO.bmp");  // 0x005c63c0; 0x00602304
    if (!g_bNewUI) {
        load(1, 0);
    }
}
