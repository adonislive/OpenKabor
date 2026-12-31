#include "CSelectorWnd.h"
// 0x00431f37 CSelectorWnd::CSelectorWnd
// Twin: CGroupWnd 0x0041eebf, CBuffWindow 0x00408d3a (0x0056e1e0 CSidlScreenWnd::CSidlScreenWnd (4-arg) ctor pattern)
// 9 toggle buttons + 9 key indices + field_17c + field_180 byte



#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x00431f37 CSelectorWnd::CSelectorWnd
CSelectorWnd::CSelectorWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("SelectorWindow"), -1, 0)   // 0x005fe3a8
{
    Activated = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        ToggleButton[0] = (CButtonWnd*)GetChildItem(CXStr("SELW_CastSpellToggleButton"));   // 0x005fe38c
        ToggleButton[1] = (CButtonWnd*)GetChildItem(CXStr("SELW_ActionsToggleButton"));   // 0x005fe370
        ToggleButton[2] = (CButtonWnd*)GetChildItem(CXStr("SELW_InventoryToggleButton"));   // 0x005fe354
        ToggleButton[3] = (CButtonWnd*)GetChildItem(CXStr("SELW_PetInfoToggleButton"));   // 0x005fe338
        ToggleButton[4] = (CButtonWnd*)GetChildItem(CXStr("SELW_FriendsToggleButton"));   // 0x005fe31c
        ToggleButton[5] = (CButtonWnd*)GetChildItem(CXStr("SELW_OptionsToggleButton"));   // 0x005fe300
        ToggleButton[6] = (CButtonWnd*)GetChildItem(CXStr("SELW_HotboxToggleButton"));   // 0x005fe2e8
        ToggleButton[7] = (CButtonWnd*)GetChildItem(CXStr("SELW_BuffToggleButton"));   // 0x005fe2d0
        ToggleButton[8] = (CButtonWnd*)GetChildItem(CXStr("SELW_HelpToggleButton"));   // 0x005fe2b8
        KeyIndices[0] = 0x5d;
        KeyIndices[1] = 0x61;
        KeyIndices[2] = 0x0c;
        KeyIndices[3] = 0x66;
        LastTimer = 0;
        KeyIndices[4] = 0x65;
        KeyIndices[5] = 0x67;
        KeyIndices[6] = 0x5f;
        KeyIndices[7] = 0x5e;
        KeyIndices[8] = 0x68;
    }
}
