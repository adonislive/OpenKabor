
// 0x004176ec ExpandRectangle
// Fix: return result pointer to force MOV EAX, [EBP+8] before PUSH

// Left on purpose: this function is a rect method filed on CContainerWnd (the reason is on its declaration, include/CContainerWnd.h):
// its this is a rect, so ER_rect_v reads it as one (left / top / right / bottom at +0..+0xC), as CBuffWindow::MoveBuffWindowPosition's Rect_mbw does.
struct ER_rect_v {
    int left, top, right, bottom;
};

#include "CContainerWnd.h"
void* CContainerWnd::ExpandRectangle(void* result, int newLeft, int newTop, int newRight, int newBottom)   // 0x004176ec
{
    ER_rect_v local;

    local.left = ((ER_rect_v*)this)->left;
    if (local.left >= newLeft)
        local.left = newLeft;

    local.top = ((ER_rect_v*)this)->top;
    if (local.top >= newTop)
        local.top = newTop;

    local.right = ((ER_rect_v*)this)->right;
    if (local.right <= newRight)
        local.right = newRight;

    local.bottom = ((ER_rect_v*)this)->bottom;
    if (local.bottom <= newBottom)
        local.bottom = newBottom;

    *((ER_rect_v*)result) = local;
    return ((ER_rect_v*)result);
}
