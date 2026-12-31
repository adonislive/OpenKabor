#include "EQ_Bag.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4
extern "C" unsigned char g_0x007f64f8[];   // container of the data around 0x007f64f8
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
extern int g_0x00605438; // CurrentSocial
extern int g_0x0063beb0; // oldScreenMode
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x00495861 EQ_Main_doHotButton  (member fn, ECX=this=ESI, RET 8, zero=EBX, EDI=hotButtonIndex)
// reconstruction following decompile + assembly + twin 0x00495404

extern "C" int g_0x007d0258;   // g_characterStatusEffect
extern "C" char  g_0x007cd844;   // RangeAttackReady
#include "CEverQuest.h"
extern "C" char  g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" char  g_0x00798734;   // g_needsUIRefresh
extern "C" float g_0x005e577c;   // float compare const

#include "EQ_Main.h"
#include "CHotButtonWnd.h"   // HotButtonSlot (the hot-button slots)
extern "C" short  g_0x007d0264[4];   // DoAbilityList
extern "C" short  g_0x007d026c[6];   // customKeybindArray

// ---- free __cdecl callees ----
int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration; 0x0054050c
#include "EQMisc.h"


struct Overlay {   // on purpose: EQ_HSlider2's slot-2 call (Deactivate) kept returning a pointer, because the original reuses
                   // that call's EAX (o = o->ov2() below); EQ_HSlider2's own Deactivate returns nothing
    virtual void ov0();
    virtual void ov1();
    virtual Overlay* ov2();
    char pad0[0xc];
    int  m10;
};

static Overlay* getOv() { return (Overlay*)g_pHSlider2; }


#include "StringTable.h"






