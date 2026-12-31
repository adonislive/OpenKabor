#include "CListWnd.h"
#include "CXWnd.h"
// 0x005a1d20 CComboWnd::OnMove (Mac, MMOBUGS): moves its list with it (GetListRect 0x005a16c0, MoveAndInvalidate 0x00573600)

#pragma optimize("t", on)



#include "CComboWnd.h"   // the class (GetListRect 0x005a16c0: was a local one-member view)

// 0x005a1d20 (the real virtual, so the vtable slot reaches it)
int CComboWnd::OnMove(CXRect oldRect)   // 0x005a1d20
{
    CXRect local;
    ((CXWnd*)(ListWnd))->MoveAndInvalidate(*(CXRect*)&(this->GetListRect())); // 0x00573600; 0x005a16c0 by-value GetListRect in its out-pointer form
    return 0;
}
#pragma optimize("", on)
