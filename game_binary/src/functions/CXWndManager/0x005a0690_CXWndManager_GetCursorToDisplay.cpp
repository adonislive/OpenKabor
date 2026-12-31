// 0x005a0690 CXWndManager::GetCursorToDisplay (Mac, MMOBUGS EQClasses.h:5080 const CTextureAnimation* GetCursorToDisplay() const): in the
// normal modes the active window's cursor, else the hovered window's (their GetCursorToDisplay, CXWnd's 0x00573e80); the drag cursor for a
// move, or for a drag once the mouse leaves its start; a resize mode's resize cursor; else the default cursor
#include "CXWndManager.h"

extern "C" CTextureAnimation g_CursorDrag;  // 0x00809f20; the drag cursor (Mac's CXWndManager::sm_curDrag)
extern "C" CTextureAnimation g_CursorResizeNS;  // 0x00809e30; the north-south resize cursor (Mac's CXWndManager::sm_curResizeNS)
extern "C" CTextureAnimation g_CursorResizeEW;  // 0x00809ed0; the east-west resize cursor (Mac's CXWndManager::sm_curResizeEW)
extern "C" CTextureAnimation g_CursorResizeNESW;  // 0x00809e80; the north-east / south-west resize cursor (Mac's CXWndManager::sm_curResizeNESW)
extern "C" CTextureAnimation g_CursorResizeNWSE;  // 0x00809de0; the north-west / south-east resize cursor (Mac's CXWndManager::sm_curResizeNWSE)
extern "C" CTextureAnimation g_DefaultCursor;  // 0x00809f70; the default cursor (Mac's CXWndManager::sm_curDefault)

#pragma optimize("gt", on)
const CTextureAnimation* CXWndManager::GetCursorToDisplay() const {   // 0x005a0690
    int istate = CursorMode;
    if (istate == 0 || istate == 0x14) {
        int msgType = 0x1d;
        CXWnd* foundWnd = FindWnd(AbsMouse, &msgType);   // 0x005a0530
        CXWnd* aWnd = ActiveWnd;
        if (aWnd)
            return aWnd->GetCursorToDisplay();   // slot 12 (CXWnd's 0x00573e80)
        if (foundWnd)
            return foundWnd->GetCursorToDisplay();   // slot 12 (CXWnd's 0x00573e80)
    }
    istate = CursorMode;
    if (istate == 0x16) {
        // left on purpose: the four reads keep their casts so all four loads come before the first compare; plain reads
        // (AbsMouse.x != DragStartX || AbsMouse.y != DragStartY, or the four locals without the casts) load y only after x compares (measured)
        int mouseX = *(volatile int*)&AbsMouse.x;
        int px = *(volatile int*)&DragStartX;
        int mouseY = *(volatile int*)&AbsMouse.y;
        int py = *(volatile int*)&DragStartY;
        if (mouseX != px || mouseY != py)
            return &g_CursorDrag;   // 0x00809f20
        return &g_DefaultCursor;   // 0x00809f70
    }
    if (istate == 1)
        return &g_CursorDrag;   // 0x00809f20
    switch (istate) {
        case 3: case 5: return &g_CursorResizeNS;   // 0x00809e30
        case 2: case 4: return &g_CursorResizeEW;   // 0x00809ed0
        case 7: case 8: return &g_CursorResizeNESW;   // 0x00809e80
        case 6: case 9: return &g_CursorResizeNWSE;   // 0x00809de0
    }
    return &g_DefaultCursor;   // 0x00809f70
}
#pragma optimize("", on)
