
// 0x0056eb00 CSidlScreenWnd::OnResize(int w, int h)

struct CXRect_or { int left, top, right, bottom; };

#include "CSidlScreenWnd.h"

#pragma optimize("t", on)
int CSidlScreenWnd::OnResize(int w, int h)   // 0x0056eb00
{
    CXRect_or r1, r2;
    CXRect_or* p;

    p = (CXRect_or*)&GetScreenRect();
    if (p->right - p->left != w)
        CalculateHSBRange();

    p = (CXRect_or*)&GetScreenRect();
    if (p->bottom - p->top != h)
        CalculateVSBRange();

    CXWnd* child = GetFirstChildWnd();
    if (child) {
        do {
            CXRect_or* pa = (CXRect_or*)&GetScreenRect();
            CXRect_or* pb = (CXRect_or*)&GetScreenRect();
            child->OnResize(pb->right - pb->left, pa->bottom - pa->top);   // slot 37
            child = child->GetNextSib(); // 0x00573d30
        } while (child);
        return (int)child;
    }
    return 0;
}
#pragma optimize("", on)
