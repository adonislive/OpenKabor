// 0x00594930 CButtonWnd::CButtonWnd (Mac, MMOBUGS CButtonWnd(CXWnd*, unsigned int, CXRect, CXPoint, CXSize, CTextureAnimation* x10)):
// the CXWnd base (0x00570e20), DecalOffset = pt, DecalSize = sz, the ten button textures, MouseButtonState / RadioGroup / Checked 0,
// DrawTextures 1, FontPointer the window manager's system font, Highlighted 0, DecalTint -1
// Source shape: DecalOffset and ButtonTemplate are zeroed by their own constructors before the vtable store, as eqgame orders them

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer



#include "CButtonWnd.h"

#pragma optimize("t", on)
// Link-steering item, NOT recovered source: an unreferenced ctor overload defined BEFORE the
// real ctor, so VC6 emits the vtable and ??_G right after it (ahead of the real ctor); /OPT:REF drops this function itself.
// Inside the "t" region: the deferred functions take the optimize state of the point where they are emitted.
CButtonWnd::CButtonWnd(int) : CXWnd(0, 0, CXRect()), DecalOffset(0, 0), ButtonTemplate(0) {}

// 0x00594930
CButtonWnd::CButtonWnd(CXWnd* parent, unsigned int id, CXRect rect, CXPoint pt, CXSize sz, CTextureAnimation* t1, CTextureAnimation* t2, CTextureAnimation* t3, CTextureAnimation* t4, CTextureAnimation* t5, CTextureAnimation* t6, CTextureAnimation* t7, CTextureAnimation* t8, CTextureAnimation* t9, CTextureAnimation* t10)   // was CBtnInit::CBtnInit(void*, unsigned, CfgInit, unsigned p1..p14) -- Mac's parameters
    : CXWnd(parent, id, rect), DecalOffset(0, 0), ButtonTemplate(0)   // 0x00570e20; the two zeroing member ctors
{
    // left on purpose: the ten stores go through one base pointer to DecalOffset, as eqgame's code does (named stores change the encoding)
    int* fv = (int*)&DecalOffset;
    fv[0] = pt.x;
    fv[1] = pt.y;
    fv[2] = sz.cx;
    fv[3] = sz.cy;
    fv[6] = (unsigned)t1;
    fv[8] = (unsigned)t3;
    fv[7] = (unsigned)t2;
    fv[10] = (unsigned)t5;
    fv[9] = (unsigned)t4;
    fv[11] = (unsigned)t6;
    fv[13] = (unsigned)t8;
    fv[12] = (unsigned)t7;
    fv[15] = (unsigned)t10;
    fv[14] = (unsigned)t9;

    MouseButtonState = 0;
    RadioGroup = 0;
    Checked = 0;
    DrawTextures = 1;

    FontPointer = (*g_ppCXWndManager)->SystemFont;   // 0x00809c34
    Highlighted = 0;
    DecalTint = -1;
}
#pragma optimize("", on)
