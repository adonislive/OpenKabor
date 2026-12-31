#include "CRaidWnd.h"
// 0x00430946 CRaidWnd_AddSeparator
// MMOBUGS's list's name only (EQClasses.h:3873, void AddSeparator(void), private; EQClasses.cpp:2513, after
// ClearPlayerList 0x004307eb, as in ours); Mac and PPC have the name only for CContextMenu. Ours:
// AddEmptyGroupSeparatorRow. It adds the empty row (item data 0x40000000) that ClearPlayerList puts after every
// group's six rows. Caller: ClearPlayerList 0x004307eb.
// Adds empty separator row to raid list: CXStr implicit conversion + AddString + SetItemData
extern "C" int g_0x0062ffe0;
#include "CXStr.h"
#include "CListWnd.h"
void CRaidWnd::AddSeparator()   // 0x00430946
{
    int row = PlayerList->AddString((const char*)&g_0x0062ffe0, -1, 0, 0); // 0x005797a0
    PlayerList->SetItemData(row, 0x40000000); // 0x00579d70
}
