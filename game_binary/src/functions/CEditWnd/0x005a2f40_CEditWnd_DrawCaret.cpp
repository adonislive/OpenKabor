#include "CEditWnd.h"
// 0x005a2f40 CEditWnd::DrawCaret (Mac, MMOBUGS)
// while editable and focused (GetFocusWnd 0x005a07c0), draws a | at the caret (GetCaretPt, slot 65, 0x005a3c90), blinking on bit 0x200 of GetTickCount 0x005e3118
#include "Interlocked.h"

#include "CXWnd.h"

#include "CXPoint.h"

#include "CXStr.h"

#include "CXWndManager.h"

extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);     // 0x005e3118 blink-state fnptr

#pragma optimize("t", on)
#include "CTextureFont.h"
int CEditWnd::DrawCaret()   // 0x005a2f40
{
    if (Editable == 0) return 0;
    if (FontPointer == 0) return -1;

    CXRect clientRect = GetClientRect();   // slot 54
    CXRect clipRect = GetClientClipRect();   // 0x00574c10
    CXPoint caret = GetCaretPt();   // slot 65

    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    if ((void*)this != (void*)mgr->GetFocusWnd()) return 0;   // 0x005a07c0
    if ((GetTickCount() & 0x200) == 0) return 0; // 0x005e3118

    FontPointer->DrawWrappedText(CXStr("|"),   // 0x0062b57c
                       caret.x, caret.y, clientRect.Width(),   // 0x004187e6
                       clipRect, TextColor, 1, 0);
    return 0;
}
#pragma optimize("", on)
