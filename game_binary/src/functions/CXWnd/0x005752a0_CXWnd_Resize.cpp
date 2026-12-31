
// 0x005752a0 CXWnd_Resize
#pragma optimize("gty", on)
#include "CXWnd.h"
int CXWnd::Resize(int width, int height) {   // 0x005752a0
    CXRect rect = GetScreenRect();
    rect.right = rect.left + width;
    rect.bottom = rect.top + height;
    MoveAndInvalidate(rect);
    return 0;
}
#pragma optimize("", on)
