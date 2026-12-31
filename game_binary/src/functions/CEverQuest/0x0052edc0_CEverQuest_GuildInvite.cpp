#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
#include <string.h>  // strcpy, strlen, _stricmp (the real C runtime header)
extern int g_0x006ec740; // pk_server
// 0x0052edc0 CEverQuest::GuildInvite

extern "C" {
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (defined in CEverQuest_data.cpp)
}


#include "StringTable.h"


extern "C" EQPlayer* __cdecl GetPlayerFromName(const char*);  // 0x005081db
extern "C" int  send_message(int, int, char*, int, int);  // 0x0054e51a



#pragma optimize("y", off)
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // guildInvite, message 0x4117 out
void CEverQuest::GuildInvite(char* targetName, char* inviteOptions)   // 0x0052edc0
{
    char messageBuffer[128];
    guildInvite pkt;   // message 0x4117: invite this player into our guild
    int zero = 0;
    int player;
    EQ_PC* charInfo = g_pCharInfo;

    if (charInfo->GuildId == -1)
        { dsp_chat(   // 0x00537f99
            (char*)(int)g_pStringTable->getString(STR_GUILD_NOT_MEMBER, (bool*)(zero)), 0x111, 1); return; } // 0x007f9490; 0x00550efe
    if (charInfo->GuildStatus < 1)
        { dsp_chat(   // 0x00537f99
            (char*)(int)g_pStringTable->getString(STR_YOU_ARE_NOT_A_GUILD_OFFICER_OR_LEADER_AND_THEREFORE_CANNOT_INVITE, (bool*)(zero)), 0x111, 1); return; } // 0x007f9490; 0x00550efe

    if (*targetName != (char)zero
        && !(*targetName == 'o' && strlen(targetName) == 1)  // 0x005c69d0
        && *targetName != 'l')
    {
        // NAMED path (then = first source -> success tail survives in middle)
        if (_stricmp(g_pCharInfo->Name, targetName) == 0)  // 0x005ca3d0
            return;
        strcpy(pkt.source, g_pCharInfo->Name);  // 0x005c63c0
        strcpy(pkt.target, targetName);  // 0x005c63c0
        pkt.guild = g_pCharInfo->GuildId;
        pkt.level = zero;
        player = (int)GetPlayerFromName(pkt.target);   // 0x005081db
        if (player == zero)
            { dsp_chat(   // 0x00537f99
                (char*)(int)g_pStringTable->getString(STR_YOU_MAY_ONLY_INVITE_LIVING_PLAYER, (bool*)(zero)), 0x111, 1); return; } // 0x007f9490; 0x00550efe
        if ((char)((EQPlayer*)player)->Type != (char)zero && (char)((EQPlayer*)player)->IsGameMaster == (char)zero)
            { dsp_chat(   // 0x00537f99
                (char*)(int)g_pStringTable->getString(STR_YOU_MAY_ONLY_INVITE_LIVING_PLAYER, (bool*)(zero)), 0x111, 1); return; } // 0x007f9490; 0x00550efe
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_HAVE_INVITED_TO_BECOME_A), targetName, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        if (*inviteOptions == 'o' && strlen(inviteOptions) == 1) {  // 0x005c69d0
            if ((char)g_pCharInfo->GuildStatus != 2)
                { dsp_chat(   // 0x00537f99
                    (char*)(int)g_pStringTable->getString(STR_ONLY_THE_GUILD_LEADER_CAN_OFFER, (bool*)(zero)), 0x111, 1); return; } // 0x007f9490; 0x00550efe
            pkt.level = 1;
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_HAVE_INVITED_TO_BECOME_AN), targetName, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        }
        dsp_chat(messageBuffer, 0x111, 1);
        send_message((int)&g_world, OP_GuildInvite, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
    }
    else {
        // TARGET path (else = second source -> tail merges backward into named's)
        if (g_pTarget == (EQPlayer*)zero
            || (char)g_pTarget->Type != (char)zero
            || g_pTarget == g_pSelf)
            { dsp_chat(   // 0x00537f99
                (char*)(int)g_pStringTable->getString(STR_YOU_MUST_TARGET_A_PLAYER_TO_INVITE, (bool*)(zero)), 0x111, 1); return; } // 0x007f9490; 0x00550efe
        if (g_0x006ec740 == 4
            && g_pSelf->NotOnSameDeity(g_pTarget, (EQ_Spell*)zero) != 0) // 0x005097d2
            { dsp_chat(   // 0x005380fd
                (char*)(int)g_pStringTable->getString(STR_YOU_CAN_ONLY_INVITE_THOSE_PLAYERS_ON_YOUR_DEITY_TEAM_GUILD, (bool*)(zero))); return; } // 0x007f9490; 0x00550efe
        strcpy(pkt.source, g_pCharInfo->Name);  // 0x005c63c0
        strcpy(pkt.target, g_pTarget->Name);  // 0x005c63c0
        pkt.guild = g_pCharInfo->GuildId;
        pkt.level = zero;
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_HAVE_INVITED_TO_BECOME_A), g_pTarget->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        if (*targetName == 'o') {
            if ((char)g_pCharInfo->GuildStatus == 2) {
                pkt.level = 1;
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_HAVE_INVITED_TO_BECOME_AN), g_pTarget->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            }
            else
                { dsp_chat(   // 0x00537f99
                    (char*)(int)g_pStringTable->getString(STR_ONLY_THE_GUILD_LEADER_CAN_OFFER, (bool*)(zero)), 0x111, 1); return; } // 0x007f9490; 0x00550efe
        }
        dsp_chat(messageBuffer, 0x111, 1);
        send_message((int)&g_world, OP_GuildInvite, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
    }
}
#pragma optimize("y", on)
