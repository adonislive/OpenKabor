#include "EQ_PC.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
extern "C" int g_0x00798738; // CampingInProgress (the C name 0x00530829 defines -- SH)
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x00547808 CEverQuest::LootCorpse


extern "C" int g_0x007d0258;          // g_characterStatusEffect
#include "EQ_Main.h"
extern "C" unsigned char g_0x008092d8;// is_new_ui
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" int send_message(int world, int opcode, void* data, int size, int flag); // 0x0054e51a; __cdecl send_message


#include "StringTable.h"


#pragma optimize("y", off)
#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQ_Character.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_bNewUI
#include "Packets.h"   // eq_exception, message 0x4148 out
int CEverQuest::LootCorpse(EQPlayer* targetEntity, int param2)   // 0x00547808
{
    if (targetEntity != 0 && targetEntity->Type >= 2 &&
        g_pSelf != 0 &&
        (int)g_pSelf->ActorInfo->DeathTimer == 0 && (int)g_pSelf->ActorInfo->AttachedEntity == 0 &&
        (g_pEQMain != 0 || g_bNewUI != 0) &&
        g_WaitingForNPC == 0 && g_WaitingForServerAck == 0 &&
        g_CampingInProgress == 0 && g_pCorpse == 0 &&   // 0x00798738
        g_pCharInfo->Deity != DEITY_MNPC) {
        float threshold = targetEntity->ModelHeightOffset * 1.6f + 14.0f;
        if (g_pDisplay->PlayerDistance(targetEntity, g_pSelf, 1.2f) > threshold) { // 0x004b1f80
            dsp_chat(g_pStringTable->getString(STR_YOU_ARE_TOO_FAR_AWAY_TO, 0), 0xd, 1); // 0x007f9490; 0x00550efe
        } else {
            g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
            g_WaitingForNPC = g_WaitingForNPC + 1;
            if (g_WaitingForNPC != 1) {
                eq_exception errorPacket;   // message 0x4148, sent with oldNum -4 and the g_WaitingForNPC count when a loot starts while one is pending
                errorPacket.newNum = g_WaitingForNPC;
                errorPacket.oldNum = 0xfffffffc;
                errorPacket.msg = 0xb;
                send_message((int)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
            }
            g_pCorpse = targetEntity;
            g_WaitingForNPC = 1;
            send_message((int)&g_world, OP_LootRequest, (char*)&targetEntity->SpawnId, 2, 1);   // 0x0054e51a
            return 1;
        }
    }
    return 0;
}
#pragma optimize("y", on)
