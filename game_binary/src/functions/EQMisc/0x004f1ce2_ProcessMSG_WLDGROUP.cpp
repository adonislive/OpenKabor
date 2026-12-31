#include "EQ_PC.h"
#include "Packets.h"   // wldgroupMsg, groupList

// 0x004f1ce2 ProcessMSG_WLDGROUP (Mac's and PPC's ProcessMSG_WLDGROUP(EQ_PC*, wldgroupMsg*), their types too, which msg_wldgroup 0x004dc47c calls, as ours; ours was ProcessGroupMessage, and its C linkage stays. The label and the file said msg_wldgroup2)
#include <string.h>  // memset (the real C runtime header)
int AddGroupMember(EQ_PC* characterData, char* playerNameToAdd);   // definer's C++ declaration; 0x004f1b5b
extern "C" int __cdecl DelGroupMember(EQ_PC*, char*);           // 0x004f1bd2
extern "C" int __cdecl RenameGroupMember(EQ_PC*, char*, char*);    // 0x004f1c8e
extern "C" int __cdecl SetGroupMembers(EQ_PC*, groupList*);      // 0x004f1c59

extern "C" int __cdecl ProcessMSG_WLDGROUP(EQ_PC* character, wldgroupMsg* msg) {   // 0x004f1ce2; character: the player's EQ_PC (msg_wldgroup 0x004dc47c passes g_pCharInfo); msg: the message (command 3 reads it as a groupList: member[0], member[1])
    int result;
    if (character == 0)
        goto ret0;
    int type;
    type = msg->cmd;
    if (type == 0) {
        result = AddGroupMember(character, msg->member);   // 0x004f1b5b
    } else if (type == 1) {
        result = DelGroupMember(character, msg->member);   // 0x004f1bd2
    } else if (type == 3) {
        return RenameGroupMember(character, ((groupList*)msg)->member[0], ((groupList*)msg)->member[1]);   // 0x004f1c8e
    } else if (type == 7) {
        result = SetGroupMembers(character, (groupList*)msg);   // 0x004f1c59
    } else {
        if (type != 5) {
            if (type == 6) {
                memset(character->GroupMemberName, 0, sizeof(character->GroupMemberName));  // 0x005c6810
            } else if (type != 8 && type != 9) {
                goto ret0;
            }
        }
        return 1;
    }
    return result;
ret0:
    return 0;
}
