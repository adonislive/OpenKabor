// 0x0056e9a0 CSidlScreenWnd_CalculateVSBRange
#pragma optimize("t", on)




#include "CSidlScreenWnd.h"


#include "CXWnd.h"
void CSidlScreenWnd::CalculateVSBRange()   // 0x0056e9a0
{
    if (!((int)WindowStyleFlags & 1))
        return;

    CXRect* cr = (CXRect*)&GetClientRect();   // slot 54
    int lt = cr->top;
    int height = cr->bottom - lt;
    int maxH = cr->bottom - lt;

    CXWnd* child = (CXWnd*)GetFirstChildWnd();   // 0x00573d10
    while (child) {
        CXRect* r = (CXRect*)(&child->GetRelativeRect()); // 0x005750c0
        if (r->bottom > maxH)
            maxH = r->bottom;
        child = (CXWnd*)(child)->GetNextSib(); // 0x00573d30
    }

    if (maxH <= height) {
        (int)VScrollPos = 0;
        (int)VScrollMax = 0;
    } else {
        cr = (CXRect*)&GetClientRect();   // slot 54
        int range = maxH + (cr->top - cr->bottom) + 5;
        (int)VScrollMax = range;
        if (VScrollPos > range)
            (int)VScrollPos = range;
    }
}
#pragma optimize("", on)
