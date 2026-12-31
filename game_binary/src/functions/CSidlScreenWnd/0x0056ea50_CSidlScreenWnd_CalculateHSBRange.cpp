// 0x0056ea50 CSidlScreenWnd_CalculateHSBRange
#pragma optimize("t", on)




#include "CSidlScreenWnd.h"


#include "CXWnd.h"
void CSidlScreenWnd::CalculateHSBRange()   // 0x0056ea50
{
    if (!((int)WindowStyleFlags & 2))
        return;

    CXRect* cr = (CXRect*)&GetClientRect();   // slot 54
    int lt = cr->left;
    int width = cr->right - lt;
    int maxW = cr->right - lt;

    CXWnd* child = (CXWnd*)GetFirstChildWnd();   // 0x00573d10
    while (child) {
        CXRect* r = (CXRect*)(&child->GetRelativeRect()); // 0x005750c0
        if (r->right > maxW)
            maxW = r->right;
        child = (CXWnd*)(child)->GetNextSib(); // 0x00573d30
    }

    if (maxW <= width) {
        (int)HScrollPos = 0;
        (int)HScrollMax = 0;
    } else {
        cr = (CXRect*)&GetClientRect();   // slot 54
        int range = maxW + (cr->left - cr->right) + 5;
        (int)HScrollMax = range;
        if (HScrollPos > range)
            (int)HScrollPos = range;
    }
}
#pragma optimize("", on)
