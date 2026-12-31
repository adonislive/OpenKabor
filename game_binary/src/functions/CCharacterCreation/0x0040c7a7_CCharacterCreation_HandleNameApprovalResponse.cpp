#include "CCharacterCreation.h"
// 0x0040c7a7 CCharacterCreation_HandleNameApprovalResponse

#include "CConfirmationDialog.h"


#include "StringTable.h"



// 0x0040c7a7 CCharacterCreation_HandleNameApprovalResponse
void CCharacterCreation::HandleNameApprovalResponse(int approvalStatus)   // 0x0040c7a7
{
    char* msg;
    switch (approvalStatus) {
    default:
        if (approvalStatus == -1) {
            msg = g_pStringTable->getString(STR_NAME_IS_NOT_VALID, 0); // 0x007f9490; 0x00550efe
        } else {
            msg = g_pStringTable->getString(STR_NAME_HAS_BEEN_REJECTED_PLEASE_CHOOSE, 0); // 0x007f9490; 0x00550efe
        }
        g_pConfirmationDialog->Activate(0x1d, 45000, msg); // 0x0063d5d4; 0x00415a80
        ActivateScreen(0); // 0x0040b6ae
        WaitingForNameApproval = 0;
        return;
    case 2:
        msg = g_pStringTable->getString(STR_YOU_CAN_ONLY_HAVE_ONE_CHARACTER, 0); // 0x007f9490; 0x00550efe
        g_pConfirmationDialog->Activate(0x1d, 45000, msg); // 0x0063d5d4; 0x00415a80
        break;
    case 3:
        msg = g_pStringTable->getString(STR_YOU_CAN_ONLY_HAVE_THREE_CHARACTERS, 0); // 0x007f9490; 0x00550efe
        g_pConfirmationDialog->Activate(0x1d, 45000, msg); // 0x0063d5d4; 0x00415a80
        break;
    case 1:
        FinalizeNewPCAndSendToWorld(); // 0x0040c966
        g_pConfirmationDialog->Deactivate();   // 0x0063d5d4
        break;
    }
    ReturnToCharSelect = 1;
}
