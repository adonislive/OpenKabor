#include "EQPlayer.h"

// 0x00547182 CEverQuest::ClickedPlayer
// Mac __ZN10CEverQuest13ClickedPlayerEss, PPC ClickedPlayer__10CEverQuestFss, MMOBUGS CEverQuest__ClickedPlayer; the old label was
// CEverQuest_v::ClickedPlayer, and the file name CEverQuest__ClickedPlayer.
#include "CEverQuest.h"
#include "CDisplay.h"
EQPlayer* CEverQuest::ClickedPlayer(short mouseX, short mouseY)   // 0x00547182
{
    int actor = g_pDisplay->GetClickedActor((int)mouseX, (int)mouseY, 0); // 0x004b008a
    if (actor)
        actor = (int)g_pEntityList->is_player_actor((T3D_tagACTORINSTANCE*)actor); // 0x0050837b
    return (EQPlayer*)actor;
}
