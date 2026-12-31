#include "EQ_Bag.h"
#include "EQ_Book.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "EqSoundManager.h"
#include "CDisplay.h"
#include "EQ_Note.h"   // the book's note (+0x571c)
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
extern int g_0x0063beb0; // oldScreenMode
extern int g_0x007cf250; // g_waterEffectsEnabled
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x00494ed4 EQ_Main_ProcessEscape  (monster, 1328B)

#include "EQ_Main.h"


#include "CEverQuest.h"


#include "StringTable.h"



int ExecuteCmd(int nCmd, int Down, int keyId);  // ExecuteCmd -- the definer's C++ declaration; 0x0054050c

#include "EQMisc.h"   // g_ScreenMode
void EQ_Main::ProcessEscape()   // 0x00494ed4
{
    InitializeOverlayProperties_t* z;
    EQ_Overlay* slider;
    EQ_Bag* uiElement;
    int* pe;
    int* pe2;
    unsigned char* pea1;
    char st;
    char uiState;

    if (g_WaitingForServerAck != 0)
        return;

    if (BankOpen != 0) {
        if (HouseBankOpen != 0) {
            g_pEqSoundManager->SetMusicSelection(3, 0); // 0x004d54c1
            ClearHouseBank(); // 0x00494e20
            return;
        }
        g_pEverQuest->LeaveBankMode(1); // 0x00528c88
        return;
    }

    if (MerchantOpen != 0 && g_pMerchant != 0) {
        ClearItems(); // 0x0047f0bb
        return;
    }

    if (LootOpen != 0 && g_pCorpse != 0) {
        ClearLoot(); // 0x0047f279
        return;
    }

    if (TradeOpen != 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_CANCEL_OR_COMPLETE_THE, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }

    if (TrackSelectionOpen != 0) {
        if (g_SkillInUse == SKILL_TRACKING)   // 0x007989e2
            g_SkillInUse = -1;   // 0x007989e2
        {
            int n = 1000;
            int i = 0;
            while (n != 0) {
                TrackList[i].Entity = 0;
                TrackList[i].Distance = -1.0f;
                TrackList[i].Index = -1;
                TrackList[i].Flags = 0;
                i++;
                --n;
            }
        }
    LAB_00494fad:
        Deactivate();
        CurrentScreen = 0;
        goto end_v1;
    }

    // ---- field_5f324 == 0 : huge block ----
    slider = g_pHSlider2;
    if (slider != 0 && slider->Active != 0)
        goto LAB_00494fe8;
    if (g_pHSlider->Active != 0) {
        g_pHSlider->Cancelled = 1;
        slider = g_pHSlider;
    LAB_00494fe8:
        slider->Deactivate();
        return;
    }
    if (g_pBook->Active != 0) {
        g_pBook->Item->IsOpen = 0;
        g_pBook->Deactivate();
        g_pBook->Item = 0;
        return;
    }
    if (g_pBag2->Active != 0) {
        (g_pBag2->Container)->isOpen = 0;
        g_pBag2->Deactivate();
        uiElement = g_pBag2;
        goto LAB_00495071;
    }
    if (g_pBag1->Active != 0) {
        (g_pBag1->Container)->isOpen = 0;
        g_pBag1->Deactivate();
        uiElement = g_pBag1;
    LAB_00495071:
        uiElement->Container = 0;
        return;
    }

    // ---- LAB_0049507c ----
    z = &AltAdvWin;   // z[1] is the next window, FacePickerWin; through a pointer on purpose: the direct fields give 0 of 4 (measured)
    AltAdvWin.Changed = 0;
    if (AltAdvWin.Visible == 0)
        goto AFTER_ZONE;
    if (((char)g_pCharInfo->Expansions & 4) != 0)
        goto ZONE_BODY;
    if (g_pCharInfo->IsGameMaster == 0)
        goto AFTER_ZONE;
ZONE_BODY:
    z->Visible = 0;
    z->Changed = 1;
    Deactivate();
    AltAdvWin.Changed = 1;
    z->X = 2000;
    z->Y = 2000;
    g_0x007cf250 = 1;
    Activate();
AFTER_ZONE:
    z[1].Changed = 0;
    if (z[1].Visible != 0)
        ExecuteCmd(0xd2, 1, 0);   // 0x0054050c

    st = CurrentScreen;
    switch (st) {
    default:
        return;
    case 0:
        uiState = MenuPage;
        if (uiState == 0)
            return;
    COMMON_TAIL:
        if (uiState == 1)
            goto UISTATE1_BODY;
        Deactivate();
        pea1 = &MenuSubPage; if (*pea1 != 0) {
            *pea1 = *pea1 - 1;
            goto end_v1b;
        }
        MenuPage = 1;
        goto end_v1;
    case 1:
        uiState = MenuPage;
        if (uiState != 0) {
            if (uiState == 1)
                goto UISTATE1_BODY;
            Deactivate();
            pea1 = &MenuSubPage; if (*pea1 != 0) {
                *pea1 = *pea1 - 1;
                goto end_v1b;
            }
            MenuPage = 1;
            goto end_v1;
        }
        pe = &PickingAbilitySkill;
    LAB_00495162:
        if (*pe == 0) {
            Deactivate();
            CurrentScreen = 0;
            goto end_v1;
        }
        *pe = 0;
    LAB_0049516c:
        Deactivate();
        goto end_v1;
    case 2:
        uiState = MenuPage;
        if (uiState != 0) {
            if (uiState == 1)
                goto UISTATE1_BODY;
            Deactivate();
            pea1 = &MenuSubPage; if (*pea1 != 0) {
                *pea1 = *pea1 - 1;
                goto end_v1b;
            }
            MenuPage = 1;
            goto end_v1;
        }
        if (PickingCombatSkill != 0) {
            Deactivate();
            PickingCombatSkill = 0;
        } else {
            Deactivate();
            CurrentScreen = 0;
        }
        goto end_v1;
    case 3:
        uiState = MenuPage;
        if (uiState != 0) {
            if (uiState == 1)
                goto UISTATE1_BODY;
            Deactivate();
            pea1 = &MenuSubPage; if (*pea1 != 0) {
                *pea1 = *pea1 - 1;
                goto end_v1b;
            }
            MenuPage = 1;
            goto end_v1;
        }
        pe = &SocialEditOpen;
        if (*pe == 0) {
            Deactivate();
            CurrentScreen = 0;
            goto end_v1;
        }
        *pe = 0;
        Deactivate();
        goto end_v1;
    case 4:
        if (DetailedInventoryOpen != 0) {
            DetailedInventoryOpen = 0;
            Unknown98B64[0] = 0;
            Unknown98B64[2] = 0;
            Unknown98B64[3] = 0;
            Unknown98B64[1] = 0;
            Deactivate();
            goto end_v1;
        }
        if (g_pBook->Active != 0)
            return;
        Deactivate();
        LastActionCode = -1;
        PressedAction = -1;
        ReleasedAction = -1;
        CurrentScreen = ReturnScreen;
        Activate();
        if (g_0x0063beb0 != 2)
            return;
        g_ScreenMode = 2;
        if (g_pEQMain != 0)
            g_pEQMain->NeedsRedraw = 1;
        goto LAB_004953c0;
    case 5:
        uiState = MenuPage;
        if (uiState != 0) {
            if (uiState == 1)
                goto UISTATE1_BODY;
            Deactivate();
            pea1 = &MenuSubPage; if (*pea1 != 0) {
                *pea1 = *pea1 - 1;
                goto end_v1b;
            }
            MenuPage = 1;
            goto end_v1;
        }
        goto LAB_004952c1;
    UISTATE1_BODY:
        if (g_0x0063beb0 == 2 && st != 5) {
            g_ScreenMode = 2;
            if (g_pEQMain != 0)
                g_pEQMain->NeedsRedraw = 1;
            g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
        }
        Deactivate();
        MenuPage = 0;
        Activate();
        g_pEverQuest->saveOptions(); // 0x0053698a
        return;
    end_v1:
        Activate();
        return;
    end_v1b:
        Activate();
        return;
    LAB_004952c1:
        if (LearningSpellId != -1) {
            LearningSpellId = -1;
            Unknown6327C = 0;
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ABORTED_SCRIBING_SPELL, 0), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        } else if (MemorizingSpellId != -1) {
            MemorizingSpellId = -1;
            Unknown6327E = 0;
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ABORTING_MEMORIZATION_OF_SPELL, 0), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            CursorObject = 0;
            g_pDisplay->CursorHasItem = 0;
        } else {
            SpellbookOpenTime = g_pDisplay->GameTimeMs;
        }
        return;
    case 6:
        g_pEverQuest->LeaveGuildMaster(); // 0x00528b99
        return;
    case 0xa:
    case 0xb:
        if (BoardRequestPending != 0)
            return;
        Deactivate();
        CurrentScreen = 9;
        goto end_v1;
    case 9:
    case 0xc:
        if (BoardRequestPending != 0)
            return;
        Deactivate();
        CurrentScreen = PreviousScreen;
        Activate();
        if (g_0x0063beb0 != 2)
            return;
        g_ScreenMode = 2;
    LAB_004953c0:
        g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
        return;
    }
}
