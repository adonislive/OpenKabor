extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_PC.h"
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
#include <string.h>  // strcpy, _stricmp (the real C runtime header)
extern "C" {
    // each "extern" line below is defined in the named data file
#pragma bss_seg(".datz$007d0254")
extern "C" { int g_0x007d0254; }   // 0x007d0254 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798738")
extern "C" { int g_0x00798738; }   // 0x00798738 zero-fill: placed by its section name; g_CampingInProgress (EQMisc.h); EQMisc.h does not declare it: declared there, this file's code changes (measured)
#pragma bss_seg()
void __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a
void __cdecl orderedStringExpansion(char*, const char*, char**, int, int);   // 0x004f7ea2
}


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern "C" char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h)
#include "EQPMInfo.h"
#include "Packets.h"   // joinStatus 0x4041, doPlayer 0x4044 (out)
// 0x00530829 CEverQuest::Disband
void CEverQuest::Disband()   // 0x00530829
{
    char* removedPlayerName;
    struct {
        joinStatus status;      // message 0x4041: answer 3 to the pending invite
        char pad[3];            // the frame's 3 bytes after the 0x81-byte record
        char chatMessage[120];
        char leaveBytes[0x80];  // message 0x4044's target and source (the 0x80 bytes sent)
    } L;
    doPlayer& leave = *(doPlayer*)L.leaveBytes;   // message 0x4044: disband; doPlayer's found would lie past the frame block, and it is never written or sent
    int actorInfoPtr;
    int zero = 0;

    if (_stricmp(g_GroupLeader, g_pCharInfo->Name) == 0) {  // 0x005ca3d0
        actorInfoPtr = (int)&g_pSelf->ActorInfo;   // kept: reading g_pSelf->ActorInfo->GroupIndex directly here changes this function's bytes
        if ((*(EQPMInfo**)actorInfoPtr)->GroupIndex >= zero
            && g_GroupNames[(*(EQPMInfo**)actorInfoPtr)->GroupIndex][0] != zero) {
            strcpy(leave.target, g_GroupNames[g_pSelf->ActorInfo->GroupIndex]);  // 0x005c63c0
            strcpy(leave.source, g_GroupNames[g_pSelf->ActorInfo->GroupIndex]);  // 0x005c63c0
            send_message((int)&g_world, OP_GroupDisband, leave.target, 0x80, 1);   // 0x0054e51a
            removedPlayerName = g_GroupNames[g_pSelf->ActorInfo->GroupIndex];
            orderedStringExpansion(L.chatMessage, g_pStringTable->getString(STR_YOU_REMOVE_FROM_THE_PARTY, 0), &removedPlayerName, -1, 0); // 0x004f7ea2; 0x007f9490; 0x00550efe
            dsp_chat(L.chatMessage);
            g_pSelf->ActorInfo->GroupIndex |= -1;
            goto done;
        }
self_disband:
        strcpy(leave.target, g_pCharInfo->Name);  // 0x005c63c0
        strcpy(leave.source, g_pCharInfo->Name);  // 0x005c63c0
        send_message((int)&g_world, OP_GroupDisband, leave.target, 0x80, 1);   // 0x0054e51a
        goto done;
    }
    if (g_InvitePending == 0) {   // 0x007f6afa
        if (!g_pSelf->IsInvited()) { // 0x0050c209
            strcpy(leave.target, g_pCharInfo->Name);  // 0x005c63c0
            strcpy(leave.source, g_pCharInfo->Name);  // 0x005c63c0
            send_message((int)&g_world, OP_GroupDisband, leave.target, 0x80, 1);   // 0x0054e51a
            goto done;
        }
    }
    build_token_string_PARAM((char*)(L.chatMessage), (int)(STR_YOU_CANCEL_THE_INVITATION_TO_JOIN), g_EverQuestinfo.InviterName, 0, 0, 0, 0, 0, 0, 0, 0);   // 0x007f6f7d
    dsp_chat(L.chatMessage);
    strcpy(L.status.target, g_EverQuestinfo.InviterName);  // 0x005c63c0
    strcpy(L.status.name, g_pCharInfo->Name);  // 0x005c63c0
    L.status.answer = 3;
    send_message((int)&g_world, OP_GroupCancelInvite, (char*)&L.status, sizeof(L.status), 1);   // 0x0054e51a
    g_pSelf->SetInvited(0); // 0x0050c216
    g_InvitePending = 0;   // 0x007f6afa
    g_EverQuestinfo.InviterName[0] = 0;   // 0x007f6f7d
    g_EverQuestinfo.InviteParty[0] = 0;   // 0x007f6fbd
done:;
}
