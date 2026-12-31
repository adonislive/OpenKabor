#include "CRaidWnd.h"
// 0x0049d2c2 CRaid_SetTargetRaidPlayer
extern "C" {

}
class EQPlayer;   // Mac / PPC parameter type of do_target
void __cdecl do_target(EQPlayer* unused_param, char* target_name);   // definer's C++ declaration; 0x004fd9a7

#include "CRaid.h"
void CRaid::SetTargetRaidPlayer(char* playerName)   // 0x0049d2c2
{
    if (!playerName) {
        if (TargetIndex != -1) {
            g_pRaidWnd->SetRaidTarget( // 0x004313e2
                0, -1, Members[TargetIndex].Name, Members[TargetIndex].GroupNumber);
        }
        TargetIndex = -1;
    } else {
        int idx = FindPlayerIndex(playerName); // 0x0049e6e2
        if (idx != -1) {
            if (Members[idx].Name[0]) {
                char* name = Members[idx].Name;
                int oldIdx = TargetIndex;
                if (oldIdx != -1) {
                    g_pRaidWnd->SetRaidTarget( // 0x004313e2
                        playerName, Members[idx].GroupNumber,
                        Members[oldIdx].Name,
                        Members[oldIdx].GroupNumber);
                } else {
                    g_pRaidWnd->SetRaidTarget( // 0x004313e2
                        playerName, Members[idx].GroupNumber, 0, -1);
                }
                TargetIndex = idx;
                do_target(0, name);   // 0x004fd9a7
            }
        }
    }
}
