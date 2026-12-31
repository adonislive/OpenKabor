#include "CBuffWindow.h"

// 0x00408f3e CBuffWindow_Init

// (local struct CXRect: now CXRect.h)


void CBuffWindow::Init()   // 0x00408f3e
{
    NextRefreshTime = 0;
    CXRect* r = &GetClientRect();
    CXRect copy;
    copy.left = r->left;
    copy.top = r->top;
    copy.right = r->right;
    copy.bottom = r->bottom;
    Width = copy.right - copy.left;
    Height = copy.bottom - copy.top;
    InitFlag = 1;
}
