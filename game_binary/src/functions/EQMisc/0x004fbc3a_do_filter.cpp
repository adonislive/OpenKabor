#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // _stricmp (the real C runtime header)
extern "C" int g_0x00798bf4;


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_filter
// 0x004fbc3a
void do_filter(EQPlayer* unused, char* commandString)
{
    char messageBuffer[64];
    char tokenStringBuffer[128];
    int enabled;
    int togVal;
    char* pStr;
    char* pStr2;

    if (_stricmp(g_pStringTable->getString(STR_BADWORD, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = ((kDisableBadWordFilter ^= 1) == 0);
        pStr = g_pStringTable->getString(STR_BAD_WORDS_FILTER, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_GUILDSAY_FILTER, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = (g_filter_guild_chat ^= 1);
        pStr = g_pStringTable->getString(STR_GUILD_SAY, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_SOCIAL, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = (g_filter_socials ^= 1);
        pStr = g_pStringTable->getString(STR_SOCIALS, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_GSAY_FILTER, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = (g_filter_group_chat ^= 1);
        pStr = g_pStringTable->getString(STR_GROUP_SAY, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_SHOUT, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = (g_filter_shouts ^= 1);
        pStr = g_pStringTable->getString(STR_SHOUTS, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_AUCTION_FILTER, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = (g_filter_auctions ^= 1);
        pStr = g_pStringTable->getString(STR_AUCTIONS, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_OOC_FILTER, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = (g_filter_oocs ^= 1);
        pStr = g_pStringTable->getString(STR_OOC_FILTER_NAME, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_MYMISSES, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = (g_filter_my_misses ^= 1);
        pStr = g_pStringTable->getString(STR_MY_MISSES, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_OTHERSMISSES, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = (g_filter_other_miss ^= 1);
        pStr = g_pStringTable->getString(STR_OTHERS_MISSES_FILTER, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_OTHERSHITS, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = (g_filter_other_hit ^= 1);
        pStr = g_pStringTable->getString(STR_OTHERS_HITS_FILTER, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_ATKMISSESME, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = (g_filter_atk_miss_me ^= 1);
        pStr = g_pStringTable->getString(STR_ATTACKER_MISSES_ME, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_PCSPELLS, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        g_filter_pcspells = g_filter_pcspells + 1;
        if (g_filter_pcspells > 2) {
            g_filter_pcspells = 0;
        }
        enabled = g_filter_pcspells;
        pStr2 = g_pStringTable->getString(STR_PC_SPELLS, 0); // 0x007f9490; 0x00550efe
        sprintf(messageBuffer, pStr2);  // 0x005c5f6c
        if (enabled == 0) { build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_FILTER_ALL), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0); g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); } // 0x00537f99
        else if (enabled == 1) { build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_FILTER_OFF), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0); g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); } // 0x00537f99
        else if (enabled == 2) { build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_GRP), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0); g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); } // 0x00537f99
    } else if (_stricmp(g_pStringTable->getString(STR_NPCSPELLS, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = ((g_filter_npcspells ^= 1) == 0);
        pStr = g_pStringTable->getString(STR_NPC_SPELLS, 0); // 0x007f9490; 0x00550efe
        goto toggleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_BARDSONGS, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        g_filter_bardsongs = g_filter_bardsongs + 1;
        if (g_filter_bardsongs > 3) {
            g_filter_bardsongs = 0;
        }
        enabled = g_filter_bardsongs;
        pStr2 = g_pStringTable->getString(STR_BARD_SONGS, 0); // 0x007f9490; 0x00550efe
        sprintf(messageBuffer, pStr2);  // 0x005c5f6c
        if (enabled == 0) {
j543:
            build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_FILTER_ALL), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); // 0x00537f99
            g_pEverQuest->send_update_filters(); // 0x00536c36
            g_pEverQuest->saveOptions(); // 0x0053698a
            g_pEverQuest->saveOptions2(); // 0x00536b25
            return;
        } else {
d14rest:
        if (enabled == 1) {
j546:
            build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_ME), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); // 0x00537f99
        } else if (enabled == 2) {
            build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_GRP), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); // 0x00537f99
        } else if (enabled == 3) { build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_FILTER_OFF), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0); g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); } // 0x00537f99
        else if (messageBuffer == tokenStringBuffer) goto togRest;
        }
    } else if (_stricmp(g_pStringTable->getString(STR_DMGSHIELD, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        enabled = ((g_filter_dmgshields ^= 1) == 0);
        pStr = g_pStringTable->getString(STR_DAMAGE_SHIELDS, 0); // 0x007f9490; 0x00550efe
toggleEmit:
        sprintf(messageBuffer, pStr);  // 0x005c5f6c
        if (enabled == 0) {
j544:
            build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_FILTER_OFF), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); // 0x00537f99
            g_pEverQuest->send_update_filters(); // 0x00536c36
            g_pEverQuest->saveOptions(); // 0x0053698a
            g_pEverQuest->saveOptions2(); // 0x00536b25
            return;
        } else {
togRest:
            if (enabled == 1) { build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_FILTER_ON), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0); g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); } // 0x00537f99
        }
    } else if (_stricmp(g_pStringTable->getString(STR_CRITSPELLS, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        g_filter_criticalspells = g_filter_criticalspells + 1;
        if (g_filter_criticalspells > 2) {
            g_filter_criticalspells = 0;
        }
        enabled = g_filter_criticalspells;
        pStr2 = g_pStringTable->getString(STR_CRITICAL_SPELLS, 0); // 0x007f9490; 0x00550efe
        goto cycleEmit;
    } else if (_stricmp(g_pStringTable->getString(STR_CRITMELEE, 0), commandString) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        g_filter_criticalmelee = g_filter_criticalmelee + 1;
        if (g_filter_criticalmelee > 2) {
            g_filter_criticalmelee = 0;
        }
        enabled = g_filter_criticalmelee;
        pStr2 = g_pStringTable->getString(STR_CRITICAL_MELEE, 0); // 0x007f9490; 0x00550efe
cycleEmit:
        sprintf(messageBuffer, pStr2);  // 0x005c5f6c
        if (enabled == 0) { build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_FILTER_ALL), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0); g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); } // 0x00537f99
        else if (enabled == 1) goto j546;
        else if (enabled == 2) {
            build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_FILTER_OFF), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); // 0x00537f99
            g_pEverQuest->send_update_filters(); // 0x00536c36
            g_pEverQuest->saveOptions(); // 0x0053698a
            g_pEverQuest->saveOptions2(); // 0x00536b25
            return;
        }
        else if (messageBuffer == tokenStringBuffer) goto d14rest;
    } else {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_USAGE_FILTER_NAME, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_TOGGLE_TEXT_FILTERS_ON_OR_OFF, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_NAME_CAN_BE_ONE_OF_THE, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_BADWORD_GUILDSAY_SOCIAL_GSAY_FOR_GROUP, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SHOUT_AUCTION_OOC_MYMISSES_OTHERSMISSES, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_OTHERSHITS_ATKMISSESME_PCSPELLS_NPCSPELLS, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_BARDSONGS_DMGSHIELD_CRITSPELLS_CRITMELEE, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->reqChannel(); // 0x0053874a
        return;
    }
    goto updates;
j547:
    build_token_string_PARAM((char*)(tokenStringBuffer), (int)(STR_FILTER_ON), (char*)(messageBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
    g_pEverQuest->dsp_chat(tokenStringBuffer, 0x111, 1); // 0x00537f99
updates:
    g_pEverQuest->send_update_filters(); // 0x00536c36
    g_pEverQuest->saveOptions(); // 0x0053698a
    g_pEverQuest->saveOptions2(); // 0x00536b25
}
#pragma optimize("", on)
