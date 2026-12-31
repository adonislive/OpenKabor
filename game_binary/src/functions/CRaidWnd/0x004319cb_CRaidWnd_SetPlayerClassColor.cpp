// 0x004319cb CRaidWnd_SetPlayerClassColor
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "CListWnd.h"
#include "EQ_Character.h"   // the constants this file now names
#include "CRaidWnd.h"
extern "C" char string_CRaidWndSetPlayerClassColorPlayerNotFoun[];   // 0x005fe280
void CRaidWnd::SetPlayerClassColor(char* name, short classIdx, int groupNum)   // 0x004319cb
{
    if (!(int)SidlPiece)
        return;
    int row;
    char* pList;
    if (groupNum == -1) {
        row = FindIndexNotInGroupList(name); // 0x00431d89
        pList = (char*)NotInGroupPlayerList;
    } else {
        row = FindPlayerIndexInGroup(name, groupNum); // 0x00431e43
        pList = (char*)PlayerList;
    }
    if (row != -1) {
    switch (classIdx - 1) {
        case CLASS_WARRIOR - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[13]); break; // 0x00579eb0
        case CLASS_CLERIC - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[2]); break; // 0x00579eb0
        case CLASS_PALADIN - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[8]); break; // 0x00579eb0
        case CLASS_SHADOWKNIGHT - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[11]); break; // 0x00579eb0
        case CLASS_RANGER - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[9]); break; // 0x00579eb0
        case CLASS_DRUID - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[3]); break; // 0x00579eb0
        case CLASS_MONK - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[6]); break; // 0x00579eb0
        case CLASS_BARD - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[0]); break; // 0x00579eb0
        case CLASS_ROGUE - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[10]); break; // 0x00579eb0
        case CLASS_SHAMAN - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[12]); break; // 0x00579eb0
        case CLASS_NECROMANCER - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[7]); break; // 0x00579eb0
        case CLASS_WIZARD - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[14]); break; // 0x00579eb0
        case CLASS_MAGICIAN - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[5]); break; // 0x00579eb0
        case CLASS_ENCHANTER - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[4]); break; // 0x00579eb0
        case CLASS_BEASTLORD - 1: ((CListWnd*)pList)->SetItemColor(row, 3, ClassColors[1]); break; // 0x00579eb0
    }
    } else {
        fdebug(string_CRaidWndSetPlayerClassColorPlayerNotFoun, name);   // 0x00564b10; 0x005fe280
    }
}
