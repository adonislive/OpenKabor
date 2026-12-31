// 0x004318d0 CRaidWnd_SetPlayerClassColor
// Mac (__ZN8CRaidWnd19SetPlayerClassColorEisi), PPC (SetPlayerClassColor__8CRaidWndFisi) and MMOBUGS's list
// (EQClasses.h:3855, EQClasses.cpp:2540); ours: SetPlayerClassColor_. The by-row overload of SetPlayerClassColor 0x004319cb
// (which takes the name): it colours column 3 of the row from ClassColors by class, in NotInGroupPlayerList when
// groupNum is -1, else in PlayerList. Callers: AddPlayertoList 0x0042fffa (three calls).
#include "CListWnd.h"
#include "EQ_Character.h"   // the constants this file now names
#include "CRaidWnd.h"
void CRaidWnd::SetPlayerClassColor(int row, short classIdx, int groupNum)   // 0x004318d0
{
    if (!(int)SidlPiece)
        return;
    char* pList;
    if (groupNum == -1)
        pList = (char*)NotInGroupPlayerList;
    else
        pList = (char*)PlayerList;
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
}
