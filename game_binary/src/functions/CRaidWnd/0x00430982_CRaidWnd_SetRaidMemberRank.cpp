#include "CListWnd.h"
#include "CRaidWnd.h"

// 0x00430982 CRaidWnd_SetRaidMemberRank
// Pattern: __EH_prolog SEH + local CXStr w/ destructor + CXStr::operator=(const char*)
//          + CXStr by-value to non-virtual __thiscall (CListWnd::SetItemText)
// p1 = playerName (const char*), p2 = rankText (const char*), p3 = groupIndex (int)

#include "Interlocked.h"

#include "CXStr.h"



void CRaidWnd::SetRaidMemberRank(const char* playerName, const char* rankText, int groupIndex)   // 0x00430982
{
    if ((int)SidlPiece) {
        CXStr str;
        str = rankText; // 0x00576190
        if (groupIndex == -1) {
            int row = FindIndexNotInGroupList((char*)(playerName)); // 0x00431d89
            if (row != -1) {
                NotInGroupPlayerList->SetItemText(row, 4, *(CXStr*)&(str)); // 0x00579dc0
            }
        } else {
            int row = FindPlayerIndexInGroup((char*)(playerName), groupIndex); // 0x00431e43
            if (row != -1) {
                PlayerList->SetItemText(row, 4, *(CXStr*)&(str)); // 0x00579dc0
            }
        }
    }
}
