#include "EqSoundManager.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "CTrainWnd.h"
#include "Packets.h"   // GMTrainEnd_Struct, message 0x409D out

// 0x0043a246 CTrainWnd_Deactivate
// thiscall, 0 stack params

extern "C" int g_0x007d0258;   // global flag
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); some data

#include "CXWnd.h"
#include "EQMisc.h"   // g_WaitingForNPC

extern "C" int __cdecl send_message(int, int, int, int, int);  // 0x0054e51a; send_message


void CTrainWnd::Deactivate()   // 0x0043a246
{
    Activated = 0;
    g_pEqSoundManager->SetMusicSelection(7, 0); // 0x004d54c1

    if (g_pGMSpawn != 0) {
        g_pEqSoundManager->SetMusicSelection(7, 0); // 0x004d54c1

        GMTrainEnd_Struct data;   // message 0x409D: training ends
        data.npcid = (short)g_pGMSpawn->SpawnId;
        data.playerid = (short)g_pSelf->SpawnId;

        send_message((int)&g_world, OP_GMEndTraining, (int)&data, sizeof(data), 1);   // 0x0054e51a

        g_WaitingForNPC = 0;
        g_pGMSpawn = 0;
        g_pTarget = 0;
    }

    Show(0, 1); // 0x00572310
}
