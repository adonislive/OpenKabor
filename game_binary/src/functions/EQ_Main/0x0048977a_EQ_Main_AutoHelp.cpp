#include "EQ_Spell.h"
#include "SpellManager.h"
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
// 0x0048977a EQ_Main_AutoHelp  (thiscall member, no params)

#include <string.h>  // strcpy, strcmp (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQ_Main.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
struct POINT { int x; int y; };

extern int g_0x00798ad4;  // shadowsEnabled
extern "C" short g_0x00798580;   // mouse_client_x
extern "C" char  g_0x0079140c[64];   // g_GroupLeader (EQMisc.h, char[64])

#include "EQ_Button.h"
#include "EQMisc.h"   // g_GroupLeader

extern "C" __declspec(dllimport) int __stdcall PtInRect(void*, POINT);   // 0x005e32a8 PtInRect
extern "C" bool  IsValidSpellIndex(int);                       // 0x004d79ea; IsValidSpellIndex

// help-text string constants
extern "C" char g_0x005fc66c;  // sprintf format





































void EQ_Main::AutoHelp()   // 0x0048977a
{
    short hoveredElementId = -1;
    ShowAltPopupNames(); // 0x004893f9
    if (g_0x00798ad4 == 0)
        return;
    if (HelpHoverFrames < 3)
        return;
    POINT pt;
    pt.x = (int)mouse_client_x;   // 0x00798580
    char helpText[128];
    helpText[0] = '\0';
    pt.y = (int)mouse_client_y;   // 0x00798582
    if (g_pEQMain->Active == 0)
        return;
    int elementId;
    EQ_Button* button;
    for (button = Buttons; button != 0; button = button->Next) {
        if (PtInRect((void*)button->Rect, pt)) { // 0x005e32a8
            hoveredElementId = button->Id;
            break;
        }
    }
    HoveredElementId = hoveredElementId;
    if (hoveredElementId == -1)
        return;

    char currentUIMode = CurrentScreen;
    if (currentUIMode <= 3) {
        // ---- modes 0..3 ----
        if (TrackSelectionOpen != 0) {
            int v = (int)hoveredElementId;
            if (v != 0x50) {
                if (v != 0x51) {
                    if (v <= 0x51) goto S_98b7c;
                    if (v > 0x65) goto S_98b7c;
                    strcpy(helpText, "Available tracking target.  Left click to select.");  // 0x005c63c0; 0x00601fac
                    goto S_98b7c;
                }
                strcpy(helpText, "Exit tracking selection.");  // 0x005c63c0; 0x00601f90
                goto S_98b7c;
            }
            strcpy(helpText, "Track currently selected target.");  // 0x005c63c0; 0x00601f6c
        }
    S_98b7c:
        if (MenuPage != 0)
            return;
        int currentElement;
        elementId = (int)hoveredElementId;
        switch (elementId) {
        case 0xdc: strcpy(helpText, "Help menu"); break;  // 0x005c63c0; 0x00601f60
        case 0xdd: strcpy(helpText, "Options menu"); break;  // 0x005c63c0; 0x00601f50
        case 0xde: strcpy(helpText, "Goto character screen"); break;  // 0x005c63c0; 0x00601f38
        case 0xdf: strcpy(helpText, "Goto spellbook"); break;  // 0x005c63c0; 0x00601f28
        case 0xe0: strcpy(helpText, "Toggle camera view"); break;  // 0x005c63c0; 0x00601f14
        case 0xc8: case 0xc9: case 0xca: case 0xcb: case 0xcc:
        case 0xcd: case 0xce: case 0xcf: case 0xd0: case 0xd1:
            strcpy(helpText, "User defined HotButton slot");  // 0x005c63c0; 0x00601ef8
            break;
        case 0xd4: case 0xd5: case 0xd6: case 0xd7:
        case 0xd8: case 0xd9: case 0xda: case 0xdb: {
            short spellId = g_pCharInfo->SpellBook[300 + elementId];
            if (spellId == -1) {
                strcpy(helpText, "Memorized spell slot");  // 0x005c63c0; 0x00601ee0
                break;
            }
            currentElement = spellId;
            if (IsValidSpellIndex(currentElement)) {   // 0x004d79ea
                EQ_Spell* spell;
                if (currentElement < 0 || currentElement >= 0xfa0)
                    spell = g_pSpellManager->DefaultSpell;
                else
                    spell = g_pSpellManager->Spells[currentElement];
                if (spell != 0) {
                    sprintf(helpText, &g_0x005fc66c, (int)spell->Name);  // 0x005c5f6c
                    goto L_caseD_19;
                }
            }
            strcpy(helpText, "Empty Memorized spell slot");  // 0x005c63c0; 0x00601ec4
            break;
        }
        case 0xd2: case 0xd3:
            strcpy(helpText, "Toggle HotButton menu");  // 0x005c63c0; 0x00601eac
            break;
        }
    L_caseD_19:
        if (PickingAbilitySkill != 0 || PickingCombatSkill != 0) {
            if (hoveredElementId >= 0x145 && hoveredElementId <= 0x162)
                strcpy(helpText, "Left click to select a skill for the chosen slot");  // 0x005c63c0; 0x00601e78
            if (hoveredElementId == 0x163)
                strcpy(helpText, "Exit skill selection");  // 0x005c63c0; 0x00601e60
        }
        if (elementId <= 0xe4) {
            if (elementId != 0xe4) {
                switch (elementId) {
                case 0xde: strcpy(helpText, "Target player display"); break;  // 0x005c63c0; 0x00601e04
                case 0xe1: strcpy(helpText, "Toggle display of effects on my character"); break;  // 0x005c63c0; 0x00601e1c
                case 0xe3:
                    if ((unsigned char)CurrentScreen == 1)
                        strcpy(helpText, "Goto combat sub-menu");  // 0x005c63c0; 0x00601dec
                    else
                        strcpy(helpText, "Goto abilities sub-menu");  // 0x005c63c0; 0x00601e48
                    break;
                }
            }
            else {
                unsigned char m = (unsigned char)CurrentScreen;
                if (m == 0 || m == 3)
                    strcpy(helpText, "Goto combat sub-menu");  // 0x005c63c0; 0x00601dec
                else
                    strcpy(helpText, "Goto main sub-menu");  // 0x005c63c0; 0x00601da4
            }
        }
        else {
            if (elementId != 0xe5) {
                if (elementId != 0xfc) {
                    if (elementId <= 0xfd) goto L_a31;
                    if (elementId > 0x102) goto L_a31;
                    strcpy(helpText, "Party member info area");  // 0x005c63c0; 0x00601dd4
                }
                else strcpy(helpText, "Character quick-look info");  // 0x005c63c0; 0x00601db8
            }
            else {
                if ((unsigned char)CurrentScreen == 3)
                    strcpy(helpText, "Goto main sub-menu");  // 0x005c63c0; 0x00601da4
                else
                    strcpy(helpText, "Goto socials sub-menu");  // 0x005c63c0; 0x00601d8c
            }
        }
    L_a31:
        {
            unsigned char screen = (unsigned char)CurrentScreen;
            if (screen == 0) {
                switch (elementId) {
                case 0xe6: strcpy(helpText, "See who is in EverQuest"); break;  // 0x005c63c0; 0x00601cd4
                case 0xe7:
                    if (g_InvitePending != 0) strcpy(helpText, "Follow a group leader");  // 0x005c63c0; 0x00601d10
                    else strcpy(helpText, "Invite someone to join your group");  // 0x005c63c0; 0x00601cec
                    break;
                case 0xe8:
                    if (strcmp(g_pCharInfo->Name, g_GroupLeader) == 0)  // 0x005c6940
                        strcpy(helpText, "Disband your group");  // 0x005c63c0; 0x00601d3c
                    else
                        strcpy(helpText, "Leave your group");  // 0x005c63c0; 0x00601d28
                    break;
                case 0xe9: strcpy(helpText, "Camp and quit EverQuest"); break;  // 0x005c63c0; 0x00601d50
                case 0xea:
                    if (g_pControlledPlayer->StandingState == 0x6e) strcpy(helpText, "Stand up");  // 0x005c63c0; 0x00601d74
                    else strcpy(helpText, "Sit down");  // 0x005c63c0; 0x00601d68
                    break;
                case 0xeb:
                    if (g_RunMode != 0) strcpy(helpText, "Walk");  // 0x0079856d; 0x005c63c0; 0x00601d84
                    else strcpy(helpText, "Run");  // 0x005c63c0; 0x00601d80
                    break;
                }
                goto L_display;
            } else if (screen == 1) {
                if (elementId >= 0xf0 && elementId <= 0xf5)
                    strcpy(helpText, "Left click to use skill or right click to assign skill");  // 0x005c63c0; 0x00601c9c
                goto L_display;
            } else if (screen == 2) {
                if (elementId != 0xf6) {
                    if (elementId != 0xf7) {
                        if (elementId <= 0xf7) goto L_display;
                        if (elementId > 0xfb) goto L_display;
                        strcpy(helpText, "Left click to use skill or right click to assign skill");  // 0x005c63c0; 0x00601c9c
                    }
                    else strcpy(helpText, "Attack with range weapon");  // 0x005c63c0; 0x00601c80
                }
                else strcpy(helpText, "Attack with melee weapon");  // 0x005c63c0; 0x00601c64
                goto L_display;
            } else if (screen == 3) {
                if (elementId <= 0x4b) {
                    if (elementId < 0x47) {
                        if (elementId < 0x39) goto L_display;
                        if (elementId > 0x44) {
                            if (elementId != 0x45) {
                                if (elementId != 0x46) goto L_display;
                                strcpy(helpText, "Toggle macro color");  // 0x005c63c0; 0x00601c50
                            }
                            else strcpy(helpText, "Enter macro name");  // 0x005c63c0; 0x00601c3c
                        }
                        else strcpy(helpText, "Left click to use macro or right click to assign macro");  // 0x005c63c0; 0x00601c04
                    }
                    else strcpy(helpText, "Enter macro command");  // 0x005c63c0; 0x00601bf0
                }
                else {
                    switch (elementId) {
                    case 0x4c: strcpy(helpText, "Go back"); break;  // 0x005c63c0; 0x00601bd8
                    case 0x4d: strcpy(helpText, "Define macro"); break;  // 0x005c63c0; 0x00601be0
                    }
                }
                goto L_display;
            }
            goto L_display;
        }
    } else {
        // ---- modes 4, 5, 6 ----
        if (currentUIMode == 4) {
            if ((unsigned char)InspectActive == 0) {
                switch ((int)hoveredElementId) {
                case 1:  strcpy(helpText, "Left ear"); break;  // 0x005c63c0; 0x00601bcc
                case 2:  strcpy(helpText, "Head"); break;  // 0x005c63c0; 0x00601bc4
                case 3:  strcpy(helpText, "Face"); break;  // 0x005c63c0; 0x005fff3c
                case 4:  strcpy(helpText, "Right ear"); break;  // 0x005c63c0; 0x00601bb8
                case 5:  strcpy(helpText, "Neck"); break;  // 0x005c63c0; 0x00601bb0
                case 6:  strcpy(helpText, "Shoulders"); break;  // 0x005c63c0; 0x00601ba4
                case 7:  strcpy(helpText, "Arms"); break;  // 0x005c63c0; 0x00601b9c
                case 8:  strcpy(helpText, "Back"); break;  // 0x005c63c0; 0x00601b94
                case 9:  strcpy(helpText, "Left wrist"); break;  // 0x005c63c0; 0x00601b88
                case 10: strcpy(helpText, "Right wrist"); break;  // 0x005c63c0; 0x00601b7c
                case 0xb: strcpy(helpText, "Ranged weapon"); break;  // 0x005c63c0; 0x00601b6c
                case 0xc: strcpy(helpText, "Hands"); break;  // 0x005c63c0; 0x00601b64
                case 0xd: strcpy(helpText, "Primary weapon"); break;  // 0x005c63c0; 0x00601b54
                case 0xe: strcpy(helpText, "Secondary weapon"); break;  // 0x005c63c0; 0x00601b40
                case 0xf: strcpy(helpText, "Left fingers"); break;  // 0x005c63c0; 0x00601b30
                case 0x10: strcpy(helpText, "Right fingers"); break;  // 0x005c63c0; 0x00601b20
                case 0x11: strcpy(helpText, "Chest"); break;  // 0x005c63c0; 0x00601b18
                case 0x12: strcpy(helpText, "Legs"); break;  // 0x005c63c0; 0x00601b10
                case 0x13: strcpy(helpText, "Feet"); break;  // 0x005c63c0; 0x00601b08
                case 0x14: strcpy(helpText, "Waist"); break;  // 0x005c63c0; 0x00601b00
                case 0x15: strcpy(helpText, "Ammo"); break;  // 0x005c63c0; 0x00601af8
                case 0x16: case 0x17: case 0x18: case 0x19:
                case 0x1a: case 0x1b: case 0x1c: case 0x1d:
                    strcpy(helpText, "General inventory slot"); break;  // 0x005c63c0; 0x00601ae0
                case 0x20: strcpy(helpText, "Drop item here to auto-equip or right click to toggle detailed inventory and purse"); break;  // 0x005c63c0; 0x00601a8c
                case 0x21: strcpy(helpText, "Destroy held item or money"); break;  // 0x005c63c0; 0x00601a70
                case 0x22: strcpy(helpText, "Exit screen"); break;  // 0x005c63c0; 0x00601a64
                case 0x23: strcpy(helpText, "Platinum on person"); break;  // 0x005c63c0; 0x00601a50
                case 0x24: strcpy(helpText, "Gold on person"); break;  // 0x005c63c0; 0x00601a40
                case 0x25: strcpy(helpText, "Silver on person"); break;  // 0x005c63c0; 0x00601a2c
                case 0x26: strcpy(helpText, "Copper on person"); break;  // 0x005c63c0; 0x00601a18
                case 0x27: strcpy(helpText, "Toggle detailed inventory and purse"); break;  // 0x005c63c0; 0x006019f4
                }
            }
            if (MerchantOpen != 0) {
                int elementId2 = (int)hoveredElementId;
                if (elementId2 != 0x103) {
                    if (elementId2 <= 0x103) goto L_display;
                    if (elementId2 > 0x10f) {
                        if (elementId2 != 0x110) {
                            if (elementId2 != 0x111) {
                                if (elementId2 != 0x112) goto L_display;
                                if (SelectedItemIndex < 0x1e) { strcpy(helpText, "Purchase considered item"); goto L_display; }  // 0x005c63c0; 0x006019c0
                                EQ_Item** p = SelectedItem;
                                if (p == 0) { strcpy(helpText, "Purchase considered item"); goto L_display; }  // 0x005c63c0; 0x006019c0
                                if (*p != 0) { strcpy(helpText, "Sell considered item"); goto L_display; }  // 0x005c63c0; 0x006019dc
                                strcpy(helpText, "Purchase considered item");  // 0x005c63c0; 0x006019c0
                                goto L_display;
                            }
                            strcpy(helpText, "Scroll down");  // 0x005c63c0; 0x006017a8
                            goto L_display;
                        }
                        strcpy(helpText, "Scroll up");  // 0x005c63c0; 0x0060170c
                        goto L_display;
                    }
                    strcpy(helpText, "Merchant item slot");  // 0x005c63c0; 0x006019ac
                    goto L_display;
                }
                strcpy(helpText, "Item being considered");  // 0x005c63c0; 0x00601994
                goto L_display;
            }
            if (LootOpen != 0) {
                int elementId3 = (int)hoveredElementId;
                if (elementId3 < 0x113) goto L_display;
                if (elementId3 > 0x122) {
                    if (elementId3 != 0x123) {
                        if (elementId3 != 0x124) goto L_display;
                        strcpy(helpText, "Scroll down");  // 0x005c63c0; 0x006017a8
                        goto L_display;
                    }
                    strcpy(helpText, "Scroll up");  // 0x005c63c0; 0x0060170c
                    goto L_display;
                }
                strcpy(helpText, "Corpse item slot");  // 0x005c63c0; 0x00601980
                goto L_display;
            }
            if (BankOpen != 0) {
                int elementId4 = (int)hoveredElementId;
                if (elementId4 < 0xaa) goto L_display;
                if (elementId4 > 0xb1) {
                    if (elementId4 != 0xb4) {
                        if (elementId4 != 0xb5) {
                            if (elementId4 != 0xb6) {
                                if (elementId4 != 0xb7) goto L_display;
                                strcpy(helpText, "Copper in bank");  // 0x005c63c0; 0x00601970
                                goto L_display;
                            }
                            strcpy(helpText, "Silver in bank");  // 0x005c63c0; 0x00601960
                            goto L_display;
                        }
                        strcpy(helpText, "Gold in bank");  // 0x005c63c0; 0x00601950
                        goto L_display;
                    }
                    strcpy(helpText, "Platinum in bank");  // 0x005c63c0; 0x0060193c
                    goto L_display;
                }
                strcpy(helpText, "Vault item storage slot");  // 0x005c63c0; 0x00601924
                goto L_display;
            }
            if (TradeOpen != 0) {
                int elementId5 = (int)hoveredElementId;
                switch (elementId5) {
                case 0x12c: case 0x12d: case 0x12e: case 0x12f:
                case 0x130: case 0x131: case 0x132: case 0x133:
                    strcpy(helpText, "Trade target item slot"); goto L_display;  // 0x005c63c0; 0x0060190c
                case 0x144: strcpy(helpText, "Cancel trade"); goto L_display;  // 0x005c63c0; 0x006018fc
                case 0x143: strcpy(helpText, "Ready to trade"); goto L_display;  // 0x005c63c0; 0x006018ec
                case 0x136: case 0x137: case 0x138: case 0x139:
                case 0x13a: case 0x13b: case 0x13c: case 0x13d:
                    strcpy(helpText, "My trade item slot"); goto L_display;  // 0x005c63c0; 0x006018d8
                case 0x13e: strcpy(helpText, "Platinum to be traded"); goto L_display;  // 0x005c63c0; 0x006018c0
                case 0x13f: strcpy(helpText, "Gold to be traded"); goto L_display;  // 0x005c63c0; 0x006018ac
                case 0x140: strcpy(helpText, "Silver to be traded"); goto L_display;  // 0x005c63c0; 0x00601898
                case 0x141: strcpy(helpText, "Copper to be traded"); goto L_display;  // 0x005c63c0; 0x00601884
                }
                goto L_display;
            }
            switch ((int)hoveredElementId) {
            case 0x1e: strcpy(helpText, "Toggle skills sub-screen"); break;  // 0x005c63c0; 0x00601808
            case 0x1f: strcpy(helpText, "Toggle stats sub-screen"); break;  // 0x005c63c0; 0x00601824
            case 0x28: strcpy(helpText, "Scroll skills list up"); break;  // 0x005c63c0; 0x0060183c
            case 0x29: strcpy(helpText, "Scroll skills list down"); break;  // 0x005c63c0; 0x00601854
            case 0x2a: strcpy(helpText, "Skills list slider bar"); break;  // 0x005c63c0; 0x0060186c
            }
            goto L_display;
        } else if (currentUIMode == 5) {
            if (MenuPage != 0)
                return;
            int elementId = (int)hoveredElementId;
            switch (elementId) {
            case 0xdc: strcpy(helpText, "Help menu"); break;  // 0x005c63c0; 0x00601f60
            case 0xdd: strcpy(helpText, "Options menu"); break;  // 0x005c63c0; 0x00601f50
            case 0xde: strcpy(helpText, "Goto character screen"); break;  // 0x005c63c0; 0x00601f38
            case 0xdf: strcpy(helpText, "Close spellbook"); break;  // 0x005c63c0; 0x006017f8
            case 0xe0: strcpy(helpText, "Toggle camera view"); break;  // 0x005c63c0; 0x00601f14
            case 0xc8: case 0xc9: case 0xca: case 0xcb: case 0xcc:
            case 0xcd: case 0xce: case 0xcf: case 0xd0: case 0xd1:
                strcpy(helpText, "User defined HotButton slot"); break;  // 0x005c63c0; 0x00601ef8
            case 0xd4: case 0xd5: case 0xd6: case 0xd7:
            case 0xd8: case 0xd9: case 0xda: case 0xdb:
                strcpy(helpText, "Memorized spell slot"); break;  // 0x005c63c0; 0x00601ee0
            case 0xd2: case 0xd3:
                strcpy(helpText, "Toggle HotButton menu"); break;  // 0x005c63c0; 0x00601eac
            }
            if (elementId <= 0x38)
            {
            if (elementId != 0x38) {
                if (elementId < 0x16) goto L_display;
                if (elementId > 0x1d) {
                    if (elementId <= 0x2a) goto L_display;
                    if (elementId > 0x34) {
                        if (elementId != 0x35) {
                            if (elementId != 0x36) {
                                if (elementId != 0x37) goto L_display;
                                strcpy(helpText, "Meditation Toggle");  // 0x005c63c0; 0x006017e4
                                goto L_display;
                            }
                            strcpy(helpText, "Page forward");  // 0x005c63c0; 0x006017d4
                            goto L_display;
                        }
                        strcpy(helpText, "Page back");  // 0x005c63c0; 0x006017c8
                        goto L_display;
                    }
                    strcpy(helpText, "Scribed spell slot");  // 0x005c63c0; 0x006017b4
                    goto L_display;
                }
                strcpy(helpText, "General inventory slot");  // 0x005c63c0; 0x00601ae0
                goto L_display;
            }
            strcpy(helpText, "Exit screen");  // 0x005c63c0; 0x00601a64
            goto L_display;
            }
        L_m5_gt38:
            if (elementId != 0xde) {
                if (elementId != 0xe1) {
                    if (elementId != 0xe2) {
                        if (elementId <= 0xfd) goto L_display;
                        if (elementId > 0x102) goto L_display;
                        strcpy(helpText, "Party member info area");  // 0x005c63c0; 0x00601dd4
                        goto L_display;
                    }
                    strcpy(helpText, "Target player display");  // 0x005c63c0; 0x00601e04
                    goto L_display;
                }
                strcpy(helpText, "Toggle display of effects on my character");  // 0x005c63c0; 0x00601e1c
                goto L_display;
            }
            strcpy(helpText, "Character quick-look info");  // 0x005c63c0; 0x00601db8
            goto L_display;
        } else if (currentUIMode == 6) {
            int elementId = (int)hoveredElementId;
            if (elementId <= 0x12) {
                if (elementId < 0xe) {
                    if (elementId < 3) goto L_display;
                    if (elementId > 7) {
                        if (elementId != 8) {
                            if (elementId != 9) {
                                if (elementId != 0xa) {
                                    if (elementId != 0xb) goto L_display;
                                    strcpy(helpText, "Scroll down");  // 0x005c63c0; 0x006017a8
                                    goto L_display;
                                }
                                strcpy(helpText, "Scroll up");  // 0x005c63c0; 0x0060170c
                                goto L_display;
                            }
                            strcpy(helpText, "Leave guildmaster");  // 0x005c63c0; 0x00601794
                            goto L_display;
                        }
                        strcpy(helpText, "Practice or learn skill");  // 0x005c63c0; 0x0060177c
                        goto L_display;
                    }
                    strcpy(helpText, "Skill which can be taught");  // 0x005c63c0; 0x00601760
                    goto L_display;
                }
                strcpy(helpText, "Skill possessed and proficiency");  // 0x005c63c0; 0x00601740
                goto L_display;
            }
        L_m6_gt12:
            if (elementId != 0x13) {
                if (elementId != 0x14) {
                    if (elementId <= 0x14) goto L_display;
                    if (elementId > 0x16) {
                        if (elementId != 0x18) goto L_display;
                        strcpy(helpText, "Toggle money purse");  // 0x005c63c0; 0x0060172c
                        goto L_display;
                    }
                    strcpy(helpText, "Draggable slider");  // 0x005c63c0; 0x00601718
                    goto L_display;
                }
                strcpy(helpText, "Scroll down");  // 0x005c63c0; 0x006017a8
                goto L_display;
            }
            strcpy(helpText, "Scroll up");  // 0x005c63c0; 0x0060170c
            goto L_display;
        }
    }

L_display:
    DisplayAutoHelpText(pt.x, pt.y + 0x14, helpText, 10); // 0x004891d5
}
