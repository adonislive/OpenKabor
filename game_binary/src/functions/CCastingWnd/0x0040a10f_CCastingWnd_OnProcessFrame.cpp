#include "EQPlayer.h"

// 0x0040a10f CCastingWnd_OnProcessFrame_body (77 bytes)
// thiscall, this=ESI, no SEH, no float
// Pattern: g_0x007f94cc != 0 -> GetSpellCastingTime() result branches on field_134

#include "CXWnd.h"

unsigned int __cdecl GetSpellCastingTime();   // GetSpellCastingTime -- the definer's C++ declaration; 0x00435f28

// vbase with 35 virtuals so Deactivate is at vtable offset 0x88 (entry 34)


#include "CVideoModesWnd.h"
#include "CCastingWnd.h"
// 0x0040a10f (the real virtual, so the vtable slot reaches it)
int CCastingWnd::OnProcessFrame()   // 0x0040a10f
{
    if (g_pSelf) {
        if (((int (__cdecl*)())GetSpellCastingTime)() < 0) {   // 0x00435f28 (called in this file's own int form: the signed test stays)
            if (Activated) {
                Deactivate();
            }
        } else if (!Activated) {
            ((CVideoModesWnd*)(CXWnd*)this)->Activate(); // 0x0043b943 -- left on purpose: eqgame's CCastingWnd::Activate is this same code (Show, Activated = 1), folded; a CCastingWnd twin with a fold row made the build's image 0x20 short
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CCastingWnd_pf::g_0x00573490())
}
