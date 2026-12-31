#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x006ec740; // pk_server_ptr (int)
// 0x0049dd01 CRaid_CreateInviteRaid
extern "C" unsigned char g_0x008092d8;   // g_bNewUI. Left on purpose (measured): the alias is in EQMisc.h, which does not compile
                                         // here: it declares extern "C" build_token_string_PARAM with 11 parameters, and this file declares it
                                         // variadic (the one-time exception above); two C-linkage declarations cannot differ
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" int  UTF8_stricmp(char*, char*);                                  // 0x00555d15; UTF8_stricmp
extern "C" int  compareStrings(char*, char*);                                  // 0x00404de7; compareStrings
extern "C" void send_message(int, int, char*, int, int);                     // 0x0054e51a; send_message
extern "C" char* build_token_string_PARAM(char*, int, char*, ...);   // 0x004ef2d8 -- variadic here, one-time exception: eqgame compiled this call against a variadic declaration (its cleanup is not merged with send_message's, unlike the 54 fixed-declaration call sites); this file must not include EQMisc.h, whose fixed declaration would conflict


#include "StringTable.h"

#include "CEverQuest.h"

#include "CRaid.h"
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
void CRaid::CreateInviteRaid()   // 0x0049dd01
{
    int zero = 0;  // EBX zero cache (22 uses)
    char msgBuf[512];      // [EBP-0x288]
    RaidGeneral_Struct packet;     // [EBP-0x88]; message 0x425F

    if (!g_0x008092d8) return;   // g_bNewUI
    if ((char)State & 2) return;

    if (IsInRaid() != 0 // 0x0049d260
        && UTF8_stricmp(LeaderName, g_pCharInfo->Name) != 0) {   // 0x00555d15
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_ONLY_THE_LEADER_OF_THE_RAID, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }

    if (g_pTarget == 0) {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_TO_INVITE_SOMEONE_TO_YOUR_RAID, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }
    if ((char)g_pTarget->Type != 0) {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_ONLY_PLAYER_CHARACTERS_CAN_BE_IN, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }
    if (g_pTarget == g_pSelf) {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_YOU_CANNOT_INVITE_YOURSELF_TO_THE, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }
    if (*(int*)&g_0x006ec740 == 4) {
        if (g_pSelf->NotOnSameDeity(g_pTarget, (EQ_Spell*)zero) != 0) { // 0x005097d2
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_YOU_CAN_ONLY_INVITE_THOSE_PLAYERS_ON_YOUR_DEITY_TEAM_RAID, (bool*)(zero))); // 0x007f9490; 0x00550efe
            return;
        }
    }

    if (FindPlayerIndex(g_pTarget->Name) != -1) { // 0x0049e6e2
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_THAT_PERSON_IS_ALREADY_IN_YOUR_RAID, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }

    if (MemberCount >= 0x48) {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_RAID_IS_FULL, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }

    {
        // g_GroupNames[0] .. [4] (0x007912B5, char[5][64]) walked by address, left on purpose: its alias is in EQMisc.h, which cannot be
        // included in this file (the label at g_bNewUI above), and the names start inside the group block's 4-byte container at 0x007912B0,
        // so no symbol of their own exists to declare here.
        char* slot = (char*)0x7912b5;
        while ((int)slot < 0x7913f5) {   // the end of g_GroupNames
            if (*slot != 0
                && compareStrings(g_pTarget->Name, slot) == 0) {   // 0x00404de7
                g_pEverQuest->dsp_chat( // 0x005380fd
                    g_pStringTable->getString(STR_THAT_PERSON_IS_ALREADY_IN_YOUR_PARTY, (bool*)(zero))); // 0x007f9490; 0x00550efe
                return;
            }
            slot += 0x40;
        }
    }

    strcpy(packet.player_name, g_pTarget->Name);  // 0x005c63c0
    strcpy(packet.leader_name, g_pSelf->Name);  // 0x005c63c0
    packet.action = 3;
    if (!((char)State & 1)) packet.action = zero;
    send_message((int)&g_world, OP_RaidInvite, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
    build_token_string_PARAM(msgBuf, STR_YOU_INVITE_TO_JOIN_YOUR_RAID, g_pTarget->Name,
                 zero,zero,zero,zero,zero,zero,zero,zero);
    g_pEverQuest->dsp_chat(msgBuf); // 0x005380fd
}
