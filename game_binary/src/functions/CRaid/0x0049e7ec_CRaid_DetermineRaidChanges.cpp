// 0x0049e7ec CRaid_DetermineRaidChanges
// Mac (__ZN5CRaid20DetermineRaidChangesEPc), PPC (DetermineRaidChanges__5CRaidFPc) and MMOBUGS's list (EQClasses.cpp:3320)
// name it. Ours was ProcessRaidMembershipChanges.
#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)
#include "StringTable.h"   // the constants this file now names
#include <string.h>  // strcpy, strlen, memset (the real C runtime header)
// UdpLibrary::UdpMisc::GetValue32 0x0049eb21 (UdpMisc.h)
extern "C" int UTF8_stricmp(char*, char*);                                     // 0x00555d15; UTF8_stricmp

#include "CEverQuest.h"

#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CRaid::DetermineRaidChanges(char* raidPacketData)   // 0x0049e7ec
{
    if (!((char)State & 4)) return;

    int zero = 0;  // EBX zero cache (29 uses)
    char nameProcessed[0x48];
    char joinedNames[0x48][0x40];           // [EBP-0x1490] block
    char newLeaderName[0x40];               // [EBP-0x90]
    char msgBuf[512];                       // [EBP-0x290]

    memset(nameProcessed, zero, 0x48);  // 0x005c6810

    unsigned char* p = (unsigned char*)raidPacketData + 4;   // label: message 0x4260, action 6 (InitializeRaid passes it on): after the 4-byte action comes a packed stream (strings, 32-bit values read with UdpMisc::GetValue32, then the members), so a moving pointer reads it; no fixed record (Server's raid records have none for it)
    p += strlen((char*)p) + 5;  // 0x005c69d0
    int numJoining = (int)UdpLibrary::UdpMisc::GetValue32(p);
    p += 4;

    if (numJoining > 0) {
        char (*slot)[0x40] = joinedNames;
        int n = numJoining;
        do {
            p += 4;
            strcpy(*slot, (char*)p);  // 0x005c63c0
            p += strlen((char*)p) + 5;  // 0x005c69d0
            slot++;
        } while (--n);
    }

    p += 4;
    int numLeaving = (int)UdpLibrary::UdpMisc::GetValue32(p);
    p += 4;
    if (numLeaving > 0) {
        int n = numLeaving;
        do {
            p += strlen((char*)p) + 1;  // 0x005c69d0
        } while (--n);
    }

    strcpy(newLeaderName, (char*)p);  // 0x005c63c0

    if (UTF8_stricmp(LeaderName, newLeaderName) != 0) {   // 0x00555d15
        build_token_string_PARAM((char*)(msgBuf), (int)(STR_IS_NOW_THE_LEADER_OF_YOUR_RAID), (char*)(LeaderName), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        g_pEverQuest->dsp_chat(msgBuf, 0x111, 1); // 0x00537f99
    }

    if (numJoining > 0) {
        char (*slot)[0x40] = joinedNames;
        int n = numJoining;
        do {
            int idx = FindPlayerIndex(*slot); // 0x0049e6e2
            if (idx == -1) {
                build_token_string_PARAM((char*)(msgBuf), (int)(STR_JOINED_THE_RAID), (char*)(*slot), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
                g_pEverQuest->dsp_chat(msgBuf, 0x111, 1); // 0x00537f99
            } else {
                nameProcessed[idx] = 1;
            }
            slot++;
        } while (--n);
    }

    for (int i = 0; i < 0x48; i++) {
        if (MemberPresent[i] == 1 && nameProcessed[i] == 0) {
            build_token_string_PARAM((char*)(msgBuf), (int)(STR_HAS_LEFT_THE_RAID), Members[i].Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            g_pEverQuest->dsp_chat(msgBuf, 0x111, 1); // 0x00537f99
        }
    }
}
