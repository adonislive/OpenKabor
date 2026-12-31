// 0x0056e810 CSidlScreenWnd_LoadSidlScreen
// CXStr by-value to FindScreenPieceTemplate, CXRect by-value to MoveAndInvalidate,
// virtual call [0xec] CXStr by-value, manager array lookup, virtual call [0xf8]
#include "Interlocked.h"

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#pragma optimize("t", on)

#include "CSidlScreenWnd.h"

#include "CControlTemplate.h"   // the screen template's fields (were the views PieceTemplate_ls / CXRect_ls)



#include "CSidlManager.h"
void CSidlScreenWnd::LoadSidlScreen()   // 0x0056e810
{
    SidlPiece = (CScreenPieceTemplate*)(g_pSidlManager->FindScreenPieceTemplate(SidlScreen)); // 0x00809dbc; 0x0059b410
    if (SidlPiece) {
        XMLIndex = ((CControlTemplate*)SidlPiece)->XMLIndex;
        DrawTemplate = ((CControlTemplate*)SidlPiece)->DrawTemplate;
        WindowStyleFlags = ((CControlTemplate*)SidlPiece)->Style;
        MoveAndInvalidate(((CControlTemplate*)SidlPiece)->Rect);   // 0x00573600
        SetWindowTextA(((CControlTemplate*)SidlPiece)->Text);

        int idx = ((CControlTemplate*)SidlPiece)->Font;
        CTextureFont* font = (*g_ppCXWndManager)->Fonts[idx];   // 0x00809c34; the manager's font idx (Fonts[idx], inlined: past the ends, the first)
        if (font != 0) {
            FontPointer = font;
        }
    }
    OnReloadSidl();
}
