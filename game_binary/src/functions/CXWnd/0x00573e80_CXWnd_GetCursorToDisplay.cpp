// COMPILE_FLAGS: /O2
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
#include "CXWnd.h"
#include "CXPoint.h"
// Left on purpose (measured): 8 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
class CTextureAnimation;
extern "C" CTextureAnimation g_CursorResizeNS;   // 0x00809e30; the six cursor animations (CTextureAnimation, as CDisplay::InitNewUI 0x004a5866 fills them);
extern "C" CTextureAnimation g_CursorResizeEW;   // 0x00809ed0; the cursor handle returned is the object's address, as in CXWndManager::GetCursorToDisplay 0x005a0690
extern "C" CTextureAnimation g_CursorResizeNESW;   // 0x00809e80
extern "C" CTextureAnimation g_CursorResizeNWSE;   // 0x00809de0
extern "C" CTextureAnimation g_CursorDrag;   // 0x00809f20
extern "C" CTextureAnimation g_DefaultCursor;   // 0x00809f70
// Left on purpose (measured, check 16): the eight returns written as the literal (CTextureAnimation*)0x00809f20 (g_CursorDrag's address); through &g_CursorDrag the object changes (one raw-data line shorter), with the literal it is identical.
// 0x00573e80 CXWnd::GetCursorToDisplay (Zeal's vtable slot 12, MMOBUGS, Mac GetCursorToDisplay() const): the cursor for the hit-test zone under the mouse. Was the stand-in CXWnd_hskp::g_0x00573e80 returning void*.
CTextureAnimation* CXWnd::GetCursorToDisplay() const   // 0x00573e80
{
    if (IsLocked == 0) {
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        CXPoint pt = mgr->AbsMouse;
        int keyCode = 2;
        HitTest(pt, &keyCode);
        if ((WindowStyleFlags & 0x200) != 0) {
            switch (keyCode) {
                case 0x12: return ((ResizeEdgeFlags & 0x01) ? &g_CursorResizeNS : (CTextureAnimation*)0x00809f20);  // 0x00809e30; literal address, as the note above says
                case 0x14: return ((ResizeEdgeFlags & 0x10) ? &g_CursorResizeNS : (CTextureAnimation*)0x00809f20);  // 0x00809e30; literal address, as the note above says
                case 0x11: return ((ResizeEdgeFlags & 0x40) ? &g_CursorResizeEW : (CTextureAnimation*)0x00809f20);  // 0x00809ed0; literal address, as the note above says
                case 0x13: return ((ResizeEdgeFlags & 0x04) ? &g_CursorResizeEW : (CTextureAnimation*)0x00809f20);  // 0x00809ed0; literal address, as the note above says
                case 0x15: return ((ResizeEdgeFlags & 0x80) ? &g_CursorResizeNWSE : &g_CursorDrag);   // 0x00809de0; 0x00809f20
                case 0x16: return ((ResizeEdgeFlags & 0x02) ? &g_CursorResizeNESW : (CTextureAnimation*)0x00809f20);  // 0x00809e80; literal address, as the note above says
                case 0x17: return ((ResizeEdgeFlags & 0x20) ? &g_CursorResizeNESW : (CTextureAnimation*)0x00809f20);  // 0x00809e80; literal address, as the note above says
                case 0x19: return ((ResizeEdgeFlags & 0x80) ? &g_CursorResizeNWSE : (CTextureAnimation*)0x00809f20);  // 0x00809de0; literal address, as the note above says
                case 0x1a: return ((ResizeEdgeFlags & 0x20) ? &g_CursorResizeNESW : &g_CursorDrag);   // 0x00809e80; 0x00809f20
                case 0x1b: return ((ResizeEdgeFlags & 0x02) ? &g_CursorResizeNESW : &g_CursorDrag);   // 0x00809e80; 0x00809f20
                case 0x18:
                case 0x1c: return ((ResizeEdgeFlags & 0x08) ? &g_CursorResizeNWSE : (CTextureAnimation*)0x00809f20);  // 0x00809de0; literal address, as the note above says
                default: return (&g_DefaultCursor);   // 0x00809f70
            }
        } else {
            if (ParentWnd != 0) return (&g_DefaultCursor);   // 0x00809f70
            if (keyCode < 0x11) return (&g_DefaultCursor);   // 0x00809f70
            return ((keyCode <= 0x1c) ? &g_CursorDrag : &g_DefaultCursor);   // 0x00809f20; 0x00809f70
        }
    }
    return (&g_DefaultCursor);   // 0x00809f70
}
