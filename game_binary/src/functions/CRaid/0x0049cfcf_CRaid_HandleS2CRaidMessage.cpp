#include "CRaidWnd.h"
#include <string.h>  // memset (the real C runtime header)

#include "CEverQuest.h"

#include "StringTable.h"


#include "Packets.h"   // RaidGeneral_Struct, the raid messages
#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
// 0x0049cfcf
void CRaid::HandleS2CRaidMessage(RaidGeneral_Struct* msg)   // 0x0049cfcf; message 0x4260 (each action's sub-handler takes it in its own parameter type)
{
    switch ((unsigned int)msg->action) {
    case 8: RaidCreated((int*)msg); break; // 0x0049d628
    case 0: AddRaidMember((int)(msg)); break; // 0x0049d680
    case 1: DeleteRaidMember((int)(msg)); break; // 0x0049d814
    case 2: RenameMember((char*)(msg)); break; // 0x0049d9da
    case 10:
        if (!((char)State & 4)) goto L_resetraid;
    case 5:
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOUR_RAID_WAS_DISBANDED, 0), 0x111, 1); // 0x007f9490; 0x00550efe
    L_resetraid:
        ResetRaid(); // 0x0049e76b
        g_pRaidWnd->ClearPlayerList(); // 0x004307eb
        break;
    case 6: InitializeRaid((char*)(msg)); break; // 0x0049d377
    case 4:
        State = 1;
        memset(LeaderName, 0, sizeof(LeaderName));  // 0x005c6810
        break;
    case 7:
        {
            char buf7[0x200];
            build_token_string_PARAM((char*)(buf7), (int)(STR_WAS_NOT_ASSIGNED_LEADERSHIP), msg->leader_name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(buf7, 0x111, 1); // 0x00537f99
        }
        break;
    case 0x15:
        {
            char buf15[0x200];
            build_token_string_PARAM((char*)(buf15), (int)(msg->parameter), msg->leader_name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(buf15, 0x111, 1); // 0x00537f99
        }
        break;
    case 0x14: ChangeLeadership(msg->leader_name); break; // 0x0049d93c
    case 3: HandlePositionChange((int)(msg)); break; // 0x0049da8d
    case 0xb: SetLootTypeResponse((char*)(msg)); break; // 0x0049dbc1
    case 0xc:
        {
            char bufc[0x200];
            build_token_string_PARAM((char*)(bufc), (int)(msg->parameter), msg->leader_name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(bufc, 0x111, 1); // 0x00537f99
        }
        break;
    case 0x16: HandleSetLootType((int)msg->parameter); break; // 0x0049dc48
    case 0x17: HandleAddLooter(msg->leader_name); break; // 0x0049dc80
    case 0x18: HandleRemoveLooter(msg->leader_name); break; // 0x0049dcc4
    case 0xd: RaidGroupLeaderChange((int)(msg)); break; // 0x0049dae6
    }
}
