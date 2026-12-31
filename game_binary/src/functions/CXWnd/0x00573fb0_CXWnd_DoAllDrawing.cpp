extern unsigned char g_0x0062a864; // 0x0062a864, the current drawing alpha: saved, scaled by this window's alpha, restored at the end
// Source shape: a goto, not a loop, and the empty pad function first in the file give the original's one shared tail
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x005e3118 GetTickCount
void __cdecl TRACE_MESSAGE(const char*, ...);   // 0x005a8e00
#include "CXWnd.h"
extern "C" char strings_DrawChildrenFailed[];   // 0x0062a8c4
#pragma optimize("t", on)
extern "C" void g_ctx_pad_CXWnd_DoAllDrawing(void) { }   // 0x00573fb0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)
// 0x00573fb0 CXWnd::DoAllDrawing -- PPC DoAllDrawing() const. Was the stand-in CXWnd_dad::g_0x00573fb0.
int CXWnd::DoAllDrawing() const   // 0x00573fb0
{
    int result;
    unsigned char saved_alpha;
    result = -1;
    if (IsVisible == 0) {
        return 0;
    }
    saved_alpha = g_0x0062a864;
    if (WindowStyleFlags & 0x800) {
        g_0x0062a864 = UnfadedAlpha;
    }
    if (Fades) {
        g_0x0062a864 = (unsigned char)(
            ((int)AlphaTransparency * (int)(*(unsigned int*)&g_0x0062a864 & 0xFF)) / 255);
    }
    switch (BGType) {
    case 1:
        if (((CXWnd*)this)->DrawBackground() < 0) { TRACE_MESSAGE(strings_DrawChildrenFailed + 64); goto done; }   // slot 8, 0x00574420; 0x005a8e00; 0x0062a904
        break;
    case 2:
        if ((WindowStyleFlags & 0x400) == 0) {
            CXRect r = GetClientClipRect(); // 0x00574c10
            unsigned int bg = (unsigned int)BGTint;
            int newalpha = ((int)(bg >> 24) * (int)(*(unsigned int*)&g_0x0062a864 & 0xFF)) / 255;
            int color = (int)((bg & 0xFFFFFFu) | ((unsigned int)(unsigned char)newalpha << 24));
            CXWnd::DrawColoredRect(*(CXRect*)&r, color, *(CXRect*)&r); // 0x00574380
        }
        break;
    }
    if (DrawNC() < 0) { TRACE_MESSAGE(strings_DrawChildrenFailed + 88); goto done; }   // slot 2, 0x005723b0; 0x005a8e00; 0x0062a91c
    if (((CXWnd*)this)->Draw() < 0) { TRACE_MESSAGE(strings_DrawChildrenFailed + 44); goto done; }   // slot 3, 0x00402314; 0x005a8e00; 0x0062a8f0
    {
        unsigned int tick = GetTickCount(); // 0x005e3118 (was (*(unsigned int (__stdcall**)())&g_0x005e3118)())
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->GetFocusWnd() == this && (tick & 0x200)) { // 0x005a07c0
            if (((CXWnd*)this)->DrawCaret() < 0) { TRACE_MESSAGE(strings_DrawChildrenFailed + 24); goto done; }   // slot 7, 0x00402314; 0x005a8e00; 0x0062a8dc
        }
    }
    if (DrawChildren() < 0) { TRACE_MESSAGE(strings_DrawChildrenFailed); goto done; } // 0x005a8e00; 0x00574330; 0x0062a8c4
    if (IsType(0xe)) { ((CXWnd*)this)->PostDraw(); } // 0x00571300
    result = 0;
done:
    g_0x0062a864 = saved_alpha;
    return result;
}
