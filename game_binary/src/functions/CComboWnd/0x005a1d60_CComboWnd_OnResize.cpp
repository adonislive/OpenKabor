#include "CListWnd.h"
#include "CComboWnd.h"
// 0x005a1d60 CComboWnd::OnResize (Mac, MMOBUGS): moves its list with it (GetListRect 0x005a16c0, MoveAndInvalidate 0x00573600)

#pragma optimize("t", on)




#include "CXWnd.h"
int CComboWnd::OnResize(int unused1, int unused2)   // 0x005a1d60
{
    ((CXWnd*)(ListWnd))->MoveAndInvalidate(*(CXRect*)&(this->GetListRect())); // 0x00573600; 0x005a16c0 by-value GetListRect in its out-pointer form
    return 0;
}
#pragma optimize("", on)
