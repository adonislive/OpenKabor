#include "CConfirmationDialog.h"

// 0x004162b8 CConfirmationDialog_SetNameApprovalData
// thiscall, 5 stack args, RET 0x14
// Copies strings, sets two ints, copies another string
// ============================================================

#include <string.h>  // strcpy (the real C runtime header)

void CConfirmationDialog::SetNameApprovalData(const char* name1, const char* name2, int val1, int val2, const char* name3)   // 0x004162b8
{
    strcpy(AnswerPacket.handle, name1);  // 0x005c63c0
    strcpy(AnswerPacket.name, name2);  // 0x005c63c0
    AnswerPacket.race = val1;
    AnswerPacket.cclass = val2;
    strcpy(AnswerPacket.sysop, name3);  // 0x005c63c0
}
