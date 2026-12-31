#include "EQPlayer.h"
#include "EQ_PC.h"
#include "Packets.h"   // chngAbility, message 0x41BF
// 0x004e1a0c msg_ability_change

#include "StringTable.h"
#include "CEverQuest.h"

extern "C" void __cdecl msg_ability_change(chngAbility* msg)   // 0x004e1a0c; message 0x41BF
{
    if ((short)msg->target == (short)g_pSelf->SpawnId) {
        if (msg->value <= 0) return;
        switch (msg->ability) {
            case 1: g_pCharInfo->BaseAGI = (short)msg->value; return;
            case 2: g_pCharInfo->BaseCHA = (short)msg->value; return;
            case 3: g_pCharInfo->BaseDEX = (short)msg->value; return;
            case 4: g_pCharInfo->BaseINT = (short)msg->value; return;
            case 5: g_pCharInfo->BaseSTA = (short)msg->value; return;
            case 6: g_pCharInfo->BaseSTR = (short)msg->value; return;
            case 7: g_pCharInfo->BaseWIS = (short)msg->value; return;
        }
    } else {
        if (msg->value < 0) {
            g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
                (int)g_pStringTable->getString((unsigned long)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(STR_ABILITY_CHANGE_OPERATION_FAILED_PLEASE_TRY)))))))))))), 0)), 0xf, 1);   // 0x007f9490; 0x00550efe
        } else {
            g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
                (int)g_pStringTable->getString(STR_ABILITY_CHANGE_OPERATION_SUCCESSFUL_TARGETS_ABILITY, 0)), 0xf, 1);   // 0x007f9490; 0x00550efe
        }
    }
}
