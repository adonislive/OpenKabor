
// 0x004f1c59 SetGroupMembers (PPC's SetGroupMembers(EQ_PC*, playersInGrp*), PPC's record being our groupList; ours was CopyGroupMemberNames(EQ_PC*, char*). The label and the file said copyWldGroupStrings)
#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_PC.h"
#include "Packets.h"   // groupList

extern "C" int __cdecl SetGroupMembers(EQ_PC* character, groupList* list)   // 0x004f1c59; character: the player's EQ_PC (ProcessMSG_WLDGROUP 0x004f1ce2 passes it); list: the message, command 7's whole list
{
    if (!character)
        return 0;

    int row = 0;
    int i = 5;
    do {
        strcpy(character->GroupMemberName[row], list->member[row]);
        row++;
    } while (--i);
    return 1;
}
