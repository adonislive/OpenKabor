#include "CCharacterSelect.h"
#include "EQPlayer.h"

// 0x0040fd65 CCharacterSelect_RemoveExplorationModePlayers
// MMOBUGS's list's name only (EQClasses.h:1111, void RemoveExplorationModePlayers(void)); ours:
// RemoveNonSelectedCharacters. It deletes the players of the other non-empty character slots (found by name with
// GetPlayerFromName 0x005081db), except g_pSelf. Caller: LeaveExplorationMode 0x0040f445.
#include "CEverQuest.h"
extern "C" EQPlayer* GetPlayerFromName(const char*);   // 0x005081db


void CCharacterSelect::RemoveExplorationModePlayers()   // 0x0040fd65
{
    if (g_pEntityList == 0)
        return;
    int i = 0;
    do {
        if (i != SelectIndex) {
            if (!IsEmptyCharacterSlot(i)) {   // 0x0040f4c6
                CEverQuest* ev = g_pEverQuest;
                EQPlayer* player = GetPlayerFromName(ev->CharNames[i]);   // 0x005081db
                if (player) {
                    if (player != g_pSelf) {
                        player->~EQPlayer(); // 0x0050723d
                        ::operator delete((void*)player);  // 0x005c63b3
                    }
                }
            }
        }
        i++;
    } while (i < 8);
}
