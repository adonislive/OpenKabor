extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "EQ_Main.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQPlayer.h"
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
#include <string.h>  // strcpy, strcmp (the real C runtime header)
// 0x005304e5 CEverQuest::doInvite
// Twin: CEverQuest::AcceptGroupInvite (0x0053069c)

extern "C" {
void __cdecl orderedStringExpansion(char*, const char*, char**, int, int);  // 0x004f7ea2; orderedStringExpansion
void __cdecl send_message(int, int, char*, int, int);  // 0x0054e51a
    // the 7 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern char g_0x0079140c[64];  // GroupLeader[0] (CEverQuest_data.cpp)
}


#include "StringTable.h"


#include "CEverQuest.h"


#pragma optimize("y", off)
#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // invite (message 0x4040 / 0x203E in), joinStatus (0x4041 out)
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
// inviteData is message 0x4040 / 0x203E (Packets.h's invite), read through the typed local inv. The parameter stays char*: a
// typed one needs a forward declaration in CEverQuest.h, which renumbers MainThread's and EventThread's $T labels that
// link_facts/scope_tables.txt pins (a reviewed edit, as ReportDeath's was).
void CEverQuest::doInvite(unsigned int msgKind, char* inviteData)   // 0x005304e5
{
    struct { char msgBuf[120]; joinStatus reply; } L;   // reply: message 0x4041, our answer to the invite
    char* args[3];
    int zero = 0;
    invite* inv = (invite*)inviteData;
    char* groupName = inv->party;
    char* playerName;

    if (strcmp(groupName, g_0x0062ffe0) != 0) {  // 0x005c6940; 0x0062ffe0
        playerName = inv->name;
        args[0] = playerName;
        args[1] = groupName;
        orderedStringExpansion(L.msgBuf,   // 0x004f7ea2
            g_pStringTable->getString(STR_INVITES_YOU_TO_JOIN, (bool*)(zero)), // 0x007f9490; 0x00550efe
            args, -1, zero);
    } else {
        playerName = inv->name;
        build_token_string_PARAM((char*)(L.msgBuf), (int)(STR_GROUP_INVITED), playerName, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    }
    dsp_chat(L.msgBuf);

    if (g_InvitePending != (char)zero   // 0x007f6afa
        || g_pSelf->IsInvited()) { // 0x0050c209
        L.reply.answer = 1;
    } else if (g_GroupLeader[0] != (char)zero) {
        L.reply.answer = 2;
    } else {
        CRaid* raid = &g_RaidInfo;
        if (raid->IsInvited()) { // 0x0049d26c
            L.reply.answer = 4;
        } else if (raid->IsInRaid() // 0x0049d260
                   && (!raid->IsRaidMember(playerName) || raid->IsRaidGroupLeader())) { // 0x0049e71f ; 0x0049d2a2
            L.reply.answer = 5;
        } else {
            // SUCCESS PATH
            char* okMsg = (char*)(int)g_pStringTable->getString(STR_TO_JOIN_THE_GROUP_CLICK_ON, (bool*)(zero)); // 0x007f9490; 0x00550efe
            dsp_chat(okMsg);
            g_InvitePending = 1;   // 0x007f6afa
            g_pSelf->SetInvited(1); // 0x0050c216
            if (g_pEQMain != (EQ_Main*)zero) {
                g_pEQMain->NeedsRedraw = 1;
            }
            strcpy(g_EverQuestinfo.InviterName, playerName);  // 0x005c63c0
            strcpy(g_EverQuestinfo.InviteParty, groupName);  // 0x005c63c0
            if (msgKind == 0x203e) {
                g_EverQuestinfo.InviteNewGroup = 1;   // 0x007f6f7c
            }
            return;
        }
    }
    // POPUP PATH
    strcpy(L.reply.target, playerName);  // 0x005c63c0
    strcpy(L.reply.name, g_pSelf->Name);  // 0x005c63c0
    send_message((int)&g_world, OP_GroupCancelInvite, (char*)&L.reply, sizeof(L.reply), 1);   // 0x0054e51a
}
#pragma optimize("y", on)
