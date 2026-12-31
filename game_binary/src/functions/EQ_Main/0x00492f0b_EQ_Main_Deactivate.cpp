#include "EQ_Requestor.h"
#include "EQ_TextIO.h"
#include "EQ_Book.h"
#include "EQ_ItemData.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Note.h"   // the book's note (+0x571c)
#include "EQ_PC.h"
// 0x00492f0b EQ_Main::Deactivate
// Recovered after the callgraph boundary split of EQ_Main::draw (0x0048a91a).
// Resets overlay/UI state and hides a set of windows.

extern "C" char g_0x0079856c;

#include "EQ_Main.h"

#include "CEverQuest.h"


void EQ_Main::Deactivate()   // 0x00492f0b
{
    if (g_pEQMain->CurrentScreen == 8) {
        g_0x0079856c = 1;
        g_pEverQuest->UpdateChatIndex(0); // 0x00536bae
    }

    MenuPage = 0;
    SelectedSpellbookSlot = -1;
    Unknown088 = 0;
    Meditating = 0;
    Active = 0;
    ShowCharacterDoll = 0;
    SocialEditOpen = 0;
    InspectActive = 0;
    EQPlayer** pb = &InspectTarget;   // through a pointer on purpose: InspectTarget = 0 directly gives 0 of 4 (measured)
    pb[0] = 0;
    TrackWin.Changed = 0;
    if (TrackWin.IsMoving == 0) {
        TrackSelectionOpen = 0;
    }
    LearningSpellId = -1;
    MemorizingSpellId = -1;
    Unknown6327E = 0;
    Unknown6327C = 0;
    PickingCombatSkill = 0;
    PickingAbilitySkill = 0;
    PickSlot = -1;

    if ((g_pCharInfo != 0) && (g_pCharInfo->Inventory[0] != 0)) {
        g_pDisplay->CursorHasItem = 1;
    } else {
        g_pDisplay->CursorHasItem = 0;
    }

    if ((g_pHSlider2 != 0) && (g_pHSlider2->Active != 0)) {
        g_pHSlider2->Deactivate();
    }

    if ((g_pHSlider != 0) && (g_pHSlider->Active != 0)) {
        g_pHSlider->Cancelled = 1;
        g_pHSlider->Deactivate();
    }

    if (g_pTextIO != 0) {
        if (g_pTextIO->InputActive != 0) {
            g_pTextIO->InputActive = 0;
        }
        g_pTextIO->Deactivate();
        g_pTextIO->Activate();
    }

    if (((g_pRequestor != 0) && (g_pRequestor->Active != 0)) &&
        (g_pRequestor->RequestType != 1)) {
        g_pRequestor->Deactivate(1);
    }

    if ((g_pBook != 0) && (g_pBook->Active != 0)) {
        g_pBook->Item->IsOpen = 0;
        g_pBook->Deactivate();
        g_pBook->Item = 0;
    }

    if ((g_pItemData != 0) && (g_pItemData->Active != 0)) {
        g_pItemData->Unknown09C = 0;
        g_pItemData->Deactivate();
        g_pTextIO->NeedsRedraw = 1;
    }
}
