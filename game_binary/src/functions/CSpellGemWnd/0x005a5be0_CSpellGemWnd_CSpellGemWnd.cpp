// COMPILE_FLAGS: /O2
// 0x005a5be0 CSpellGemWnd::CSpellGemWnd (Mac, MMOBUGS; our earlier name: CGaugeWnd::CGaugeWnd): the base, the three textures,
// the icon offsets and the tint (SetSpellGemTint 0x005a5fa0), then Init 0x005a5d50


#include "CXStr.h"

#include "CXWnd.h"   // the real base (CXWnd(CXWnd*, unsigned int, CXRect) 0x00570e20, CXRect.h): the local stand-ins had a 1-slot vtable, so CSpellGemWnd's vtable emitted here held only the deleting dtor

#include "CSpellGemWnd.h"


// 0x005a5be0
#pragma optimize("t", on)
// Link-steering item, NOT recovered source: an unreferenced ctor overload before the real ctor, so VC6
// emits the vtable and ??_G / ??_E right after it, ahead of the real ctor, as eqgame has them; /OPT:REF drops it.
CSpellGemWnd::CSpellGemWnd(int) : CXWnd(0, 0, CXRect()) {}

CSpellGemWnd::CSpellGemWnd(CXWnd* parentWnd, unsigned int windowId, CXRect rect, CTextureAnimation* background, CTextureAnimation* holder, CTextureAnimation* highlight, int iconOffsetX, int iconOffsetY, unsigned long tint)   // 0x005a5be0
    : CXWnd(parentWnd, windowId, rect), GemTemplate()   // 0x00570e20
{
    GemTemplate.Background = background;
    GemTemplate.Holder = holder;
    GemTemplate.Highlight = highlight;
    spellIconOffsetX = iconOffsetX;
    spellIconOffsetY = iconOffsetY;
    SetSpellGemTint(tint);   // 0x005a5fa0
    spellicon = -1;
    Init();   // 0x005a5d50
}
#pragma optimize("", on)
