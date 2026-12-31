extern int g_0x00809dc8; // 0x00809dc8; g_nLastFoundHTCode (CXWndManager.h), the hit type FindWnd 0x005a0530 caches with its last window
extern int g_FindWndLastPointX; // 0x00809dd0; the x of the last point searched (the cache)
extern int g_FindWndLastPointY; // 0x00809dd4; the y of the last point searched (the cache)
// 0x005a0530 CXWndManager::FindWnd (Mac, MMOBUGS EQClasses.h:5083 CXWnd* FindWnd(CXPoint, int*) const): the window at the point and the
// piece hit (HitTest 0x00571360): the active window if the point is on it, else the topmost visible top-level window there, or its child there
// (GetChildWndAt 0x00573c80); the answer is cached with the point

#include "CXPoint.h"

#include "CXWnd.h"

#include "EQMisc.h"   // mouse_hover_window
extern "C" CXWnd* g_0x00809dd8; // mouse_hover_window

#pragma optimize("gty", on)

#include "CXWndManager.h"

CXWnd* CXWndManager::FindWnd(CXPoint pt, int* pHitTest) const   // 0x005a0530
{
    CXWnd* pWnd;
    CXWnd* result = 0;

    if (pt.x == g_FindWndLastPointX && pt.y == g_FindWndLastPointY) {   // 0x00809dd4; 0x00809dd0
        CXWnd* pHover = mouse_hover_window;   // 0x00809dd8
        *pHitTest = g_nLastFoundHTCode;   // 0x00809dc8
        return pHover;
    }

    if (ActiveWnd != 0) {
        int type = 0;
        ActiveWnd->HitTest(pt, &type);
        if (type != 0 && type != 1) {
            *pHitTest = type;
            result = ActiveWnd;
        }
    } else {
        result = ActiveWnd;
    }

    for (int i = Windows.count - 1; i >= 0; i--) {
        if (ActiveWnd != 0)
            break;
        CXWnd** p;
        if (i < Windows.count && i >= 0 && Windows.data != 0)
            p = Windows.data + i;
        else
            p = Windows.data;
        pWnd = *p;
        if (pWnd == 0)
            continue;
        if (pWnd->IsReallyVisible() == 0)
            continue;
        if (pWnd->ParentWnd != 0)
            continue;
        int type = 0;
        pWnd->HitTest(pt, &type);
        if (type == 0 || type == 1)
            continue;
        result = pWnd;
        *pHitTest = type;
        if (type == 2) {
            CXWnd* child = pWnd->GetChildWndAt(pt);   // 0x00573c80
            if (child != 0) {
                result = child;
                child->HitTest(pt, pHitTest);
            }
        }
        if (result != 0)
            break;
    }

    if (result != 0) {
        mouse_hover_window = result;   // 0x00809dd8
        g_FindWndLastPointX = pt.x;   // 0x00809dd0
        g_FindWndLastPointY = pt.y;   // 0x00809dd4
        g_nLastFoundHTCode = *pHitTest;   // 0x00809dc8
    }
    return result;
}
#pragma optimize("", on)
