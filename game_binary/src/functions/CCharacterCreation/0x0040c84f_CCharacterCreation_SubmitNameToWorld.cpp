#include <string.h>  // strcpy (the real C runtime header)
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CConfirmationDialog.h"
#include "CCharacterCreation.h"
#include "CEditWnd.h"
// 0x0040c84f CCharacterCreation::SubmitNameToWorld

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "CDisplay.h"
class CEverQuest;

extern "C" int send_message(int world, int op, char* buf, int len, int rl);   // 0x0054e51a

#include "CXStr.h"


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // strncpy_terminated 0x004ef43b
#include "EQ_PC.h"



void CCharacterCreation::SubmitNameToWorld()   // 0x0040c84f
{
    if (NameInput == 0) {
        HandleNameApprovalResponse(-1); // 0x0040c7a7
        return;
    }
    strncpy_terminated(((EQ_PC*)(char*)NewPC)->Name, NameInput->GetWindowTextA().operator char*(), 0xf); // 0x004ef43b; 0x00577e80
    if (g_pEverQuest->IsValidName(((EQ_PC*)(char*)NewPC)->Name) == 0) { // 0x00538f1c
        HandleNameApprovalResponse(-1); // 0x0040c7a7
        return;
    }
    WaitingForNameApproval = g_pDisplay->GameTimeMs;
    char* msg = g_pStringTable->getString(STR_SUBMITTING_NAME_TO_SERVER_FOR_APPROVAL, 0); // 0x007f9490; 0x00550efe
    g_pConfirmationDialog->Activate(0x1d, 45000, msg); // 0x0063d5d4; 0x00415a80
    submit packet;   // message 0x408B: the name to approve, with race / class / deity
    strcpy(packet.name, ((EQ_PC*)(char*)NewPC)->Name);  // 0x005c63c0
    EQ_PC* pc = (EQ_PC*)(char*)NewPC;
    packet.race = (unsigned short)pc->Race;
    packet.cclass = pc->Class;
    packet.deity = (int)pc->Deity;
    send_message((int)&g_world, OP_ApproveName, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
}
