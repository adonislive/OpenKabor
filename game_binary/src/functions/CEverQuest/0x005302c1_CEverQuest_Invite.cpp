#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
#include <string.h>  // strcpy, strcmp (the real C runtime header)
extern int g_0x006ec740; // best guess: pk_server_ptr
// 0x005302c1 CEverQuest::Invite
// LAYOUT FIX: the 0x2ff0 ("already in party") error block is reached from the FIRST
// loop's strcmp-match. The ORIGINAL places that cold block AFTER the second loop
// (0x3ca), keeping both loops clean+adjacent. My earlier tests put the error INSIDE
// the first loop (early source pos) so the compiler placed it BETWEEN the loops,
// splitting them -> first loop rotated, second loop peeled (+4). Per
// block placement follows source position, so move the
// error block AFTER the second loop in source via goto to match the original layout.
// (Send kept as ternary for now to isolate the layout fix.)

extern "C" {
    // the 8 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h, char[64])
    extern int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); CEverQuest_data.cpp
    extern char g_0x0062ffe0;   // EQ_Main_data.cpp
}

extern "C" int __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a
extern "C" void __cdecl orderedStringExpansion(char*, const char*, char**, int, int);   // 0x004f7ea2



#include "StringTable.h"


#pragma optimize("y", off)
#include "CEverQuest.h"
#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // invite, message 0x4040 / 0x203E out
void CEverQuest::Invite()   // 0x005302c1
{
    char* stringParams[2];
    struct {
        char messageBuffer[512];
        invite msg;   // message 0x4040 / 0x203E: invite the target into our group
    } L;

    int zero = 0;
    short partyIndex;
    short emptySlot;

    if (g_GroupLeader[0] != (char)zero) {
        if (strcmp(g_GroupLeader, g_pCharInfo->Name) != zero) {  // 0x005c6940
            dsp_chat(g_pStringTable->getString(STR_YOU_CANNOT_INVITE_SOMEONE_TO_JOIN, (bool*)(zero))); // 0x007f9490; 0x00550efe
            return;
        }
    }

    if (g_pTarget == (EQPlayer*)zero) {
        dsp_chat(g_pStringTable->getString(STR_YOU_MUST_TARGET_A_PLAYER_FIRST, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }
    if ((char)g_pTarget->Type != (char)zero) {
        dsp_chat(g_pStringTable->getString(STR_YOU_CAN_ONLY_GROUP_WITH_PLAYER, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }
    if (g_pTarget == g_pSelf) {
        dsp_chat(g_pStringTable->getString(STR_YOU_CANNOT_INVITE_YOURSELF, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }
    if (g_0x006ec740 == 4) {
        if (g_pSelf->NotOnSameDeity(g_pTarget, (EQ_Spell*)zero) != zero) { // 0x005097d2
            dsp_chat(g_pStringTable->getString(STR_YOU_CAN_ONLY_INVITE_THOSE_PLAYERS_ON_YOUR_DEITY_TEAM_GROUP, (bool*)(zero))); // 0x007f9490; 0x00550efe
            return;
        }
    }

    {
        CRaid* raid = &g_RaidInfo;
        if (raid->IsInRaid() != (char)zero) { // 0x0049d260
            if (raid->IsRaidGroupLeader() == (char)zero) { // 0x0049d2a2
                dsp_chat(g_pStringTable->getString(STR_YOU_CANNOT_CREATE_A_GROUP_SINCE, (bool*)(zero))); // 0x007f9490; 0x00550efe
                return;
            }
        }
    }

    partyIndex = 0;
    while (partyIndex < 5) {
        if (g_GroupNames[(int)partyIndex][0] != (char)zero) {   // 0x007912b5
            char* slot = g_GroupNames[(int)partyIndex];   // 0x007912b5
            if (strcmp(g_pTarget->Name, slot) == zero)  // 0x005c6940
                goto err_inparty;
        }
        partyIndex++;
    }

    emptySlot = 0;
    while (emptySlot < 5) {
        if (g_GroupNames[(int)emptySlot][0] == (char)zero)   // 0x007912b5
            goto found;
        emptySlot++;
    }
    goto notfound;

err_inparty:
    dsp_chat(g_pStringTable->getString(STR_THAT_PERSON_IS_ALREADY_IN_YOUR_PARTY, (bool*)(zero))); // 0x007f9490; 0x00550efe
    return;

found:
    if (emptySlot < (short)zero)
        goto notfound;

    strcpy(L.msg.target, g_pTarget->Name);  // 0x005c63c0
    strcpy(L.msg.name, g_pSelf->Name);  // 0x005c63c0
    strcpy(L.msg.party, &g_0x0062ffe0);  // 0x005c63c0
    L.msg.pkill = (char)g_pSelf->IsPlayerKill;
    if (g_GroupLeader[0] != (char)zero) {
        send_message((int)&g_world, OP_GroupInvite2, (char*)&L.msg, sizeof(L.msg), 1);   // 0x0054e51a
    } else {
        send_message((int)&g_world, OP_GroupInvite, (char*)&L.msg, sizeof(L.msg), 1);   // 0x0054e51a
    }
    if (strcmp(L.msg.party, &g_0x0062ffe0) == zero) {  // 0x005c6940
        build_token_string_PARAM((char*)(L.messageBuffer), (int)(STR_YOU_INVITE_TO_JOIN_YOUR_GROUP), g_pTarget->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    } else {
        stringParams[0] = g_pTarget->Name;
        stringParams[1] = L.msg.party;
        orderedStringExpansion(L.messageBuffer,   // 0x004f7ea2
            g_pStringTable->getString(STR_YOU_INVITE_TO_JOIN, (bool*)(zero)), // 0x007f9490; 0x00550efe
            stringParams, -1, zero);
    }
    dsp_chat(L.messageBuffer);
    return;

notfound:
    dsp_chat(g_pStringTable->getString(STR_YOUR_PARTY_IS_ALREADY_FULL_DISBAND, (bool*)(zero))); // 0x007f9490; 0x00550efe
}
#pragma optimize("y", on)
