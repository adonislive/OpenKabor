#include "CBuffWindow.h"
// 0x00409733 CBuffWindow_MoveBuffWindowPosition
// MMOBUGS's CXRect list names it void CXRect::Move(class CXPoint) (EQClasses.h:5050); this is a rect. It stays a
// CBuffWindow member: a Move declaration in CXRect.h builds 0 of 4 (
// CDisplay::MovePlayer 0x00504765 grows 8 bytes, and MainThread 0x005589d1's $T5878 scope table is renamed).
// thiscall, 2 stack params (RET 8), ECX=this. rect at this+0 (left0/top4/right8/bottom c).
// Trying CXPoint-by-value param (single 8-byte aggregate, RET 8).

struct CXPoint { int x; int y; };
struct Rect_mbw { int left, top, right, bottom; };   // this function's object: a rect (see CBuffWindow.h)


void CBuffWindow::MoveBuffWindowPosition(CXPoint pt)
{
    Rect_mbw* r = (Rect_mbw*)this;
    int width = r->right - r->left;
    int height = r->bottom - r->top;
    r->left = pt.x;
    r->top = pt.y;
    r->bottom = pt.y + height;
    r->right = pt.x + width;
}
