#include "EQ_Requestor.h"
#include "Packets.h"   // guildInvite, message 0x4117 in; guildReply, 0x4118 out
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_Main.h"
#include "CDisplay.h"
#include "EQ_PC.h"
#include <string.h>  // strcpy, _stricmp (the real C runtime header)
extern int g_0x00798adc; // flag
#include "CConfirmationDialog.h"
// 0x004dbfc5 msg_invite_guild  (1207B MONSTER)
// Anchored on solved twin 0x004e493c msg_guild_war (is_new_ui / ConfirmDlg-vs-IReq split,
// 0x88 send packet, strcpy+send idiom). __cdecl, 3 args, only msg (arg3) used.

extern "C" {
    // the 8 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern unsigned char g_0x008092d8;   // is_new_ui (byte) (CEverQuest_data.cpp)

void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a; send_message(world, opcode, buf, size, flag)
extern "C++" char* __cdecl GetPlayerGuildName(short);   // 0x0054c7e1
void __cdecl token_string_to_client_PARAM(int, int, int, char*, ...);   // 0x004ef33d; token_string_to_client(int,int,int,char*, ...)  13 args
}




#include "StringTable.h"
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


extern "C" void __cdecl msg_invite_guild(int unused1, int unused2, guildInvite* msg)   // 0x004dbfc5; message 0x4117
{
    char promotionMessage[512];
    char inviteMessage[512];
    guildReply packet;
    int uiState;
    unsigned short pg;
    int zero = 0;

    if (g_bNewUI != zero) {
        if (g_pConfirmationDialog == (CConfirmationDialog*)zero)   // 0x0063d5d4
            return;
        uiState = g_pConfirmationDialog->Activated;   // 0x0063d5d4
    } else {
        if (g_pEQMain == (EQ_Main*)zero)
            return;
        uiState = g_pRequestor->Active;
    }

    if (_stricmp(g_pCharInfo->Name, msg->target) != 0)  // 0x005ca3d0
        return;

    char* inviterNamePtr = msg->source;
    strcpy(packet.target, inviterNamePtr);  // 0x005c63c0
    strcpy(packet.source, g_pCharInfo->Name);  // 0x005c63c0
    packet.guild = msg->guild;

    if (g_pCharInfo->GuildId != msg->guild && g_GuildInvites == 0) {   // 0x00798adc
        // BLOCK_076 -- not in this guild, auto-declined
        packet.status = 5;
        send_message((int)&g_world, OP_GuildInviteAccept, &packet, 0x88, 1);   // 0x0054e51a
        switch (msg->level) {
        case 0:
            token_string_to_client_PARAM(0, STR_YOU_HAVE_AUTOMATICALLY_DECLINED_S_INVITE_TO_JOIN_AS_A, 0x111, inviterNamePtr,   // 0x004ef33d
                GetPlayerGuildName(msg->guild), 0,0,0,0,0,0,0,0);   // 0x0054c7e1
            break;
        case 1:
            token_string_to_client_PARAM(0, STR_YOU_HAVE_AUTOMATICALLY_DECLINED_S_INVITE_TO_JOIN_AS_AN, 0x111, inviterNamePtr,   // 0x004ef33d
                GetPlayerGuildName(msg->guild), 0,0,0,0,0,0,0,0);   // 0x0054c7e1
            break;
        case 2:
            token_string_to_client_PARAM(0, STR_YOU_HAVE_AUTOMATICALLY_DECLINED_S_INVITE_TO_JOIN_AS_THE, 0x111, inviterNamePtr,   // 0x004ef33d
                GetPlayerGuildName(msg->guild), 0,0,0,0,0,0,0,0);   // 0x0054c7e1
            break;
        }
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_TO_ENABLE_GUILD_INVITES_TOGGLE_THE, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        return;
    }

    // BLOCK_138 -- same guild (or flag set)
    switch (msg->level) {
    case 0:
        build_token_string_PARAM((char*)(inviteMessage), (int)(STR_IS_INTERESTED_IN_HAVING_YOU_JOIN_AS_A), inviterNamePtr, (char*)(GetPlayerGuildName(msg->guild)), 0, 0, 0, 0, 0, 0, 0);   // 0x0054c7e1
        break;
    case 1:
        build_token_string_PARAM((char*)(inviteMessage), (int)(STR_IS_INTERESTED_IN_HAVING_YOU_JOIN_AS_AN), inviterNamePtr, (char*)(GetPlayerGuildName(msg->guild)), 0, 0, 0, 0, 0, 0, 0);   // 0x0054c7e1
        break;
    case 2:
        build_token_string_PARAM((char*)(inviteMessage), (int)(STR_IS_INTERESTED_IN_HAVING_YOU_JOIN_AS_THE), inviterNamePtr, (char*)(GetPlayerGuildName(msg->guild)), 0, 0, 0, 0, 0, 0, 0);   // 0x0054c7e1
        break;
    }

    EQ_PC* charInfo = g_pCharInfo;
    pg = charInfo->GuildId;
    if ((short)pg >= 0
        && pg != (unsigned short)msg->guild) {
        packet.status = 3;
    } else if (uiState != 0) {
        packet.status = 4;
    } else {
        // L208
        if (pg == 0xffff && msg->level >= 0 && msg->level <= 2) {
            if (g_bNewUI != 0) {
                g_pConfirmationDialog->GuildRank = (char)msg->level;   // 0x0063d5d4
                g_pConfirmationDialog->GuildId = msg->guild;   // 0x0063d5d4
                strcpy((char*)&g_pConfirmationDialog->RequesterName, inviterNamePtr);  // 0x0063d5d4; 0x005c63c0
                g_pConfirmationDialog->Activate(0, 0x2710, inviteMessage); // 0x0063d5d4; 0x00415a80
                return;
            } else {
                g_pRequestor->RequestType = 0;
                g_pRequestor->GuildRank = (char)msg->level;
                g_pRequestor->GuildId = msg->guild;
                strcpy(g_pRequestor->RequesterName, inviterNamePtr);  // 0x005c63c0
                g_pRequestor->Activate();
                g_pRequestor->ExpireTime = g_pDisplay->GameTimeMs + 0x2710;
                strcpy(g_pRequestor->Message, inviteMessage);  // 0x005c63c0
                goto end;
            }
        }
        // LAB_2fa
        if (pg != (unsigned short)msg->guild)
            return;
        int myRank = charInfo->GuildStatus;
        if (msg->level != myRank) {
            if (msg->level < myRank) {
                // demote
                if (msg->level == 0)
                    token_string_to_client_PARAM(0, STR_HAS_DEMOTED_YOU_TO_REGULAR_MEMBERSHIP, 0x111, inviterNamePtr, 0,0,0,0,0,0,0,0,0);   // 0x004ef33d
                packet.status = msg->level;
            } else {
                // promote
                switch (msg->level) {
                case 1:
                    build_token_string_PARAM((char*)(promotionMessage), (int)(STR_IS_INTERESTED_IN_PROMOTING_YOU_TO_GUILD_OFFICER), inviterNamePtr, 0, 0, 0, 0, 0, 0, 0, 0);
                    break;
                case 2:
                    build_token_string_PARAM((char*)(promotionMessage), (int)(STR_IS_INTERESTED_IN_PROMOTING_YOU_TO_GUILD_LEADER), inviterNamePtr, 0, 0, 0, 0, 0, 0, 0, 0);
                    break;
                }
                if (g_bNewUI != 0) {
                    g_pConfirmationDialog->GuildRank = (char)msg->level;   // 0x0063d5d4
                    g_pConfirmationDialog->GuildId = msg->guild;   // 0x0063d5d4
                    strcpy((char*)&g_pConfirmationDialog->RequesterName, inviterNamePtr);  // 0x0063d5d4; 0x005c63c0
                    g_pConfirmationDialog->Activate(0, 0x2710, promotionMessage); // 0x0063d5d4; 0x00415a80
                    return;
                } else {
                    g_pRequestor->RequestType = 0;
                    g_pRequestor->GuildRank = (char)msg->level;
                    g_pRequestor->GuildId = msg->guild;
                    strcpy(g_pRequestor->RequesterName, inviterNamePtr);  // 0x005c63c0
                    g_pRequestor->Activate();
                    g_pRequestor->ExpireTime = g_pDisplay->GameTimeMs + 0x2710;
                    strcpy(g_pRequestor->Message, promotionMessage);  // 0x005c63c0
                    goto end;
                }
            }
        } else {
            // equal
            packet.status = msg->level + 0xa;
        }
        send_message((int)&g_world, OP_GuildInviteAccept, &packet, 0x88, 1);   // 0x0054e51a
        return;
    }
    // LAB_1ca -- responseCode 3 or 4 path
    send_message((int)&g_world, OP_GuildInviteAccept, &packet, 0x88, 1);   // 0x0054e51a
    g_pEverQuest->dsp_chat(inviteMessage, 0x111, 1); // 0x00537f99
end:
    ;
}
