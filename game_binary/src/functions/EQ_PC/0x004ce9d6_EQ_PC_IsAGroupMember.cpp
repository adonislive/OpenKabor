
// 0x004ce9d6 EQ_PC_IsAGroupMember
#include <string.h>  // _stricmp (the real C runtime header)
#include "EQ_PC.h"
// Try: declare i before everything, use for loop
// 0x004ce9d6
int EQ_PC::IsAGroupMember(char* playerName) {
    int i;
    if(playerName < (char*)0x10) return 0;
    if(!*playerName) return 0;
    if(!_stricmp(playerName, Name)) return 1;  // 0x005ca3d0
    i = 0;
    char* grp = GroupMemberName[0];
    for(; i < 6; i++, grp += 0x40) {
        if(!_stricmp(playerName, grp)) return 1;  // 0x005ca3d0
    }
    return 0;
}
