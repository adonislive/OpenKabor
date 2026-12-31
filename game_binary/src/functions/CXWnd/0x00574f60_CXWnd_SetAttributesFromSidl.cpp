// 0x00574f60 CXWnd::SetAttributesFromSidl -- virtual SetAttributesFromSidl(CParamScreenPiece*) (PPC / Mac):
// moves the window to the piece's position / size (relative to the parent's client rect if flagged) and takes its font.
// Was the stand-in stub_upwps::g_0x00574f60; local point / size / rect types renamed _sa (CXWnd.h brings CXRect).
#include "CXWnd.h"
#include "CParamScreenPiece.h"   // the parameter's class

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#pragma optimize("t", on)

struct CXPoint_sa { int x, y; CXPoint_sa(int a, int b) { x = a; y = b; } };
struct CXSize_sa  { int cx, cy; CXSize_sa() {} CXSize_sa(int a, int b) { cx = a; cy = b; } };

struct CXRect_sa {
    int left, top, right, bottom;
    CXRect_sa() {}
    CXRect_sa(CXPoint_sa tl, CXSize_sa s) {
        bottom = s.cy + tl.y;
        right = tl.x + s.cx;
        top = tl.y;
        left = tl.x;
    }
};

void CXWnd::SetAttributesFromSidl(CParamScreenPiece* screenPiece)   // 0x00574f60
{
    CParamScreenPiece* positionData = screenPiece;
    CXRect_sa rect = CXRect_sa(CXPoint_sa(positionData->Location.X, positionData->Location.Y),
                         CXSize_sa(positionData->Size.CX, positionData->Size.CY));
    CXWnd* parent = this->ParentWnd;

    if (parent != 0 && positionData->RelativePosition) {
        int* ptrResult = (int*)&parent->GetClientRect();
        rect.left += ptrResult[0];
        rect.right += ptrResult[0];
        rect.top += ptrResult[1];
        rect.bottom += ptrResult[1];
    }

    MoveAndInvalidate(*(CXRect*)&rect); // 0x00573600

    int fontIndex = positionData->Font;
    CTextureFont* font = (*g_ppCXWndManager)->Fonts[fontIndex];   // 0x00809c34; the manager's font fontIndex (Fonts[fontIndex], inlined: past the ends, the first)
    if (font != 0) {
        FontPointer = font;
    }
}
