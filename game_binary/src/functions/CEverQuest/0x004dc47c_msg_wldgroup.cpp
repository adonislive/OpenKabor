extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "EQ_Main.h"
#include "Packets.h"   // wldgroupMsg, groupList: message 0x2026
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
#include <string.h>  // _stricmp, strcpy (the real C runtime header)
#include "CRaid.h"
// 0x004dc47c msg_wldgroup  __cdecl(wldgroupMsg* msg)  dense switch 0..9

extern "C" {
    // each "extern" line below that names a data file is defined there
    extern char g_0x00798560;   // passed_solo (EQMisc.h)
    extern char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h; CEverQuest_data.cpp)

    struct wldgroupMsg;
    void  __cdecl ProcessMSG_WLDGROUP(EQ_PC* charInfo, wldgroupMsg* msg);   // 0x004f1ce2
    EQPlayer* __cdecl GetPlayerFromName(const char* name);                    // 0x005081db
    int   __cdecl UTF8_stricmp(const char*, const char*);      // 0x00555d15; UTF8_stricmp
    void  __cdecl orderedStringExpansion(char* buf, const char* tmpl, char** args, int len, int x);  // 0x004f7ea2; orderedStringExpansion
    void  __cdecl do_lfg(EQPlayer* self, char* p2);              // 0x004f9518

    void* __cdecl memset(void*, int, unsigned int);
}


#include "StringTable.h"
       // StringTable_getString
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPMInfo.h"

#pragma optimize("y", off)

