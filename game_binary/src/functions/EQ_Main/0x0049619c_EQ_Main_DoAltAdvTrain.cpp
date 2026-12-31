#include "EQ_PC.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
// 0x0049619c EQ_Main_DoAltAdvTrain
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern "C" void __cdecl send_message(int world, int opcode, char* data, int size, int flag);   // 0x0054e51a
#include "EQ_Main.h"

#include "StringTable.h"

#include "CEverQuest.h"


#include "AltAdvManager.h"
void EQ_Main::DoAltAdvTrain()   // 0x0049619c
{
    int row = AltAdvTab;
    int col = AltAdvSelected;
    int abilityId = AltAdvList[row - 0x191][col][0];
    if (abilityId != 0) {
        if (g_pAltAdvManager->CanTrainAbility(g_pCharInfo, abilityId)) {  // 0x004b812a (0x0063d724) (0x007f94e8)
            char messageBuffer[256];
            char commandBuffer[256];
            sprintf(messageBuffer, "buy %d", abilityId);  // 0x005c5f6c; 0x005fb390
            strcpy(commandBuffer, messageBuffer);  // 0x005c63c0
            send_message((int)&g_world, OP_AAAction, commandBuffer, 0x100, 1);   // 0x0054e51a; message 0x4214: a 256-byte text command, here "buy <ability>" (the format "buy %d", 0x005fb390); the Server reads it as text (Handle_OP_AAAction: "on <percent>", "off", "buy <ability>"), so it has no record
        } else {
            g_pEverQuest->dsp_chat(  // 0x00537f99 (0x00809478)
                g_pStringTable->getString(STR_UNABLE_TO_TRAIN_IN_ABILITY_EQMAIN, 0), 0xd, 1);  // 0x00550efe (0x007f9490)
        }
    }
}
