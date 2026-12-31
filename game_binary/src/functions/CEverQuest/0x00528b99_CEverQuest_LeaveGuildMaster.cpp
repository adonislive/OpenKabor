#include "EqSoundManager.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "CTrainWnd.h"
#include "Packets.h"   // GMTrainEnd_Struct, message 0x409D out
#include "EQPlayer.h"
extern int g_0x0063beb0; // best guess: oldScreenMode_ptr
// 0x00528b99 CEverQuest::LeaveGuildMaster
extern "C" unsigned char g_0x008092d8;
#include "EQ_Main.h"
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a
extern "C" int g_0x007d0258;

#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQMisc.h"   // g_ScreenMode
void CEverQuest::LeaveGuildMaster()   // 0x00528b99
{
    if (g_bNewUI) {
        g_pTrainWnd->Deactivate();
        return;
    }
    if (!g_pEQMain) return;
    if (g_pEQMain->CurrentScreen != 6) return;
    g_pEqSoundManager->SetMusicSelection(7, 0); // 0x004d54c1
    g_pEQMain->Deactivate();   // vtable slot 2
    g_pEQMain->CurrentScreen = g_pEQMain->PreviousScreen;
    g_pEQMain->Activate();   // vtable slot 1
    GMTrainEnd_Struct spawnIds;   // message 0x409D: training ends
    spawnIds.npcid = (short)g_pGMSpawn->SpawnId;
    spawnIds.playerid = (short)g_pSelf->SpawnId;
    send_message((int)&g_world, OP_GMEndTraining, &spawnIds, sizeof(spawnIds), 1);   // 0x0054e51a
    g_WaitingForNPC = 0;
    g_pGMSpawn = 0;
    g_pTarget = 0;
    if (g_0x0063beb0 == 2) {
        g_ScreenMode = 2;
        if (g_pEQMain)
            g_pEQMain->NeedsRedraw = 1;
        g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
    }
}
