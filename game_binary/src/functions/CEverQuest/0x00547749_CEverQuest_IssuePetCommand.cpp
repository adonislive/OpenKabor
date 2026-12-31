#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
// 0x00547749 CEverQuest::IssuePetCommand
// Zeal (on our binary) calls it (int command, short spawn_id) (game_structures.h:1206), and the target goes into petCmd::targetId, a
// short (:42); Mac and PPC give (PetCommandType, int). PetCommandType has no type of ours, so the command is an int.
#include "EQ_Main.h"
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a


#include "StringTable.h"

#include "CEverQuest.h"
#include "Packets.h"   // petCmd, message 0x4245
#pragma optimize("y", off)
void CEverQuest::IssuePetCommand(int cmd, short targetId)   // 0x00547749
{
    if (cmd == 0xf) {
        int* player = (int*)g_pEntityList;
        if (!player) goto no_player;
        { short myId = (short)g_pSelf->SpawnId;
        while (player) {
            if ((short)((EQPlayer*)player)->PetOwnerSpawnId == myId) break;
            player = (int*)((EQPlayer*)player)->Next;
        } }
        no_player:
        if (!player) {
            int msg = (int)g_pStringTable->getString(STR_YOU_DONT_HAVE_A_PET_TO, 0); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat((char*)(msg)); // 0x005380fd
        } else {
            int msg = (int)g_pStringTable->getString(STR_TARGETING_YOUR_PET, 0); // 0x007f9490; 0x00550efe
            dsp_chat((char*)(msg));
            g_pTarget = (EQPlayer*)(int)player;
            if (g_pEQMain)
                g_pEQMain->NeedsRedraw = 1;
        }
    } else if (cmd) {
        petCmd pkt;   // message 0x4245: a pet command
        pkt.cmd = cmd;
        pkt.targetId = targetId;
        send_message((int)&g_world, OP_PetCommands, &pkt, sizeof(pkt), 1);   // 0x0054e51a
    }
}
#pragma optimize("y", on)
