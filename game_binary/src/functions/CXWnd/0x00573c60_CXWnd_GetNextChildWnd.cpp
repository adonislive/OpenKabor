

// 0x00573c60 CXWnd::GetNextChildWnd -- MMOBugs GetNextChildWnd(CXWnd*) const: the child's next sibling, if it is this window's child.
#pragma optimize("gty", on)
#include "CXWnd.h"
CXWnd* CXWnd::GetNextChildWnd(CXWnd* child) const   // 0x00573c60
{
    if (!child) return 0;
    if (child->ParentWnd != this) return 0;
    return child->GetNextSib(); // 0x00573d30
}
#pragma optimize("s", on)
