extern "C" unsigned char g_0x008092d8;

#include "CRaidWnd.h"
#include "EQ_PC.h"

// 0x0049e0a6 CRaid_RemoveRaidMember
#include "CRaid.h"
#include "EQMisc.h"   // g_bNewUI
void CRaid::RemoveRaidMember()   // 0x0049e0a6
{
    if (g_bNewUI) {
        if (IsRaidLeader() && TargetIndex >= 0) {   // 0x0049d29b
            char* memberName = Members[TargetIndex].Name;
            if (*memberName) {
                char* myName = g_pCharInfo->Name;
                SendRaidMsg(5, myName, memberName, 0);   // 0x0049e9b3
                g_pRaidWnd->SetRaidTarget(Members[TargetIndex].Name, Members[TargetIndex].GroupNumber, 0, -1);   // 0x004313e2
                TargetIndex = -1;
                return;
            }
        }
        char* name = g_pCharInfo->Name;
        SendRaidMsg(5, name, name, 0);   // 0x0049e9b3
    }
}
