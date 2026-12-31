// 0x0057cf50 CListWnd::DrawBackground (Mac, MMOBUGS DrawBackground() const; slot 8): CXWnd's background 0x00574420, then, with a
// header and a BackgroundTexture of some size, tiles the texture over the header rect (GetHeaderRect 0x0057cf00), clipped, in
// BackgroundTint (Tile 0x005a9170); 0
#include "CListWnd.h"
#pragma optimize("t", on)

struct CXRect_DLWB { int left, top, right, bottom; };
struct CXSize_DLWB { int cx, cy; };


// 0x0057cf50
int CListWnd::DrawBackground() const {
    CXRect_DLWB hr;

    CXRect clipRect = GetClientClipRect();
    CXRect clientRect = GetClientRect();
    CXWnd::DrawBackground();

    if (!((int)WindowStyleFlags & 0x200000)) return 0;
    {
        // Left on purpose (measured): dv reads BackgroundTexture's Width and Height a second time as a size
        // (CXSize_DLWB: cx, cy at Width's address), as eqgame does. Read by name, or through named references to Width and Height,
        // the compiler reuses the first reads and DrawBackground is 0x110 bytes, not 0x120; through a CUITextureInfo* to the whole
        // texture it is 0x120 bytes but reads at +8 / +0xC instead of +0 / +4, so its bytes differ.
        CXSize_DLWB* dv = (CXSize_DLWB*)&BackgroundTexture.Width;
        int n = BackgroundTexture.Width;
        hr.top = BackgroundTexture.Height;
        if (n <= 0) goto done;
        hr.left = dv->cx;
        if (dv->cy <= 0) goto done;
        {
            (this->*(CXRect* (CListWnd::*)(CXRect*, int) const)&CListWnd::GetHeaderRect)((CXRect*)&hr, -1);   // 0x0057cf00 by value, called in its out-pointer form on the size's rect
            CXRect_DLWB drawRect;
            drawRect.left = -1;
            drawRect.top = -1;
            drawRect.right = -1;
            drawRect.bottom = -1;
            if (hr.right >= clipRect.left && hr.left <= clipRect.right &&
                hr.top <= clipRect.bottom && hr.bottom >= clipRect.top) {
                drawRect.left   = hr.left   > clipRect.left   ? hr.left   : clipRect.left;
                drawRect.top    = hr.top    > clipRect.top    ? hr.top    : clipRect.top;
                drawRect.right  = hr.right  < clipRect.right  ? hr.right  : clipRect.right;
                drawRect.bottom = hr.bottom < clipRect.bottom ? hr.bottom : clipRect.bottom;
            }
            BackgroundTexture.Tile(*(CXRect*)&drawRect, BackgroundTint, 0xff000000);
        }
    }
done:
    return 0;
}
#pragma optimize("", on)
