#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // strcpy, strcmp, _stricmp (the real C runtime header)
// 0x004dc9be CheckForGroupChanges  __cdecl, EBP frame, EBX=zero cache

#include "EQ_Main.h"
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

extern "C" int   UTF8_stricmp(const char*, const char*);  // 0x00555d15; UTF8_stricmp
extern "C" void  do_lfg(EQPlayer*, char*);   // 0x004f9518
extern "C" EQPlayer* GetPlayerFromName(const char*);               // 0x005081db
extern "C" void  orderedStringExpansion(char*, const char*, char**, int, int);  // 0x004f7ea2; orderedStringExpansion


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern "C" char g_0x00791378[];   // 0x00791378 (the block; uses below at offsets into it)

// 0x004dc9be CheckForGroupChanges
extern "C" void CheckForGroupChanges()   // 0x004dc9be
{
    int memberIndex;
    char* groupLeader;
    char chatMessage[512];
    char oldGroupMembers[320];
    int partyOffset;
    int leadershipStatus;
    int isInDifferentGroup;
    int* hasGroupChanged;
    int* groupList;

    groupList = (int*)((char*)g_GroupMembers + (int)((char*)&partyOffset - (char*)&partyOffset));
    groupLeader = (char*)&g_GroupMembers[5];

    if (g_pEQMain != 0) {
        leadershipStatus = 0 + (int)((char*)&leadershipStatus - (char*)&leadershipStatus);
        isInDifferentGroup = 0;
        hasGroupChanged = 0;
        g_pEQMain->NeedsRedraw = 1;
    } else {
        leadershipStatus = 0 + (int)((char*)&leadershipStatus - (char*)&leadershipStatus);
        isInDifferentGroup = 0;
        hasGroupChanged = 0;
    }

    if (passed_solo == 0 && passed_tutorial == 0) {
        memberIndex = 0;
        do {
            EQ_PC* ci = g_pCharInfo;
            char* nm = ci->GroupMemberName[memberIndex];
            if (*nm != 0 && UTF8_stricmp(nm, ci->Name) != 0)   // 0x00555d15
                hasGroupChanged = (int*)1;
            memberIndex += 1;
        } while (memberIndex < 6);

        int groupMemberIndex;
        int* groupMemberPtr;
        groupMemberIndex = 0;
        groupMemberPtr = groupList;
        partyOffset = 0;
        do {
            char* src = g_GroupNames[0] + partyOffset;   // 0x007912b5
            strcpy(oldGroupMembers + partyOffset, src);  // 0x005c63c0
            if (oldGroupMembers[partyOffset] != 0 &&
                UTF8_stricmp(g_pCharInfo->Name,   // 0x00555d15
                             oldGroupMembers + partyOffset) != 0) {
                isInDifferentGroup = 1;
                partyOffset += 0x40;
            } else
                partyOffset += 0x40;
            g_GroupIsValidList[groupMemberIndex] = 0;
            int* gp = groupMemberPtr;
            groupMemberPtr += 1 + (int)((char*)&groupMemberPtr - (char*)&groupMemberPtr);
            *gp = 0;
            *src = 0;
            groupMemberIndex += 1 + (int)((char*)&groupMemberIndex - (char*)&groupMemberIndex);
        } while ((int)groupMemberPtr < (int)groupLeader);



        do {
            if (isInDifferentGroup == 0) {
                if (hasGroupChanged == 0)
                    return;
                goto AFTER_L17F;
            }
            if (groupLeader[0] != 0) {
                int i = 0;
                do {
                    int r = _stricmp(groupLeader, g_pCharInfo->GroupMemberName[i]);  // 0x005ca3d0
                    if (leadershipStatus != 0) {
                        if (r == 0)
                            leadershipStatus = 1;
                    } else {
                        if (r == 0)
                            leadershipStatus = 1;
                    }
                    i += 1;
                } while (i < 6);
                if (_stricmp(groupLeader, g_pCharInfo->Name) == 0)  // 0x005ca3d0
                    leadershipStatus = 2;
            }
            if (hasGroupChanged == 0 && leadershipStatus != 1) {
                if (leadershipStatus != 2) {
                    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GROUP_REMOVED, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                    groupLeader[0] = 0;
                } else {
                    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOUR_GROUP_HAS_BEEN_DISBANDED, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                    groupLeader[0] = 0;
                }
                break;
            }
            if (hasGroupChanged != 0) {
                hasGroupChanged = groupList;
                {
                    int idx = 0;
                    int mi = 0;
                    do {
                        EQ_PC* ci = g_pCharInfo;
                        char* nm = ci->GroupMemberName[mi];
                        if ((int)(g_GroupNames[idx]) != 0) {   // 0x007912b5
                            if (*nm == 0)
                                goto NEXT_MI;
                        } else {
                            if (*nm == 0)
                                goto NEXT_MI;
                        }
                        if (UTF8_stricmp(nm, ci->Name) != 0) {   // 0x00555d15
                            strcpy(g_GroupNames[idx], g_pCharInfo->GroupMemberName[mi]);  // 0x005c63c0
                            g_GroupIsValidList[idx] = 1;
                            EQPlayer* eid = GetPlayerFromName(g_GroupNames[idx]);   // 0x005081db; 0x007912b5
                            int* p = hasGroupChanged;
                            hasGroupChanged = hasGroupChanged + 1;
                            idx++;
                            *p = (int)eid;
                            if (idx >= 5)
                                break;
                        }
NEXT_MI:
                        mi += 1;
                    } while (mi < 6);

                    char* cur = g_GroupNames[0];   // 0x007912b5
                    int sameName;
                    do {
                        sameName = 0;
                        if (*cur != 0) {
                            char* old = oldGroupMembers;
                            int k;
                            for (k = 0; k < 5; k++) {
                                if (UTF8_stricmp(cur, old) == 0)   // 0x00555d15
                                    sameName = 1;
                                old += 0x40;
                            }
                            if (sameName == 0) {
                                build_token_string_PARAM((char*)(chatMessage), (int)(STR_HAS_JOINED_THE_GROUP), cur, 0, 0, 0, 0, 0, 0, 0, 0);
                                g_pEverQuest->dsp_chat(chatMessage, 0x111, 1); // 0x00537f99
                            }
                        }
                        cur += 0x40;
                    } while ((int)cur < (int)(g_0x00791378 + 125));   // the end of g_GroupNames, 0x007913f5, as the group block plus an offset (staged compare same, build 4 of 4); ended by name (g_GroupNames[5], g_GroupNames[0] + 5 * 0x40, or as an index loop) the function is 32 bytes longer, c2 no longer keeping zero in EBX (measured)

                    char* oldp = oldGroupMembers;
                    int remaining;
                    remaining = 5;
                    do {
                        int found = 0;
                        if (*oldp != 0) {
                            char* cp = g_GroupNames[0];   // 0x007912b5
                            do {
                                if (UTF8_stricmp(oldp, cp) == 0)   // 0x00555d15
                                    found = 1;
                                cp += 0x40;
                            } while ((int)cp < (int)g_GroupNames[5]);   // the end of g_GroupNames (0x007913f5)
                            if (found == 0) {
                                char* namePtr = oldp;
                                orderedStringExpansion(chatMessage, g_pStringTable->getString(STR_HAS_LEFT_THE_GROUP, 0), &namePtr, -1, found); // 0x004f7ea2; 0x007f9490; 0x00550efe
                                g_pEverQuest->dsp_chat(chatMessage, 0x111, 1); // 0x00537f99
                            }
                        }
                        oldp += 0x40;
                        remaining--;
                    } while (remaining != 0);
                }
                return;
            }
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GROUP_REMOVED, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            groupLeader[0] = 0;
        } while (0);

        if (hasGroupChanged == 0)
            return;
AFTER_L17F:
        if (groupLeader[0] == 0)
            strcpy(groupLeader, "PENDING");  // 0x005c63c0; 0x00609378
        int idx2;
        {
            int stringId = (strcmp(groupLeader, g_pCharInfo->Name) != 0) + 0x2ee3;  // 0x005c6940
            g_pEverQuest->dsp_chat(g_pStringTable->getString(stringId, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        }
        idx2 = 0;
        do_lfg(g_pSelf, "off");   // 0x004f9518; 0x005fb3a0
        hasGroupChanged = groupList;
        {
            int mi2;
            for (mi2 = 0; mi2 < 6; mi2 += 1) {
                EQ_PC* ci = g_pCharInfo;
                char* nm = ci->GroupMemberName[mi2];
                if ((int)(g_GroupNames[idx2]) != 0) {   // 0x007912b5
                    if (*nm == 0)
                        continue;
                } else {
                    if (*nm == 0)
                        continue;
                }
                if (UTF8_stricmp(nm, ci->Name) != 0) {   // 0x00555d15
                    strcpy(g_GroupNames[idx2], g_pCharInfo->GroupMemberName[mi2]);  // 0x005c63c0
                    g_GroupIsValidList[idx2] = 1;
                    EQPlayer* eid = GetPlayerFromName(g_GroupNames[idx2]);   // 0x005081db; 0x007912b5
                    int* p = hasGroupChanged;
                    hasGroupChanged = hasGroupChanged + 1;
                    idx2++;
                    *p = (int)eid;
                    if (idx2 >= 5)
                        return;
                }
            }
        }
    }
}
