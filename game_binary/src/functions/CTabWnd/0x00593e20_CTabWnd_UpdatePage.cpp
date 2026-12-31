#include "CXSize.h"
#include "CTAFrameDraw.h"
#include "CTextureAnimation.h"
#pragma optimize("t", on)
// 0x00593e20 CTabWnd::UpdatePage (Mac, MMOBUGS UpdatePage()): sets the page rect (SetPageRect 0x00593c90): left 0, top TabHeight less
// the tab border's piece 11 height, right and bottom the client rect's width and height; the constructor 0x005934f0, InsertPage
// 0x00593b20, OnResize 0x00593e00 and OnShow 0x00593e10 call it
// Source shape: the client rect is read in a nested scope with an unused rect, as eqgame's frame has it



// 0x00593e20
#include "CTabWnd.h"
void CTabWnd::UpdatePage()   // 0x00593e20
{
    CXRect args;
    args.left = 0;
    {
        CXRect tempRect;
        CXRect* clientRect = &GetClientRect();
        args.right = clientRect->right - clientRect->left;
        args.bottom = clientRect->bottom - clientRect->top;
    }
    CXSize sz = TabBorderTemplate->Pieces[11]->Size;
    args.top = TabHeight - sz.cy;
    SetPageRect(*(CXRect*)&(args)); // 0x00593c90
}
#pragma optimize("", on)
