// 0x005751c0 CXWnd_GetScreenRect -- Source shape: the parent's client rect's left and top are read as one unsigned __int64 (one load, a logical >> 32)

#pragma optimize("t", on)



#include "CXWnd.h"

// const: Mac / PPC GetScreenRect() const
CXRect CXWnd::GetScreenRect() const   // 0x005751c0
{
    if ((WindowStyleFlags & 0x80) && ParentWnd) {
        CXRect relRect = GetRelativeRect();
        CXWnd* par = ParentWnd;
        if (par->WindowStyleFlags & 0x3) {
            int sx = par->HScrollPos;
            int l = relRect.left;
            int r = relRect.right;
            int sy = par->VScrollPos;
            int t = relRect.top;
            l -= sx;
            r -= sx;
            int b = relRect.bottom;
            t -= sy;
            b -= sy;
            relRect.left = l;
            relRect.right = r;
            relRect.top = t;
            relRect.bottom = b;
        }
        CXRect ps = par->GetClientRect();
        unsigned __int64 off = *(unsigned __int64*)&ps;
        int pl = (int)off;
        int pt = (int)(off >> 32);
        relRect.left += pl;
        relRect.right += pl;
        relRect.top += pt;
        relRect.bottom += pt;
        return relRect;
    }
    return *(CXRect*)&Location;
}

#pragma optimize("", on)
