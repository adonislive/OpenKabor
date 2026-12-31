#include "CRaidWnd.h"
#include "EQ_Character.h"   // the constants this file now names
// 0x0049e46a CRaid_UpdateClassColor
#include "CRaid.h"
void CRaid::UpdateClassColor(int classId, unsigned long param2)   // 0x0049e46a
{
    int color = 0;
    switch (classId) {
        case CLASS_WARRIOR - 1: color = 8; break;
        case CLASS_CLERIC - 1: color = 15; break;
        case CLASS_PALADIN - 1: color = 2; break;
        case CLASS_RANGER - 1: color = 6; break;
        case CLASS_SHADOWKNIGHT - 1: color = 14; break;
        case CLASS_DRUID - 1: color = 13; break;
        case CLASS_MONK - 1: color = 7; break;
        case CLASS_BARD - 1: color = 11; break;
        case CLASS_ROGUE - 1: color = 3; break;
        case CLASS_SHAMAN - 1: color = 4; break;
        case CLASS_NECROMANCER - 1: color = 9; break;
        case CLASS_WIZARD - 1: color = 5; break;
        case CLASS_MAGICIAN - 1: color = 10; break;
        case CLASS_ENCHANTER - 1: color = 1; break;
        case CLASS_BEASTLORD - 1: color = 12; break;
    }
    g_pRaidWnd->SetClassColor(classId, param2); // 0x00431af5
    for (int i = 0; i < 0x48; i++) {
        if (MemberPresent[i] == 1
            && (short)Members[i].ClassValue == (short)color) {
            g_pRaidWnd->SetPlayerClassColor( // 0x004319cb
                Members[i].Name,
                color,
                Members[i].GroupNumber);
        }
    }
}