extern "C" void __cdecl msg_wldgroup(wldgroupMsg* msg)   // 0x004dc47c; message 0x2026
{
    char buf[512] = {0};   // the one inline fill; no #pragma intrinsic(memset) here, since it would inline the real memset calls too
    unsigned int strId;

    if (passed_solo == 0) {
    if (passed_tutorial == 0) {
    if (msg != 0) {

    ProcessMSG_WLDGROUP(g_pCharInfo, msg);   // 0x004f1ce2

    switch (msg->cmd) {
    if (0) {
    L_case1:
        {
            char* myName = msg->member;
        if (UTF8_stricmp(myName, g_pCharInfo->Name) == 0) {   // 0x00555d15
            memset((void*)g_pCharInfo->GroupMember, 0, 0x18);  // 0x005c6810
            memset(g_pCharInfo->GroupMemberName, 0, 0x180);  // 0x005c6810
            memset(g_GroupIsValidList, 0, 0x19c);  // 0x005c6810; the whole group block, IsValidList .. LeaderName (EQMisc.h)
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_GROUP_REMOVED, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            break;
        }
    L_notme:
        {
            int idx;
            for (idx = 0; idx < 5; idx++) {
                if (UTF8_stricmp(myName, g_GroupNames[idx]) == 0) goto L_found;   // 0x00555d15
            }
            return;
        L_found:
            char* memberName = myName;
            g_GroupIsValidList[idx] = 0;
            memset(g_GroupNames[idx], 0, 0x40);  // 0x005c6810
            g_GroupMembers[idx] = 0;
            orderedStringExpansion(buf, g_pStringTable->getString(STR_HAS_LEFT_THE_GROUP, 0), // 0x004f7ea2; 0x007f9490; 0x00550efe
                         &memberName, -1, 0);
            g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
            int j = idx;
            if (idx < 4) {
                do {
                    strcpy(g_GroupNames[j], g_GroupNames[j + 1]);  // 0x005c63c0
                    g_GroupMembers[j] = g_GroupMembers[j + 1];
                    g_GroupIsValidList[j] = g_GroupIsValidList[j + 1];
                    j++;
                } while (j < 4);
            }
            g_GroupNames[4][0] = 0;   // 0x007913b5
            g_GroupMembers[4] = 0;   // 0x00791408
            g_GroupIsValidList[4] = 0;   // 0x007912b4
        }
        return;
        }
    }

    case 5:
    case 6:
        memset((void*)g_pCharInfo->GroupMember, 0, 0x18);  // 0x005c6810
        memset(g_pCharInfo->GroupMemberName, 0, 0x180);  // 0x005c6810
        memset(g_GroupIsValidList, 0, 0x19c);  // 0x005c6810; the whole group block, IsValidList .. LeaderName (EQMisc.h)
        g_pSelf->SetInvited(0); // 0x0050c216
        if (g_pEQMain != 0) {
            g_InvitePending = 0;   // 0x007f6afa
            g_pEQMain->NeedsRedraw = 1;
        }
        g_pSelf->ActorInfo->GroupIndex |= 0xffffffff;
        if (msg->cmd == 5) {
            strId = msg->strToken;
            if (strId == 0) return;
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(strId, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            break;
        }
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOUR_GROUP_HAS_BEEN_DISBANDED, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        break;

    case 0:
        {
            for (int i = 0; i < 5; i++) {
                if (g_GroupIsValidList[i] == 0) {
                    g_GroupIsValidList[i] = 1;
                    strcpy(g_GroupNames[i], msg->member);  // 0x005c63c0
                    g_GroupMembers[i] = GetPlayerFromName(g_GroupNames[i]);   // 0x005081db; 0x007912b5
                    build_token_string_PARAM(buf, (int)(STR_HAS_JOINED_THE_GROUP), g_GroupNames[i], 0, 0, 0, 0, 0, 0, 0, 0);   // 0x007912b5
                    g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
                    goto L_done;
                }
            }
        }
        break;

    case 1:
        goto L_case1;

    case 3:   // command 3 carries groupList's shape: member[0] the old name, member[1] the new one
        if (_stricmp(g_GroupLeader, g_pCharInfo->Name) == 0) {  // 0x005ca3d0
            strcpy(g_GroupLeader, ((groupList*)msg)->member[1]);  // 0x005c63c0
        } else {
            for (int member = 0; member < 5; member++) {
                if (UTF8_stricmp(msg->member, g_GroupNames[member]) == 0) {   // 0x00555d15
                    char* args[2];
                    args[0] = msg->member;
                    args[1] = ((groupList*)msg)->member[1];
                    strcpy(g_GroupNames[member], args[1]);  // 0x005c63c0
                    orderedStringExpansion(buf, g_pStringTable->getString(STR_A_MEMBER_OF_YOUR_GROUP_HAS, 0), // 0x004f7ea2; 0x007f9490; 0x00550efe
                                 args, -1, 0);
                    g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
                    if (_stricmp(g_GroupLeader, msg->member) == 0)  // 0x005ca3d0
                        strcpy(g_GroupLeader, ((groupList*)msg)->member[1]);  // 0x005c63c0
                }
            }
        }
        break;

    case 7:   // command 7 carries the whole list: groupList
        {
            int k = 0;
            char* src;
            do {
                src = ((groupList*)msg)->member[k];
                strcpy(g_GroupNames[k], src);  // 0x005c63c0
                if (g_GroupNames[k][0] != 0) {   // 0x007912b5
                    g_GroupIsValidList[k] = 1;
                    g_GroupMembers[k] = GetPlayerFromName(g_GroupNames[k]);   // 0x005081db; 0x007912b5
                } else {
                    g_GroupIsValidList[k] = 0;
                    g_GroupMembers[k] = 0;
                }
                k++;
            } while (k < 5);
            strcpy(g_GroupLeader, ((groupList*)msg)->leader);  // 0x005c63c0
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_HAVE_JOINED_THE_GROUP, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        }
        goto L_craid;

    case 8:
        strcpy(g_GroupLeader, msg->member);  // 0x005c63c0
        if (UTF8_stricmp(msg->member, g_pCharInfo->Name) == 0) {   // 0x00555d15
            build_token_string_PARAM(buf, (int)(STR_YOU_ARE_NOW_THE_LEADER_OF_YOUR), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        } else {
            build_token_string_PARAM(buf, (int)(STR_IS_NOW_THE_LEADER_OF_YOUR_GROUP), (char*)(g_GroupLeader), 0, 0, 0, 0, 0, 0, 0, 0);
        }
        g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
        break;

    case 9:
        strcpy(g_GroupLeader, msg->member);  // 0x005c63c0
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_HAVE_FORMED_THE_GROUP, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        do_lfg(g_pSelf, "off");   // 0x004f9518; 0x005fb3a0
        g_pSelf->SetInvited(0); // 0x0050c216
        g_InvitePending = 0;   // 0x007f6afa
        g_EverQuestinfo.InviterName[0] = 0;   // 0x007f6f7d
        g_EverQuestinfo.InviteParty[0] = 0;   // 0x007f6fbd
        goto L_craid;
    }
    }
    }
    }
    goto L_done;

L_done:
    return;

L_craid:
    g_RaidInfo.ResetFromDeath(); // 0x0049d277
}
