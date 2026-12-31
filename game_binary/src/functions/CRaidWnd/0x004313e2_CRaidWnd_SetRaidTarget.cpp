// 0x004313e2 CRaidWnd_SetRaidTarget
// Mac (__ZN8CRaidWnd13SetRaidTargetEPciS0_i) and PPC (SetRaidTarget__8CRaidWndFPciPci), same signature, and
// MMOBUGS's list (EQClasses.h:3858, EQClasses.cpp:2528); ours: UpdateRaidTargetHighlight. It shows the raid's target in
// the lists: the old target's name (column 1) back to the default colour, the new target's in red (0xFFFF0000).
// Callers: CRaid::SetTargetRaidPlayer 0x0049d2c2 (three calls), CRaid::RemoveRaidMember 0x0049e0a6.
#include "CListWnd.h"
#include "CRaidWnd.h"
void CRaidWnd::SetRaidTarget(char* newName, int newGroupId, char* oldName, int oldGroupId)   // 0x004313e2
{
    if (oldName) {
        int row;
        if (oldGroupId == -1) {
            row = FindIndexNotInGroupList(oldName); // 0x00431d89
            if (row != -1)
                (NotInGroupPlayerList)->SetItemColor(row, 1, -1); // 0x00579eb0
        } else {
            row = FindPlayerIndexInGroup(oldName, oldGroupId); // 0x00431e43
            if (row != -1)
                (PlayerList)->SetItemColor(row, 1, -1); // 0x00579eb0
        }
    }
    if (newName) {
        int row;
        if (newGroupId == -1) {
            row = FindIndexNotInGroupList(newName); // 0x00431d89
            if (row != -1)
                (NotInGroupPlayerList)->SetItemColor(row, 1, (int)0xFFFF0000); // 0x00579eb0
        } else {
            row = FindPlayerIndexInGroup(newName, newGroupId); // 0x00431e43
            if (row != -1)
                (PlayerList)->SetItemColor(row, 1, (int)0xFFFF0000); // 0x00579eb0
        }
    }
}
