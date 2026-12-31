#include "CRaidWnd.h"
// 0x00431d0a CRaidWnd_FindOpenIndexInGroup
// Mac (__ZN8CRaidWnd20FindOpenIndexInGroupEi) and MMOBUGS's list (EQClasses.h:3871, EQClasses.cpp:2552); not found in
// PPC's strings. Ours: FindEmptyRaidListItem. It returns the first of the group's six rows in PlayerList whose column 1
// reads "empty", or -1. Caller: AddPlayertoList 0x0042fffa.
#include "CListWnd.h"

int CRaidWnd::FindOpenIndexInGroup(int groupIndex)   // 0x00431d0a
{
    int cmp;
    int i = groupIndex * 7;
    int end = i + 6;
    for (; i < end; i++) {
        cmp = PlayerList->GetItemText(i, 1).operator==((unsigned char*)"empty");
        if (cmp)
            return i;
    }
    return -1;
}
