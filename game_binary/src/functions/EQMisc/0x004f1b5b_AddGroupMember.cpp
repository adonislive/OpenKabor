class EQ_PC;
#include <string.h>  // strcpy, _stricmp (the real C runtime header)
#include "EQ_PC.h"
// 0x004f1b5b AddGroupMember (PPC's AddGroupMember(EQ_PC*, char*); ours was ProcessMSG_WLDGROUP, Mac's and PPC's name for its caller 0x004f1ce2)



int AddGroupMember(EQ_PC* characterData, char* playerNameToAdd)   // 0x004f1b5b
{
    if (*playerNameToAdd != 0 && characterData != 0) {
        int i = 0;
        char* memberBase = characterData->GroupMemberName[0];
        for (; i < 6; i++, memberBase += 0x40) {
            if (_stricmp(playerNameToAdd, memberBase) == 0) return 0;  // 0x005ca3d0
        }

        if (characterData->numInParty() > 5) return 0; // 0x004d06f0

        i = 0;
        memberBase = characterData->GroupMemberName[0];
        for (; i < 6; i++, memberBase += 0x40) {
            if (*memberBase == 0) {
                strcpy(characterData->GroupMemberName[i], playerNameToAdd);  // 0x005c63c0
                return 1;
            }
        }
    }
    return 0;
}