int IsPlaying();   // the definer's declaration (?IsPlaying@@YAHXZ, 0x00485184)
#include "EQ_Character.h"
#include "EQPMInfo.h"
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
void EQ_Main::doHotButton(short hotButtonIndex, int isLeftClick)   // 0x00495861
{
    int zero = 0;
    int negWeb;
    char uiMode;
    Overlay* ov;
    EQ_HSlider* hs1;

    EQPlayer* self = g_pSelf;
    if (self != 0 && (char)(self)->StandingState == 0x66)
        goto L_entryErr;


    {
        Overlay* o = (Overlay*)g_pHSlider2;
        if (o != 0 && o->m10 != 0)
            o = o->ov2();
        hs1 = (o == 0) ? g_pHSlider : g_pHSlider;   // on purpose the same both ways, as the original
    }

    negWeb = 1;
    if (hs1 != 0 && hs1->Active != 0) {
        hs1->Cancelled = negWeb;
        g_pHSlider->Deactivate();
    }

    if (g_WaitingForServerAck == zero) {
        uiMode = g_pEQMain->CurrentScreen;
        if (uiMode <= 3 || uiMode == 5)
            goto L_dispatch;
    }
    if (g_ScreenMode == 2
        && (uiMode = g_pEQMain->CurrentScreen) == 4
        && g_pEQMain->LootOpen == 0
        && g_pEQMain->TradeOpen == 0
        && g_pEQMain->MerchantOpen == 0
        && g_pEQMain->BankOpen == 0)
    {
L_dispatch:
    {
    int hbi = hotButtonIndex;
    char type = ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Type;   // 0x007f69f6; 0x007f6542

    if (type == 1) {
        int act = ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6542
        switch (act) {
        case 0:
            ExecuteCmd(8, negWeb, zero);   // 0x0054050c
            return;
        case 1:
            if (g_PrimaryAttackReady == zero) return;   // 0x007cd844
            g_PrimaryAttackReady = 0;   // 0x007cd844
            g_pSelf->DoAttack(0xb, 0, g_pTarget); // 0x0050a0f8
            return;
        }
        return;
    }

    negWeb = -1;
    char* abilityListPtr;
    if ((type == 2 &&
         (abilityListPtr = (char*)&g_DoAbilityList[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id],   // 0x007f69f6; 0x007f6542
          g_DoAbilityList[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id] != negWeb)) ||   // 0x007f69f6; 0x007f6542
        (type == 3 &&
         (abilityListPtr = (char*)&g_AbilityList[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id],   // 0x007f69f6; 0x007f6542
          type = ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Type,   // 0x007f69f6; 0x007f6542
          g_AbilityList[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id] != negWeb))) {   // 0x007f69f6; 0x007f6542
        g_pCharInfo->UseSkill(*abilityListPtr, g_pTarget); // 0x004bdf2f
        return;
    }

    if (type == 4) {
        if (g_CurrentSocial != negWeb) return;   // 0x00605438
        g_CurrentSocial = (int)((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id << 3;   // 0x007f69f6; 0x00605438; 0x007f6542
        return;
    }

    if (type == 5) {
        short equipmentSlot;
        if (isLeftClick == 1) {
        if (g_pDisplay->CursorMoneyType != 0) return;
        int* item0 = ((int*)g_pCharInfo->Inventory[0]);
        if (item0 == 0) {
        {
            EQ_Container* container = (EQ_Container*)(g_pCharInfo->Inventory[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id]);   // 0x007f69f6; 0x007f6542
            if (container == 0) return;
            if (IsStackable((EQ_Item*)(int)container) != 0) {   // 0x004f0bd4
                g_pHSlider2->Activate(
                    (&g_pCharInfo->Inventory[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id]), ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id);   // 0x007f69f6; 0x007f6542
                return;
            }
            container = (EQ_Container*)(g_pCharInfo->Inventory[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id]);   // 0x007f69f6; 0x007f6542
            if (container->Type == 1) {
                if (g_pBag1->Active == 0
                    || (char*)container != (char*)g_pBag1->Container) {
                    if (g_pBag2->Active == 0
                        || (char*)container != (char*)g_pBag2->Container)
                        goto L_95b1c;
                    container->isOpen = 0;
                    g_pBag2->Deactivate();
                    g_pBag2->Container = 0;
                } else {
                    container->isOpen = 0;
                    g_pBag1->Deactivate();
                    g_pBag1->Container = 0;
                }
            }
        }
L_95b1c:
            g_pDisplay->HandleMaterial( // 0x004a28b0
                g_pCharInfo,
                ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id,   // 0x007f69f6; 0x007f6542
                (EQ_Equipment*)g_pCharInfo->Inventory[0],
                (EQ_Equipment*)g_pCharInfo->Inventory[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id]);   // 0x007f69f6; 0x007f6542
            g_pEQMain->MoveItem( // 0x0047db86
                ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id, 0, 1, 1);   // 0x007f69f6; 0x007f6542
            equipmentSlot = ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6542
L_calls:
            g_pDisplay->DoItemSlot( // 0x004a9c8a
                g_pSelf, equipmentSlot);
            UpdateLight(g_pCharInfo);
L_95ba7:
            if (g_pCharInfo->Inventory[0] != 0) {
                g_pDisplay->CursorHasItem = 1;
                return;
            }
            goto L_zero;
        } else {
            if (CanItemEquipInSlot(g_pCharInfo, ((EQ_Item*)item0)->EquipableSlots, (short)(((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id), (EQ_Item*)((int)item0)) == 0) goto L_95ba7;   // 0x007f69f6; 0x007f6542
            if (((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id < 0x16   // 0x007f69f6; 0x007f6542
                && g_pCharInfo->can_use_item( // 0x004bb8e8
                       g_pCharInfo->Inventory[0]) == 0) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOUR_CLASS_DEITY_AND_OR_RACE_MAY_NOT_EQUIP_THAT_ITEM_EQMAIN, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                goto L_95ba7;
            }
        {
            EQ_Container* container = (EQ_Container*)(g_pCharInfo->Inventory[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id]);   // 0x007f69f6; 0x007f6542
            if (container != 0 && container->Type == 1) {
                if (g_pBag1->Active == 0
                    || (char*)container != (char*)g_pBag1->Container) {
                    if (g_pBag2->Active == 0
                        || (char*)container != (char*)g_pBag2->Container)
                        goto L_95cc2;
                    container->isOpen = 0;
                    g_pBag2->Deactivate();
                    g_pBag2->Container = 0;
                } else {
                    container->isOpen = 0;
                    g_pBag1->Deactivate();
                    g_pBag1->Container = 0;
                }
            }
        }
L_95cc2:
            g_pDisplay->HandleMaterial( // 0x004a28b0
                g_pCharInfo,
                ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id,   // 0x007f69f6; 0x007f6542
                (EQ_Equipment*)g_pCharInfo->Inventory[0],
                (EQ_Equipment*)g_pCharInfo->Inventory[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id]);   // 0x007f69f6; 0x007f6542
            g_pEQMain->MoveItem( // 0x0047db86
                0, ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id, 1, 1);   // 0x007f69f6; 0x007f6542
            equipmentSlot = ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6542
            if ((int)g_pCharInfo->Inventory[equipmentSlot] == zero) {
                g_pDisplay->DoItemSlot( // 0x004a9c8a
                    g_pSelf, equipmentSlot);
                UpdateLight(g_pCharInfo);
                if (g_pCharInfo->Inventory[0] != 0) {
                    g_pDisplay->CursorHasItem = 1;
                    return;
                }
                goto L_zero;
            }
            g_pDisplay->DoItemSlot( // 0x004a9c8a
                g_pSelf, equipmentSlot);
            UpdateLight(g_pCharInfo);
            if (g_pCharInfo->Inventory[0] != 0) {
                g_pDisplay->CursorHasItem = 1;
                return;
            }
            g_pDisplay->CursorHasItem = 0;
            return;
        }
L_zero:
        g_pDisplay->CursorHasItem = 0;
        return;
        }
        doHotButtonRightClick(hotButtonIndex); // 0x00495404
        return;
    }

    if (type == 6) {
        switch (((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id) {   // 0x007f69f6; 0x007f6542
        case 0:
            if (passed_solo == 0)
                g_pEverQuest->Who(g_0x0062ffe0); // 0x0052f614; 0x0062ffe0
            break;
        case 1:
            if (g_InvitePending != 0)   // 0x007f6afa
                g_pEverQuest->AcceptGroupInvite(); // 0x0053069c
            else
                g_pEverQuest->Invite(); // 0x005302c1
            break;
        case 2:
            g_pEverQuest->Disband(); // 0x00530829
            break;
        case 3:
            g_pEverQuest->Camp(); // 0x00530c7b
            break;
        case 4:
            g_pEverQuest->Sit(); // 0x00530bd1
            break;
        case 5:
            g_RunMode = g_RunMode ^ 1;   // 0x0079856d
            break;
        case 6:
            if (g_ScreenMode == 2) {
                g_0x0063beb0 = 2;
                g_ScreenMode = 1;
                g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
            }
            PreviousScreen = CurrentScreen;
            Deactivate();
            CurrentScreen = 0xc;
            Activate();
            break;
        case 7:
            goto L_case7;
        case 8:
            g_pDisplay->ToggleView(); // 0x004adc80
            break;
        case 9:
            if (CurrentScreen == 5) {
                SpellbookOpenTime = 0;
                g_pControlledPlayer->ChangeStance('d'); // 0x0050be3c
                if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
                    g_0x0063beb0 = 2;
                    g_ScreenMode = 1;
                    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                }
                Deactivate();
                CursorObject = 0;
                if (g_pCharInfo->Inventory[0] == 0)
                    g_pDisplay->CursorHasItem = 0;
                Meditating = 0;
                ReturnScreen = 0;
                MemorizingSpellId = negWeb;
                LearningSpellId = negWeb;
                CurrentScreen = 4;
                LastActionCode = negWeb;
                PressedAction = negWeb;
                ReleasedAction = negWeb;
                NeedsRedraw = 1;
            } else {
                if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
                    g_0x0063beb0 = 2;
                    g_ScreenMode = 1;
                    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                }
                Deactivate();
                char ev = CurrentScreen;
                CurrentScreen = 4;
                ReturnScreen = ev;
                LastActionCode = negWeb;
                PressedAction = negWeb;
                ReleasedAction = negWeb;
                ShowCharacterDoll = 1;
            }
L_95e40:
            Activate();
            break;
        case 10:
            ReturnScreen = CurrentScreen;
            if (g_ScreenMode == 2) {
                if (g_pControlledPlayer == 0 || g_pControlledPlayer->MovementSpeed <= g_0x005e577c) {
                    if ((char)g_pSelf->StandingState == 0x69) return;
                    g_0x0063beb0 = 2;
                    g_ScreenMode = 1;
                    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                    ExecuteCmd_sit();
                    return;
                }
                g_pEverQuest->dsp_chat( // 0x005380fd
                    g_pStringTable->getString(STR_YOU_MUST_BE_COMPLETELY_STOPPED_BEFORE, 0)); // 0x007f9490; 0x00550efe
                break;
            }
            SpellbookOpenTime = g_pDisplay->GameTimeMs;
            break;
        case 11:
            g_0x00798734 = g_0x00798734 ^ 1;
            break;
            if (0) {
        L_case7:
            if (uiMode >= 4) {
                g_pEverQuest->dsp_chat( // 0x005380fd
                    g_pStringTable->getString(STR_THE_OPTIONS_MENU_MAY_ONLY_BE, 0)); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (g_ScreenMode == 2) {
                g_0x0063beb0 = 2;
                g_ScreenMode = 1;
                g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
            }
            Deactivate();
            MenuPage = 1;
            goto L_95e40;
            }
        }
        return;
    }

    if (type != 7) return;
    {
    int act = ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6542
    if (SpellGemState[act] == 0
        && g_pSelf->ActorInfo->CastingSpellId == negWeb) {
        short ebuf = g_pCharInfo->MemorizedSpell[act];
        if (ebuf == (short)negWeb) return;
        if (CursorObject != 0) return;
        if (g_WaitingForServerAck != 0) return;
        if (g_WaitingForNPC != 0) return;
        char r = (g_pCharInfo->*(char (EQ_Character::*)(char, short, int, int))&EQ_Character::CastSpell)(   // 0x004c483b (re-typed: the caller's char / short / int arguments kept)
            *(char*)&((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id, ebuf, zero, negWeb);   // 0x007f69f6; 0x007f6542
        if (r == 0) return;
        int i = 0;
        int n = 8;
        do {
            if (SpellGemState[i] == 0) SpellGemState[i] = 1;
            SpellGemRecastReady[i] = 0;
            i += 1;
            n -= 1;
        } while (n != 0);
        return;
    }
    union { int (__cdecl* f)(); int (EQ_Main::*m)(); } u;   // 0x00485184: the definer's free function IsPlaying, called with this in ECX as before
    u.f = &::IsPlaying;   // 0x00485184
    if ((this->*u.m)() != 0) {
        g_pCharInfo->StopSpellCast2(0); // 0x004cb4e8
        return;
    }
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_SPELL_NOT_RECOVERED, 0), 0x108, 1); // 0x007f9490; 0x00550efe
    return;
    }
    }
    }

    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_YOU_CANT_USE_THAT_COMMAND_RIGHT, 0), 0x111, negWeb); // 0x007f9490; 0x00550efe
    return;

L_entryErr:
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_YOU_CANT_USE_THAT_COMMAND_RIGHT, 0), 0x111, 1); // 0x007f9490; 0x00550efe
    return;
L_end: ;
}
