#include <stdio.h>  // sprintf (the real C runtime header)
#include "CConfirmationDialog.h"
#include "CCharacterCreation.h"
#include "CEditWnd.h"
// 0x0040b30a CCharacterCreation_DoNextButton

#include "CXStr.h"


#include "StringTable.h"



#include "CEverQuest.h"




void CCharacterCreation::DoNextButton()
{
    int zero = 0;
    if (CurrentScreen == zero) {
        if (AvailablePoints > zero) {
            char buf[0x200];
            sprintf(buf, "%s %s",  // 0x005c5f6c; 0x005fc4c4
                g_pStringTable->getString(STR_YOU_MUST_SPEND_ALL_OF_YOUR, (bool*)(zero)), // 0x007f9490; 0x00550efe
                g_pStringTable->getString(STR_ABILITY_POINTS_BEFORE_CONTINUING, (bool*)(zero))); // 0x007f9490; 0x00550efe
            g_pConfirmationDialog->Activate(0x1d, 5000, buf); // 0x0063d5d4; 0x00415a80
            return;
        }
        if (IsLackingExpansion(1, 1)) // 0x0040c42c
            return;
        char invalid = (g_pEverQuest->IsValidName( // 0x00538f1c
            NameInput->GetWindowTextA().operator char*()) == zero);
        if (invalid) {
            HandleNameApprovalResponse(-1); // 0x0040c7a7
            return;
        }
    }
    int next = CurrentScreen + 1;
    if (next >= 4)
        SubmitNameToWorld(); // 0x0040c84f
    else
        ActivateScreen(next); // 0x0040b6ae
}
