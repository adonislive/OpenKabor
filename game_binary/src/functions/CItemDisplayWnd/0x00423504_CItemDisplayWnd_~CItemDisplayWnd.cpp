#include "CItemDisplayWnd.h"
// 0x00423504 CItemDisplayWnd::~CItemDisplayWnd
// SEH destructor: __EH_prolog (cookie 0x005d91d8) + 2 polymorphic ptr deletes
//                 + 2 CXStr member dtors + base CSidlScreenWnd dtor.


struct Inner_idw {
    virtual ~Inner_idw();
};

// 0x00423504 CItemDisplayWnd::~CItemDisplayWnd
CItemDisplayWnd::~CItemDisplayWnd()  // CItemDisplayWnd on the header (0x00423504, 0x0056e680; its members CXStr_idw field_144/148 now the header's CXStr Unknown144/148)
{
    if (SpellIcons)  // +0x234
        delete (Inner_idw*)SpellIcons;
    if (DragItem)  // +0x238
        delete (Inner_idw*)DragItem;
}
