#include "CRaidWnd.h"
// 0x0043130a CRaidWnd_UpdateMemberName
// Mac (__ZN8CRaidWnd16UpdateMemberNameEPcS0_i) and PPC (UpdateMemberName__8CRaidWndFPcPci), same signature, and
// MMOBUGS's list (EQClasses.h:3861, EQClasses.cpp:2525); ours: UpdateRaidWindowDisplay. It finds the member's row by
// the old name (FindIndexNotInGroupList 0x00431d89, or FindPlayerIndexInGroup 0x00431e43 in its group) and writes the
// new name into column 1. Caller: CRaid::RenameMember 0x0049d9da.
// Mirror solved same-class twin 0x00431b10 CRaidWnd_ResortRaidGroupList:
//   CXStr with OUT-OF-LINE converting ctor (-> g_0x00575f30) + inline copy ctor
//   (INTERLOCKED_INCREMENT) + inline dtor. Fresh CXStr by value to SetItemText.

#include "CXStr.h"

#include "CListWnd.h"


void CRaidWnd::UpdateMemberName(char* displayName, char* lookupName, int groupId)   // 0x0043130a
{
    if ((int)SidlPiece) {
        CXStr str1(displayName);
        CXStr str2(lookupName);
        int row;
        if (groupId == -1) {
            row = FindIndexNotInGroupList(lookupName); // 0x00431d89
            if (row != -1) {
                NotInGroupPlayerList->SetItemText(row, 1, displayName); // 0x00579dc0
            }
        } else {
            row = FindPlayerIndexInGroup(lookupName, groupId); // 0x00431e43
            if (row != -1) {
                PlayerList->SetItemText(row, 1, displayName); // 0x00579dc0
            }
        }
    }
}
