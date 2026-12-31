#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4
extern "C" const float g_0x005e577c;   // 0.01f at 0x005e577c (data placement: eqgame reads this one; the literal is 0x005e6200)
extern "C" unsigned char g_0x007f67f8[];   // container of the data around 0x007f67f8
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
extern int g_0x00605438; // CurrentSocial
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
#include "COptionsWnd.h"
#include "CInventoryWnd.h"
#include "CPetInfoWnd.h"
#include "CHotButtonWnd.h"
#include "CSpellBookWnd.h"
#include "CCastSpellWnd.h"
// 0x004209bd CHotButtonWnd_DoHotButton

extern "C" {
#include "CEverQuest.h"
    extern char g_0x007cd844;   // RangeAttackReady (defined in EQ_Main_data.cpp)
    extern char g_0x00798560;   // passed_solo (EQMisc.h)
    extern char g_0x0062ffe0;   // EmptyStringValue (defined in EQ_Main_data.cpp)
    extern char g_0x00798734;   // g_needsUIRefresh (defined in EQ_Main_data.cpp)
#pragma bss_seg(".datz$0063d634")
extern "C" { COptionsWnd* g_0x0063d634; }   // 0x0063d634 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063d650")
extern "C" { CInventoryWnd* g_0x0063d650; }   // 0x0063d650 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063d648")
extern "C" { CCastSpellWnd* g_0x0063d648; }   // 0x0063d648 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063d5f0")
extern "C" { CPetInfoWnd* g_0x0063d5f0; }   // 0x0063d5f0 zero-fill: placed by its section name
#pragma bss_seg()
 extern short g_0x007d0264[4];   // g_DoAbilityList
 extern short g_0x007d026c[6];   // g_AbilityList (customKeybindArray)

}
int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration; 0x0054050c

#include "CDisplay.h"
#include "EQ_Character.h"
struct HotButton { char type; char _pad; short action; };




#include "StringTable.h"
#include "EQMisc.h"   // g_DoAbilityList





void CHotButtonWnd::DoHotButton(short buttonIndex, int isLeftClick)   // 0x004209bd
{
    short* abilityEntry;
    CHotButtonWnd* me = this;
    int zero = 0;
    EQPlayer* self = g_pSelf;

    if ((self != 0 && self->StandingState == 0x66) || g_WaitingForServerAck != zero) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_CANT_USE_THAT_COMMAND_RIGHT, (bool*)(zero)), // 0x007f9490; 0x00550efe
            0x111, 1);
    }
    else {
        HotButton* entry = &((HotButton*)g_HotButtonSlots)[(int)buttonIndex + (int)g_HotkeyPage * 10];   // 0x007f69f6; 0x007f6862
        char type = entry->type;

        if (type == 1) {
            switch (entry->action) {
            case 1:
                if (g_PrimaryAttackReady != zero) {   // 0x007cd844
                    g_PrimaryAttackReady = (char)zero;   // 0x007cd844
                    self->DoAttack(0xb, zero, g_pTarget); // 0x0050a0f8
                }
                break;
            case 0:
                ExecuteCmd(8, 1, zero);   // 0x0054050c
                break;
            }
        }
        else if (type == 2 && (abilityEntry = &g_DoAbilityList[entry->action], *abilityEntry != -1)) {
            g_pCharInfo->UseSkill((unsigned char)*abilityEntry, g_pTarget); // 0x004bdf2f
        }
        else if (type = entry->type, type == 3 && (abilityEntry = &g_AbilityList[entry->action], *abilityEntry != -1)) {
            g_pCharInfo->UseSkill((unsigned char)*abilityEntry, g_pTarget); // 0x004bdf2f
        }
        else if (type = entry->type, type == 4) {
            if (g_CurrentSocial == -1) {   // 0x00605438
                g_CurrentSocial = (int)entry->action << 3;   // 0x00605438
            }
        }
        else if (type == 5) {
            if (isLeftClick != 1) {
                me->DoHotButtonRightClick(buttonIndex); // 0x00420cc6
            }
        }
        else if (type == 6) {
            switch (entry->action) {
            case 0:
                if (passed_solo == zero) {
                    g_pEverQuest->Who(&g_0x0062ffe0); // 0x0052f614
                }
                break;
            case 1: {
                CEverQuest* eq = g_pEverQuest;
                if (g_InvitePending != zero) eq->AcceptGroupInvite(); // 0x0053069c
                else eq->Invite(); // 0x005302c1
                break;
            }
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
                g_RunMode ^= 1;   // 0x0079856d
                break;
            case 7:
                if (g_pOptionsWnd->Activated == zero) {   // 0x0063d634
                    g_pOptionsWnd->Activate(); // 0x0042b25f; g_pOptionsWnd 0x0063d634
                }
                break;
            case 8:
                g_pDisplay->ToggleView(); // 0x004adc80
                break;
            case 9:
                if (g_pInventoryWnd->Activated == zero) {   // 0x0063d650
                    g_pInventoryWnd->Activate(); // 0x004214aa; g_pInventoryWnd 0x0063d650
                }
                break;
            case 10: {
                CSpellBookWnd* sbw = g_pSpellBookWnd;   // 0x0063d64c
                if (sbw->Activated == zero) {
                    EQPlayer* ctrl = g_pControlledPlayer;
                    if (ctrl == 0 || ctrl->MovementSpeed <= g_0x005e577c) {
                        if (self->StandingState != 0x69) {
                            sbw->Activate();   // 0x0043441f
                        }
                    } else {
                        g_pEverQuest->dsp_chat( // 0x005380fd
                            g_pStringTable->getString(STR_YOU_MUST_BE_COMPLETELY_STOPPED_BEFORE, (bool*)(zero))); // 0x007f9490; 0x00550efe
                    }
                } else {
                    sbw->Deactivate();   // slot 34
                }
                break;
            }
            case 11:
                g_0x00798734 ^= 1;
                break;
            }
        }
        else if (type == 7) {
            g_pCastSpellWnd->HandleSpellLeftClick((int)entry->action); // 0x0040a4f5; g_pCastSpellWnd 0x0063d648
        }
        else if (type == 8) {
            int btn = (int)g_pPetInfoWnd->GetButton((int)entry->action); // 0x0042d134; g_pPetInfoWnd 0x0063d5f0
            if (btn != 0) {
                g_pPetInfoWnd->WndNotification((CXWnd*)btn, 1, (void*)zero);   // slot 33; g_pPetInfoWnd 0x0063d5f0
            }
        }
    }
}
