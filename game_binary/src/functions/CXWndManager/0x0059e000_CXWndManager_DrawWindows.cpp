#include "CTextureFont.h"
// 0x0059e000 CXWndManager::DrawWindows (Mac, MMOBUGS EQClasses.h:5092 int DrawWindows() const, eqgame.h:262 0x59E000): draws every visible
// top-level window (DoAllDrawing 0x00573fb0), then the tooltip of the window under the mouse: the close, minimize or restore box's text,
// or the window's own once the mouse has rested 500 ms
#include "Interlocked.h"

#include "CXWndManager.h"
#include "CXStr.h"



void __cdecl TRACE_MESSAGE(const char*, ...);            // 0x005a8e00; TRACE_MESSAGE
extern "C" CXStr GetCloseWindowTooltipText();                       // 0x004375d6; GetCloseWindowTooltipText
extern "C" CXStr GetMinimizeWindowTooltipText();                       // 0x004375fe; GetMinimizeWindowTooltipText
extern "C" CXStr GetRestoreWindowTooltipText();                       // 0x00437626; GetRestoreWindowTooltipText
#include "CXSize.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);  // 0x005e3118 GetTickCount


#pragma optimize("t", on)

int CXWndManager::DrawWindows() const   // 0x0059e000
{
    if (DrawWindowsEnabled != 0) {
        int count = Windows.count;
        for (int i = 0; i < count; i++) {
            if (Windows[i]->IsVisible != 0) {
                if (Windows[i]->ParentWnd == 0) {
                    int r = Windows[i]->DoAllDrawing(); // 0x00573fb0
                    if (r < 0) {
                        TRACE_MESSAGE("DoAllDrawing() failed\n");   // 0x005a8e00; 0x0062b4cc
                        return r;
                    }
                }
            }
        }
    } else {
        if (Unknown02C != 0)
            Unknown02C->Draw();   // slot 3
    }

    int hitType;
    CXWnd* pWnd = FindWnd(AbsMouse, &hitType);   // 0x005a0530
    if (pWnd == 0)
        return 0;

    bool isType2 = false;
    if (hitType == 2) {
        isType2 = true;
        if (pWnd->WindowStyleFlags & 0x2000)
            goto do_tooltip;
    }
    if ((unsigned long)(GetTickCount() - (unsigned long)LastMouseMoveTime) <= 0x1f4) // 0x005e3118
        return 0;

do_tooltip:;
    CXStr tooltipText;
    switch (hitType) {
        case 5:
            tooltipText = GetCloseWindowTooltipText();   // 0x004375d6; CXStr::operator=(const CXStr&) 0x00576140
            break;
        case 3:
            if (pWnd->IsMinimized != 0)
                tooltipText = GetRestoreWindowTooltipText();   // 0x00437626; CXStr::operator=(const CXStr&) 0x00576140
            else
                tooltipText = GetMinimizeWindowTooltipText();   // 0x004375fe; CXStr::operator=(const CXStr&) 0x00576140
            break;
        case 2:
            tooltipText = pWnd->GetTooltip();   // slot 50   // CXStr::operator=(const CXStr&) 0x00576140
            break;
        default:
            goto done;
    }

    if (tooltipText.rep != 0 && *(int*)(tooltipText.rep + 8) != 0) {
        if (isType2 || SystemFont == 0) {
            pWnd->DrawTooltip(pWnd);   // slot 9
        } else {
            int w = SystemFont->GetTextExtent(tooltipText) + 4;   // 0x005a48b0
            int h = SystemFont->GetHeight() + 2;
            CXRect rect = CXWnd::GetTooltipRect(CXSize(w, h));   // 0x005746f0
            CXWnd::DrawColoredRect(rect, 0xc8000080, rect); // 0x00574380
            SystemFont->DrawWrappedText(tooltipText, rect, rect, -1, 0x31, 0);   // 0x005a4a30
        }
    }

done:
    return 0;
}
