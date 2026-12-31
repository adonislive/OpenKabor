// 0x0059e320 CXWndManager::DrawCursor (Mac, MMOBUGS EQClasses.h:5091 int DrawCursor() const, eqgame.h:263 0x59E320): in click-stick mode
// 0x17 lets the source window draw the cursor; otherwise draws GetCursorToDisplay 0x005a0690's animation at the mouse, less its hotspot
#include "CXWndManager.h"
#pragma optimize("gty", on)
#include "CTextureAnimation.h"
int CXWndManager::DrawCursor() const {   // 0x0059e320
    CXRect clip(0, 0, ScreenWidth, ScreenHeight);
    CXWndManager* mgr = g_pCXWndManager;   // 0x00809db4
    CXPoint pos = mgr->AbsMouse;
    bool handled = false;

    if (mgr->CursorMode == 0x17 && mgr->ClickStickInfo.StickData && ClickStickInfo.SourceWnd) {
        if (ClickStickInfo.SourceWnd->DrawCursor(pos, clip, handled) < 0)   // slot 5
            goto fail;
        if (handled)
            goto ok;
    }

    {
        const CTextureAnimation* cursor = GetCursorToDisplay();   // 0x005a0690
        if (!cursor)
            goto ok;
        CXPoint hotspot = cursor->GetHotspot();   // 0x005963d0
        pos.x -= hotspot.x;
        pos.y -= hotspot.y;
        if (cursor->Draw(pos, clip, -1, 0xff000000) >= 0)   // 0x00596270
            goto ok;
    }
fail:
    return -1;
ok:
    return 0;
}
#pragma optimize("", on)
