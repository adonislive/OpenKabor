#include "EQ_CharSelS.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "EQPlayer.h"
extern const float g_0x005e44b8;   // 0x005e44b8 .rdata 684.0f (const: the binary holds it in .rdata; defined in CCharacterSelect_data.cpp)
#include "CCharacterSelect.h"

// 0x0040f0d9 CCharacterSelect_Activate
#include "EQMisc.h"   // tp_coords, teleport_table, num_tp_coords
#include "CEverQuest.h"
#include "CXWnd.h"
void CCharacterSelect::Activate()   // 0x0040f0d9
{
    Init(); // 0x0040f068
    UpdateButtonNames(); // 0x0040f9c0
    EQPlayer* pSelf = g_pSelf;
    if (pSelf->ZoneId == 0xb9) {
        LocationByClass = 1;
        g_ZoneInfo.Floor = -3000.0f;   // 0x0079897C, 0xC53B8000
        g_pEverQuest->LoadSwitchesNonAvatar(g_pSelf->ZoneId); // 0x005472a3
        teleport_table[0].hdg = 0.0f;
        teleport_table[0].zoneid = 0;
        teleport_table[1].zoneid = 0;
        float fconst = g_0x005e44b8;
        teleport_table[0].index = 1;
        teleport_table[0].y = fconst;
        teleport_table[1].hdg = 0.0f;
        teleport_table[0].x = -890.0f;
        teleport_table[0].z = 130.0f;
        teleport_table[1].index = 2;
        teleport_table[1].y = fconst;
        teleport_table[1].x = -910.0f;
        teleport_table[1].z = 160.0f;
        num_tp_coords = 2;
    }
    Left(); // 0x00574b50
    Show(1, 1); // 0x00572310
    Activated = 1;
    SelectCharacter(0x3ea, 1); // 0x0040f56d
}
