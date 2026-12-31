#include "EQ_PC.h"
#include <string.h>  // strcpy (the real C runtime header)
extern char strings_Bmaster1Bmp[]; // bmaster1 (.data string, no const -- DC); 0x00600f9c
// 0x0046b573 EQ_Main4_EQ_Main4
// EQ_Overlay-derived ctor: SEH prolog + base ctor + 2x SetRect (cached EDI import)
// + strcpy + CharInfo class->icon goto-cascade + old-UI load + registerOverlay


extern "C" unsigned char g_0x008092d8;     // is_new_ui


typedef long LONG;
struct RECT_g { LONG left, top, right, bottom; };
extern "C" __declspec(dllimport) int __stdcall SetRect(RECT_g*, int, int, int, int);

#include "EQ_Main4.h"
#include "EQMisc.h"   // g_bNewUI

// 0x0046b573 EQ_Main4_EQ_Main4
EQ_Main4::EQ_Main4()
{
    // Parent ctor implicit
    Active = 0;
    Buttons = 0;
    NeedsFullRedraw = 0;
    // (the compiler's vptr store, ??_7EQ_Main4 0x005e7908; was the raw number *(int*)((char*)this + 0) = 0x5e7908 here)

    SetRect((RECT_g*)DestRect, 0, 0, 0x1e0, 0xfa);
    SetRect((RECT_g*)SourceRect, 0, 0, 0x1e0, 0xfa);

    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70

    EQ_PC* ci = g_pCharInfo;
    char cls;
    if (ci != 0 && (cls = ci->Class) != CLASS_WARRIOR && cls != CLASS_BARD) {
        if (cls == CLASS_ENCHANTER || cls == CLASS_NECROMANCER || cls == CLASS_SHADOWKNIGHT || cls == CLASS_PALADIN) { strcpy(BitmapFile, "charicon2.bmp"); goto done; }  // 0x005c63c0; 0x00600f5c
        if (cls == CLASS_DRUID || cls == CLASS_CLERIC) { strcpy(BitmapFile, "charicon3.bmp"); goto done; }  // 0x005c63c0; 0x00600f6c
        if (cls == CLASS_MAGICIAN || cls == CLASS_RANGER || cls == CLASS_WIZARD) { strcpy(BitmapFile, "charicon4.bmp"); goto done; }  // 0x005c63c0; 0x00600f7c
        if (cls == CLASS_MONK || cls == CLASS_ROGUE || cls == CLASS_SHAMAN) { strcpy(BitmapFile, "charicon5.bmp"); goto done; }  // 0x005c63c0; 0x00600f8c
        if (cls == CLASS_BEASTLORD) { strcpy(BitmapFile, strings_Bmaster1Bmp); goto done; }  // 0x005c63c0; 0x00600f9c
    }
    strcpy(BitmapFile, "charicon1.bmp");  // 0x005c63c0; 0x00600f4c
done:

    if (g_bNewUI == 0) {
        LoadOverlayIfUsingOldUI(0, 0); // 0x0046be33
    }

    IgnoreBounds = 0;
    DefineImages();   // 0x0046b6ac
}
