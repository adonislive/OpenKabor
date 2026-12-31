// 0x005750c0 CXWnd_GetRelativeRect: with the anchor styles and a parent, the rect its four anchors give against the parent's
// client rect; otherwise Location. Source shape: the anchored branch fills a local CXRect and returns it, which gives the
// original's field-order stores through a saved register.
#pragma optimize("t", on)


#include "CXWnd.h"

// 0x005750c0
CXRect CXWnd::GetRelativeRect() const {   // 0x005750c0 (Mac / PPC GetRelativeRect() const)
    if ((WindowStyleFlags & 0x100) && (WindowStyleFlags & 0x80) && ParentWnd) {
        CXRect par = ParentWnd->GetClientRect();
        int rx1, rx2, ry1, ry2;
        if (LeftAnchorToLeft) rx1 = LeftAnchorOffset; else rx1 = (par.right - LeftAnchorOffset) - par.left;
        if (RightAnchorToLeft) rx2 = RightAnchorOffset; else rx2 = (par.right - RightAnchorOffset) - par.left;
        if (TopAnchorToTop) ry1 = TopAnchorOffset; else ry1 = (par.bottom - TopAnchorOffset) - par.top;
        if (BottomAnchorToTop) ry2 = BottomAnchorOffset; else ry2 = (par.bottom - BottomAnchorOffset) - par.top;
        CXRect res;
        res.left = rx1;
        res.top = ry1;
        res.right = rx2;
        res.bottom = ry2;
        return res;
    }
    return *(CXRect*)&Location;
}
#pragma optimize("", on)
