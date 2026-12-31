#include "CXWnd.h"
#pragma optimize("t", on)

#include "CXPoint.h"
// 0x00571360 CXWnd::HitTest (Mac HitTest(CXPoint, int*) const): returns 0; *hitElementId gets the first piece under pt -- 2-6
// (client area, boxes, title bar), then the border's 0x11-0x1c, the vertical scrollbar's 7-0xb, the horizontal one's 0xc-0x10,
// each while the window has them -- or 0
int CXWnd::HitTest(CXPoint pt, int* hitElementId) const   // CXWnd vtable 0x005eaa94 slot 51
{
    int hit_id;
    *hitElementId = 0;
    if (WindowStyleFlags & 0x8000)
        return 0;

    {
        CXRect* p = &GetScreenRect(); // 0x005751c0
        if (pt.x < p->left) goto zero_exit;
        if (pt.x >= p->right) goto zero_exit;
        if (pt.y < p->top) goto zero_exit;
        if (pt.y >= p->bottom) goto zero_exit;
    }

    {
        int id = 2;
        do {
            CXRect rect = GetHitTestRect(id);   // vtable slot 52
            if (pt.x >= rect.left && pt.x < rect.right && pt.y >= rect.top && pt.y < rect.bottom)
                { hit_id = id; goto done; }
            id++;
        } while (id <= 6);
    }

    if (WindowStyleFlags & 0x40) {
        int id = 0x11;
        do {
            CXRect rect = GetHitTestRect(id);   // vtable slot 52
            if (pt.x >= rect.left && pt.x < rect.right && pt.y >= rect.top && pt.y < rect.bottom)
                { hit_id = id; goto done; }
            id++;
        } while (id <= 0x1c);
    }

    if (WindowStyleFlags & 0x1) {
        int id = 7;
        do {
            CXRect rect = GetHitTestRect(id);   // vtable slot 52
            if (pt.x >= rect.left && pt.x < rect.right && pt.y >= rect.top && pt.y < rect.bottom)
                { hit_id = id; goto done; }
            id++;
        } while (id <= 0xb);
    }

    if (WindowStyleFlags & 0x2) {
        int id = 0xc;
        do {
            CXRect rect = GetHitTestRect(id);   // vtable slot 52
            if (pt.x >= rect.left && pt.x < rect.right && pt.y >= rect.top && pt.y < rect.bottom)
                { hit_id = id; goto done; }
            id++;
        } while (id <= 0x10);
    }

    return 0;
done:
    *hitElementId = hit_id;
    return 0;
zero_exit:
    *hitElementId = 0;
    return 0;
}
#pragma optimize("", on)
