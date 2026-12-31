#include "CInvSlotWnd.h"
// 0x005a7790 CInvSlotWnd::Draw (Mac, MMOBUGS EQClasses.h:2498 int Draw() const): draws the background (the hover tint while the mouse is over it; a
// bank slot is enabled only while the bank window is up, IsBankWndActive 0x00435f0f), the item's texture at the item offsets, the
// quantity when above 0 (CXWnd::DrawColoredRect 0x00574380, CTextureFont::DrawWrappedText 0x005a4a30) and the selection lasso
// (CXWnd::DrawLasso 0x005741b0); -1 when a texture fails to draw (TRACE_MESSAGE 0x005a8e00), else 0. Zeal patches two of its calls
// (ui_skin.cpp:166-167)

#include "Interlocked.h"

#pragma optimize("t", on)

extern "C" char g_0x0062ffe0;

void __cdecl TRACE_MESSAGE(const char*, ...);   // 0x005a8e00

#include "CXWnd.h"
#include "CTextureAnimation.h"
struct CXPoint_d8d { int x, y; };

struct CXRect_d8d {
    int x1, y1, x2, y2;
    CXRect_d8d() {}
    CXRect_d8d(int a, int b, int c, int d) : x1(a), y2(d), y1(b), x2(c) {}
    CXPoint_d8d& tl() { return *(CXPoint_d8d*)&x1; }
    CXPoint_d8d& br() { return *(CXPoint_d8d*)&x2; }
    int getx2() { return x2; }
};

#include "CXStr.h"

#include "CXSize.h"

__inline int addcx_d8d(CXSize s, int d) { return s.cx + d; }




extern "C" char __cdecl IsBankWndActive();   // 0x00435f0f


#include "CTextureFont.h"
int CInvSlotWnd::Draw()   // 0x005a7790
{
    int errCode = -1;
    int b;
    CXRect_d8d destRect;
    CXRect_d8d r2;

    CXRect itemRect = GetClientRect();
    CXRect clipRect = GetClientClipRect();   // 0x00574c10

    int slot = EQType;
    if (slot >= 0x7d0 && slot < 0x9c4) {
        IsEnabled = (char)IsBankWndActive();   // 0x00435f0f
    }

    CTextureAnimation* baseTex = Background;
    if (baseTex) {
        int result;
        if (IsMouseOver) {
            result = baseTex->Draw(itemRect, *(CXRect*)&(*(CXRect_d8d*)&clipRect), HoverTint, 0xff000000u); // 0x00596140
        } else {
            result = baseTex->Draw(itemRect, *(CXRect*)&(*(CXRect_d8d*)&clipRect), Tint, 0xff000000u); // 0x00596140
        }
        if (result < 0) {
            TRACE_MESSAGE("%s at: %s, %d\n", &g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\InvSlotWnd.cpp", 0x73);   // 0x005a8e00; 0x0062a790; 0x0062b5ac
            goto done;
        }
    }

    {
    CTextureAnimation* subTex = SubTexture;
    if (subTex) {
        r2 = *(CXRect_d8d*)&itemRect;
        r2.y1 += ItemOffsetY;
        int dstTop = r2.y1;
        r2.x1 += ItemOffsetX;
        int dstLeft = r2.x1;
        CXSize sz1 = subTex->Size;
        int wBottom = sz1.cy + dstTop;
        CXSize sz2 = subTex->Size;
        int wRight = sz2.cx + dstLeft;
        if (r2.y2 >= wBottom) r2.y2 = wBottom;
        b = r2.y2;
        if (r2.x2 >= wRight) r2.x2 = wRight;

        int res_d8d = subTex->Draw(*(CXRect*)&(CXRect_d8d(dstLeft, dstTop, r2.x2, b)), *(CXRect*)&(// 0x00596140
                                 *(CXRect_d8d*)&clipRect), -1, 0xff000000u);
        if (dstLeft != dstTop) { if (dstLeft != 0) { if (res_d8d < 0) { TRACE_MESSAGE("%s at: %s, %d\n", &g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\InvSlotWnd.cpp", 0x84); goto done; } } else { if (res_d8d < 0) { TRACE_MESSAGE("%s at: %s, %d\n", &g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\InvSlotWnd.cpp", 0x84); goto done; } } } else { if (dstLeft != 0) { if (res_d8d < 0) { TRACE_MESSAGE("%s at: %s, %d\n", &g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\InvSlotWnd.cpp", 0x84); goto done; } } else { if (res_d8d < 0) { TRACE_MESSAGE("%s at: %s, %d\n", &g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\InvSlotWnd.cpp", 0x84); goto done; } } }   // 0x005a8e00; 0x0062a790; 0x0062b5ac

        if (Quantity > 0) {
            destRect = CXRect_d8d(dstLeft, dstTop, r2.x2, b);
            b -= 1;
            destRect.y2 = b;
            destRect.x2 -= 1;
            destRect.y1 = destRect.y2 - 10;
            destRect.x1 = destRect.x2 - 12;
            CXWnd::DrawColoredRect(*(CXRect*)&destRect, 0xff404040u, clipRect); // 0x00574380
            ((CTextureFont*)Font)->DrawWrappedText(CXStr(Quantity, 2, (unsigned char)0x20),   // 0x005a4a30
                                      *(CXRect*)&destRect, clipRect, -1, 0, 0);
        }

        if (Selected) {
            CXWnd::DrawLasso(itemRect, 0xffffff00u, clipRect);   // 0x005741b0
        }
    }
    }

    errCode = 0;
done:
    return errCode;
}
#pragma optimize("", on)
