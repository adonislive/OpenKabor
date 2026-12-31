// COMPILE_FLAGS: /O2
#define LINK_STEERING_CInvSlotWnd   // link-steering item, NOT recovered source: see CInvSlotWnd.h and the steering ctor below
// Source shape: the pad below is compiled before the constructor. As the file's first function, the constructor's two exits would
// each get a copy of its 21-byte SEH epilogue; after another function they jump to one, as eqgame's do.
class CInvSlotWnd;
void CreateEQInvSlot(CInvSlotWnd* arg);   // CreateEQInvSlot -- the definer's C++ declaration (was extern "C" void* __cdecl (void*), in the block above) // 0x00437471

extern "C" void g_ctx_pad_CInvSlotWnd_CInvSlotWnd(void) { }   // 0x005a75e0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#include "CInvSlotWnd.h"   // the real class and its base (the constructor's unwind calls ~CXWnd 0x005711e0)

// Left on purpose (measured): the window's font is built on this local copy of CTextureFont (FontId, then the
// vtable 0x005e4c40). With the real `new CTextureFont(1)` this object also emits CTextureFont's vtable and ??_G (their producer
// is CDisplay::InitNewUI 0x004a5866, compiler_generated.txt) and the ctor's code changes.
struct CInvSlotInner_isw {
    void* vtbl;     // +0x00 CTextureFont's vtable
    int   FontId;   // +0x04 CTextureFont::FontId
    CInvSlotInner_isw() { FontId = 1; vtbl = (void*)0x005e4c40; }   // ??_7CTextureFont@@6B@, a vtable address left as a number on purpose: C++ has no name for a vtable
};


// Link-steering item, NOT recovered source: an unreferenced ctor overload before the real function, so VC6
// emits the vtable and ??_G / ??_E right after it, ahead of the real function, as eqgame has them; /OPT:REF drops it.
CInvSlotWnd::CInvSlotWnd(int) : CXWnd(0, 0, CXRect()) {}

// 0x005a75e0 CInvSlotWnd::CInvSlotWnd (Mac, MMOBUGS EQClasses.h:2494 CInvSlotWnd(CXWnd*, unsigned int, CXRect, CTextureAnimation*, int, int, int)):
// takes the background, the EQ type and the item offsets, sets the tints (hover -1, normal 0xFFC0C0C0) and a font (font 1), and creates
// its CInvSlot (CreateEQInvSlot 0x00437471) unless the type is -1
CInvSlotWnd::CInvSlotWnd(CXWnd* parent, unsigned int id, CXRect rect,
                                  CTextureAnimation* unk7, int slotId, int unk9, int unk10)
    : CXWnd(parent, id, rect)   // 0x00570e20
{
    Background  = unk7;
    EQType = slotId;
    ItemOffsetX = unk9;
    ItemOffsetY = unk10;
    SubTexture = 0;
    Quantity = 0;
    Selected = 0;
    Active = 0;
    HotButtonSlot = 0;
    HoverTint = -1;
    Tint = (int)0xFFC0C0C0;
    Font = new CInvSlotInner_isw();
    if (EQType == -1)
        InvSlot = 0;
    else
        InvSlot = (CInvSlot*)((void* (__cdecl*)(void*))CreateEQInvSlot)(this);   // 0x00437471 (called in this file's own void* (void*) form)
}
