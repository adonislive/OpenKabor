

// 0x00574330 CXWnd::DrawChildren -- MMOBugs DrawChildren() const: DoAllDrawing on each child, -1 at the first failure.
#pragma optimize("t", on)
#include "CXWnd.h"
int CXWnd::DrawChildren() const   // 0x00574330
{
    int result = -1;
    if (!IsMinimized) {
        CXWnd* child = GetFirstChildWnd(); // 0x00573d10
        while (child) {
            if (child->DoAllDrawing() < 0) // 0x00573fb0
                goto done;
            child = GetNextChildWnd(child); // 0x00573c60
        }
    }
    result = 0;
done:
    return result;
}
#pragma optimize("s", on)
