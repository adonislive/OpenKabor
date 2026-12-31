
// 0x004f1c8e RenameGroupMember (PPC's RenGroupMember is the same name cut short; ours stays. The label and the file said msg_wldgroup4)
#include <string.h>  // strcpy, _stricmp (the real C runtime header)
#include "EQ_PC.h"

extern "C" int __cdecl RenameGroupMember(EQ_PC* character, const char* sourceGroupName, const char* newGroupString) {   // 0x004f1c8e; character: the player's EQ_PC (ProcessMSG_WLDGROUP 0x004f1ce2 passes it)
    int updateSuccess = 0;
    if (*sourceGroupName == '\0')
        goto early_ret;
    if (character == 0) {
early_ret:
        return 0;
    }
    char (*currentGroupString)[0x40] = character->GroupMemberName;
    int remaining = 6;
    do {
        if (_stricmp(sourceGroupName, *currentGroupString) == 0) {  // 0x005ca3d0
            strcpy(*currentGroupString, newGroupString);  // 0x005c63c0
            updateSuccess = 1;
        }
        currentGroupString++;
        remaining--;
    } while (remaining != 0);
    return updateSuccess;
}
