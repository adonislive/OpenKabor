#include "CRaidWnd.h"
// 0x0042fffa CRaidWnd_AddPlayertoList
// __thiscall, this=ESI, RET 0x1c (7 stack params), __EH_prolog SEH frame
// Pattern: CXStr local 'text' (SEH dtor) + CXStr by-value to CListWnd::SetItemText/AddString/GetItemText
// Twins: 0x004305fc RemovePlayerFromList, 0x00430982 SetRaidMemberRank, 0x00430946 AddSeparator

#include "Interlocked.h"

extern "C" int g_0x0062ffe0;   // empty string ""

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "CXStr.h"

#include "CListWnd.h"


void CRaidWnd::AddPlayertoList(char* p1, char* p2, char* p3, char* p4, int groupIndex, short rank, bool bMove)   // 0x0042fffa
{
    if (!(int)SidlPiece) {
        return;
    }

    CXStr text;
    int row;
    if (groupIndex == -1) {
        row = NotInGroupPlayerList->AddString( // 0x005797a0
            CXStr((const char*)&g_0x0062ffe0), -1, 0, 0);
        text = (const char*)p2;
        NotInGroupPlayerList->SetItemText(row, 1, text); // 0x00579dc0
        NotInGroupPlayerList->SetItemColor(row, 1, -1); // 0x00579eb0
        text = (const char*)&g_0x0062ffe0;
        text = (const char*)p4;
        NotInGroupPlayerList->SetItemText(row, 2, text); // 0x00579dc0
        text = (const char*)&g_0x0062ffe0;
        text = (const char*)p3;
        NotInGroupPlayerList->SetItemText(row, 3, text); // 0x00579dc0
        text = (const char*)&g_0x0062ffe0;
        text = (const char*)p1;
        NotInGroupPlayerList->SetItemText(row, 4, text); // 0x00579dc0
        SetPlayerClassColor(row, rank, -1); // 0x004318d0
    } else {
        row = FindOpenIndexInGroup(groupIndex); // 0x00431d0a
        if (row == -1) {
            fdebug("CRaidWnd::AddPlayertoList, no spot found");   // 0x00564b10; 0x005fe1b8
        } else {
            int baseRow = groupIndex * 7;
            if (bMove && row != baseRow) {
                CXStr t1 = PlayerList->GetItemText(baseRow, 1); // 0x00578ed0
                CXStr t2 = PlayerList->GetItemText(baseRow, 2); // 0x00578ed0
                CXStr t3 = PlayerList->GetItemText(baseRow, 3); // 0x00578ed0
                CXStr t4 = PlayerList->GetItemText(baseRow, 4); // 0x00578ed0
                int savedColor = PlayerList->GetItemColor(baseRow, 3); // 0x00578fd0
                text = (const char*)p2;
                PlayerList->SetItemText(baseRow, 1, text); // 0x00579dc0
                PlayerList->SetItemColor(baseRow, 1, -1); // 0x00579eb0
                text = (const char*)&g_0x0062ffe0;
                text = (const char*)p4;
                PlayerList->SetItemText(baseRow, 2, text); // 0x00579dc0
                text = (const char*)&g_0x0062ffe0;
                text = (const char*)p3;
                PlayerList->SetItemText(baseRow, 3, text); // 0x00579dc0
                text = (const char*)&g_0x0062ffe0;
                text = (const char*)p1;
                PlayerList->SetItemText(baseRow, 4, text); // 0x00579dc0
                PlayerList->SetItemText(row, 1, t1); // 0x00579dc0
                PlayerList->SetItemColor(row, 1, -1); // 0x00579eb0
                PlayerList->SetItemText(row, 2, t2); // 0x00579dc0
                PlayerList->SetItemText(row, 3, t3); // 0x00579dc0
                PlayerList->SetItemText(row, 4, t4); // 0x00579dc0
                PlayerList->SetItemColor(row, 3, savedColor); // 0x00579eb0
                SetPlayerClassColor(baseRow, rank, groupIndex); // 0x004318d0
            } else {
                text = (const char*)p2;
                PlayerList->SetItemText(row, 1, text); // 0x00579dc0
                PlayerList->SetItemColor(row, 1, -1); // 0x00579eb0
                text = (const char*)&g_0x0062ffe0;
                text = (const char*)p4;
                PlayerList->SetItemText(row, 2, text); // 0x00579dc0
                text = (const char*)&g_0x0062ffe0;
                text = (const char*)p3;
                PlayerList->SetItemText(row, 3, text); // 0x00579dc0
                text = (const char*)&g_0x0062ffe0;
                text = (const char*)p1;
                PlayerList->SetItemText(row, 4, text); // 0x00579dc0
                SetPlayerClassColor(row, rank, groupIndex); // 0x004318d0
            }
        }
    }
}
