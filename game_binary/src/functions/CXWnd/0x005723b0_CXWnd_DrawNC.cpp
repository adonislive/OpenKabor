#include "CUITextureInfo.h"
#include "CXWndManager.h"
#include "CXWnd.h"
#include "CXWndDrawTemplate.h"
// 0x005723b0 CXWnd::DrawNC (Mac DrawNC() const): the parts outside the client area -- the scrollbars, the square where they
// meet, the border frame and the title bar; -1 at the first that fails, 0 otherwise

extern "C" char g_0x0062ffe0[];
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

void __cdecl TRACE_MESSAGE(const char*, ...);  // 0x005a8e00; TRACE_MESSAGE

#pragma optimize("t", on)


#include "CTAFrameDraw.h"

// 0x005723b0
int CXWnd::DrawNC() const   // CXWnd vtable 0x005eaa94 slot 2
{
    int result = -1;
    const CTAFrameDraw* frame = GetBorderFrame(); // 0x00575020

    if (WindowStyleFlags & 1) {
        int piece = 0;
        if ((*g_ppCXWndManager)->IsWindowPieceDown((CXWnd*)(this), 7)) piece = 7; // 0x00809c34; 0x0059fb10
        if ((*g_ppCXWndManager)->IsWindowPieceDown((CXWnd*)(this), 8)) piece = 8; // 0x00809c34; 0x0059fb10
        if (DrawVScrollbar(VScrollMax, VScrollPos, piece) < 0) {   // 0x00572c30
            TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x2e7);   // 0x005a8e00; 0x0062a790; 0x0062a868
            goto done;
        }
    }

    if (WindowStyleFlags & 2) {
        int piece = 0;
        if ((*g_ppCXWndManager)->IsWindowPieceDown((CXWnd*)(this), 0xc)) piece = 0xc; // 0x00809c34; 0x0059fb10
        if ((*g_ppCXWndManager)->IsWindowPieceDown((CXWnd*)(this), 0xd)) piece = 0xd; // 0x00809c34; 0x0059fb10
        if (DrawHScrollbar(HScrollMax, HScrollPos, piece) < 0) {   // 0x00573060
            TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x2f5);   // 0x005a8e00; 0x0062a790; 0x0062a868
            goto done;
        }
    }

    {
        int f = WindowStyleFlags;
        if ((f & 2) && (f & 1)) {
            CXRect rA = GetHitTestRect(8);   // slot 52
            { CXRect t; rA.top = GetHitTestRect(0xd).top; }
            { CXRect t; rA.bottom = GetHitTestRect(0xd).bottom; }
            if (DrawTemplate != 0) {
                if (DrawTemplate->Background.Tile(rA, -1, 0xff000000) < 0) { // 0x005a9170
                    TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x301);   // 0x005a8e00; 0x0062a790; 0x0062a868
                    goto done;
                }
            }
        }
    }

    if (frame != 0) {
        if (frame->Draw(GetScreenRect(), GetScreenClipRect()) < 0) { // 0x005751c0; 0x005a4ec0; 0x00574d30
            TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x307);   // 0x005a8e00; 0x0062a790; 0x0062a868
            goto done;
        }
    }

    if (WindowStyleFlags & 4) {
        CXRect r5 = GetHitTestRect(6);   // slot 52
        if (DrawTitleBar(r5) < 0) {   // slot 11
            TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x30d);   // 0x005a8e00; 0x0062a790; 0x0062a868
            goto done;
        }
    }

    result = 0;
done:
    return result;
}
