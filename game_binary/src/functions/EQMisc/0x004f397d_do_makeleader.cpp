#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
#include <string.h>  // strcpy (the real C runtime header)
extern "C" char g_0x0079140c[64];
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" int __cdecl UTF8_stricmp(char*, char*);   // 0x00555d15
extern "C" void __cdecl orderedStringExpansion(char*, const char*, char**, int, int);   // 0x004f7ea2
extern "C" void __cdecl send_message(void*, int, char*, int, int);   // 0x0054e51a
extern "C" char* __cdecl EQUtil_FormatCharacterName(char*, char*, int);   // 0x00522341
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_GroupLeader
#include "Packets.h"   // wldgroupMsg: message 0x2026

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_makeleader
// 0x004f397d
void do_makeleader(EQPlayer* unused, char* targetName)
{
    struct {
        char errorMessage[512];
        wldgroupMsg packet;   // message 0x2026, command 8 (make leader): name = this player, member = the new leader
        char formattedName[64];
    } L;
    char* inputName;

    L.errorMessage[0] = '\0';
    memset(L.errorMessage + 1, 0, sizeof(L.errorMessage) - 1);

    if (g_GroupLeader[0] == '\0') return;
    if (UTF8_stricmp(g_GroupLeader, g_pCharInfo->Name) != 0) return;   // 0x00555d15

    strcpy(L.packet.name, g_pCharInfo->Name);  // 0x005c63c0
    inputName = targetName;
    L.packet.cmd = 8;

    while (1) {
        if (*inputName != '\0' || g_pTarget == 0) goto else_arm;
        {
            for (int member = 0; member < 5; member++) {
                char* tn = g_pTarget->Name;
                if (UTF8_stricmp(tn, g_GroupNames[member]) == 0)   // 0x00555d15
                    goto found_then;
            }
            {
                char* leaderName = g_pTarget->Name;
                orderedStringExpansion(L.errorMessage,   // 0x004f7ea2
                             g_pStringTable->getString(STR_IS_NOT_IN_YOUR_GROUP, 0), // 0x007f9490; 0x00550efe
                             &leaderName, -1, 0);
                g_pEverQuest->dsp_chat(L.errorMessage, 0x111, 1); // 0x00537f99
                goto done;
            }
        }

found_then:
        strcpy(L.packet.member, g_pTarget->Name);  // 0x005c63c0
        break;

else_arm:
        {
            // eqgame compares six rows here (to 0x00791435), one more than g_GroupNames has: the sixth compare reads on past the names,
            // into the padding, g_GroupMembers and the start of g_GroupLeader. Kept as eqgame has it (the count is the code's).
            for (int member = 0; member < 6; member++) {
                if (UTF8_stricmp(inputName, g_GroupNames[member]) == 0)   // 0x00555d15
                    goto found_else;
            }
            {
                char* memberName = inputName;
                orderedStringExpansion(L.errorMessage,   // 0x004f7ea2
                             g_pStringTable->getString(STR_IS_NOT_IN_YOUR_GROUP, 0), // 0x007f9490; 0x00550efe
                             &memberName, -1, 0);
                g_pEverQuest->dsp_chat(L.errorMessage, 0x111, 1); // 0x00537f99
                goto done;
            }
        }

found_else:
        L.formattedName[0] = '\0';
        memset(L.formattedName + 1, 0, sizeof(L.formattedName) - 1);
        EQUtil_FormatCharacterName(inputName, L.formattedName, 64);   // 0x00522341
        strcpy(L.packet.member, L.formattedName);  // 0x005c63c0
        goto send_lbl;
    }

send_lbl:
    send_message(&g_world, OP_GroupUpdate, (char*)&L.packet, sizeof(L.packet), 1);   // 0x0054e51a
done:
    ;
}
#pragma optimize("", on)
