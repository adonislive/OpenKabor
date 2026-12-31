#include "EQ_CharCreateS.h"
#include "EQ_Button.h"
#include <string.h>  // strcpy, strcmp (the real C runtime header)
#include "EQ_Character.h"
// 0x00448b44 EQ_CharSelS_AutoHelp (monster, 330 instrs)
// Dense-switch help-text dispatcher. this=EDI (EQ_CharSelS_v), member fn ECX=this.

#include "EQ_Main.h"
typedef long LONG;
struct tagRECT { LONG left; LONG top; LONG right; LONG bottom; };
typedef struct tagRECT RECT;
typedef struct tagRECT* LPRECT;
struct tagPOINT { LONG x; LONG y; };
typedef struct tagPOINT POINT;



#include "StringTable.h"




#include "CEverQuest.h"



extern "C" short g_0x00798580;          // mouse X
class CEverQuest;

extern int g_0x00798ad4;            // help-enabled flag
extern "C" __declspec(dllimport) int __stdcall PtInRect(LPRECT lprc, POINT pt);  // 0x005e32a8 PtInRect

#include "EQ_CharSelS.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void EQ_CharSelS::AutoHelp()   // 0x00448b44
{
    char buffer[128];
    POINT pt;
    EQ_Button* elem;
    short id;
    int iv;
    int zero = 0;
    char* str;

    if (g_0x00798ad4 == zero)
        return;
    if (IdleCount < 3)
        return;

    pt.x = mouse_client_x;   // 0x00798580
    buffer[0] = (char)zero;
    pt.y = mouse_client_y;   // 0x00798582

    if (g_pCharCreateS != (EQ_CharCreateS*)zero && g_pCharCreateS->Active != zero) {
        for (elem = g_pCharCreateS->Buttons; elem != (EQ_Button*)zero; elem = elem->Next) {
            if (PtInRect((RECT*)elem->Rect, pt)) { // 0x005e32a8
                id = elem->Id;
                if (id < 0)
                    return;
                switch (id) {
                case 0x00: str = g_pStringTable->getString(STR_BARD_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x01: str = g_pStringTable->getString(STR_CLERIC_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x02: str = g_pStringTable->getString(STR_DRUID_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x03: str = g_pStringTable->getString(STR_ENCHANTER_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x04: str = g_pStringTable->getString(STR_MAGICIAN_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x05: str = g_pStringTable->getString(STR_MONK_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x06: str = g_pStringTable->getString(STR_NECROMANCER_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x07: str = g_pStringTable->getString(STR_PALADIN_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x08: str = g_pStringTable->getString(STR_RANGER_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x09: str = g_pStringTable->getString(STR_ROGUE_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x0a: str = g_pStringTable->getString(STR_SHADOWKNIGHT_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x0b: str = g_pStringTable->getString(STR_SHAMAN_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x0c: str = g_pStringTable->getString(STR_WARRIOR_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x0d: str = g_pStringTable->getString(STR_WIZARD_CLASS, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x0e: str = g_pStringTable->getString(STR_DECREASE_STRENGTH, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x0f: str = g_pStringTable->getString(STR_INCREASE_STRENGTH, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x10: str = g_pStringTable->getString(STR_DECREASE_STAMINA, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x11: str = g_pStringTable->getString(STR_INCREASE_STAMINA, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x12: str = g_pStringTable->getString(STR_DECREASE_AGILITY, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x13: str = g_pStringTable->getString(STR_INCREASE_AGILITY, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x14: str = g_pStringTable->getString(STR_DECREASE_DEXTERITY, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x15: str = g_pStringTable->getString(STR_INCREASE_DEXTERITY, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x16: str = g_pStringTable->getString(STR_DECREASE_WISDOM, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x17: str = g_pStringTable->getString(STR_INCREASE_WISDOM, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x18: str = g_pStringTable->getString(STR_DECREASE_INTELLIGENCE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x19: str = g_pStringTable->getString(STR_INCREASE_INTELLIGENCE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x1a: str = g_pStringTable->getString(STR_DECREASE_CHARISMA, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x1b: str = g_pStringTable->getString(STR_INCREASE_CHARISMA, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x1c: str = g_pStringTable->getString(STR_PROCEED, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x1d: str = g_pStringTable->getString(STR_GO_BACK, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                default: goto display;
                case 0x1f: str = g_pStringTable->getString(STR_BARBARIAN_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x20: str = g_pStringTable->getString(STR_DARK_ELF_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x21: str = g_pStringTable->getString(STR_DWARF_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x22: str = g_pStringTable->getString(STR_ERUDITE_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x23: str = g_pStringTable->getString(STR_GNOME_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x24: str = g_pStringTable->getString(STR_HALF_ELF_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x25: str = g_pStringTable->getString(STR_HALFLING_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x26: str = g_pStringTable->getString(STR_HIGH_ELF_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x27: str = g_pStringTable->getString(STR_HUMAN_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x28: str = g_pStringTable->getString(STR_OGRE_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x29: str = g_pStringTable->getString(STR_TROLL_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x2a: str = g_pStringTable->getString(STR_WOOD_ELF_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x2b: str = g_pStringTable->getString(STR_MALE_SEX, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x2c: str = g_pStringTable->getString(STR_FEMALE_SEX, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x2d:
                    if (g_pCharCreateS->FeatureType != 0)
                        str = g_pStringTable->getString(STR_ZOOM_OUT, (bool*)(zero)); // 0x007f9490; 0x00550efe
                    else
                        str = g_pStringTable->getString(STR_ZOOM_IN, (bool*)(zero)); // 0x007f9490; 0x00550efe
                    break;
                case 0x2e: str = g_pStringTable->getString(STR_IKSAR_RACE, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
                case 0x38: case 0x39: case 0x3a: case 0x3b: case 0x3c: case 0x3d:
                case 0x3e: case 0x3f: case 0x40: case 0x41: case 0x42:
                    str = g_pStringTable->getString(STR_A_DEITY_OF_NORRATH, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x43: str = g_pStringTable->getString(STR_ALIGNMENT_SLIDER_BAR, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x44: str = g_pStringTable->getString(STR_MORE_EVIL, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x45: str = g_pStringTable->getString(STR_MORE_GOOD, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x46: case 0x47:
                    if (g_pCharCreateS->FeatureType == 0)
                        return;
                    str = g_pStringTable->getString(STR_TOGGLE_FACE, (bool*)(zero)); // 0x007f9490; 0x00550efe
                    break;
                case 0x48: case 0x49:
                    str = g_pStringTable->getString(STR_TOGGLE_CITY, (bool*)(zero)); break; // 0x007f9490; 0x00550efe
                case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
                case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55:
                    if (g_pCharCreateS->Character->CityCanStart( // 0x004bcbe9
                            (short)(id - 0x4a), g_pCharCreateS->RaceIndex,
                            g_pCharCreateS->Deity, g_pCharCreateS->ClassIndex))
                        str = g_pStringTable->getString(STR_VALID_STARTING_CITY, (bool*)(zero)); // 0x007f9490; 0x00550efe
                    else
                        str = g_pStringTable->getString(STR_INVALID_STARTING_CITY, (bool*)(zero)); // 0x007f9490; 0x00550efe
                    break;
                }
                goto dostrcpy;
            }
        }
        return;
    } else {
        for (elem = Buttons; elem != (EQ_Button*)zero; elem = elem->Next) {
            if (PtInRect((RECT*)elem->Rect, pt)) { // 0x005e32a8
                id = elem->Id;
                if (id < 0)
                    return;
                iv = id;
                if (iv < zero)
                    goto display;
                if (iv > 7) {
                    if (iv != 8) {
                        if (iv != 9) {
                            if (iv != 0xa) goto display;
                            str = g_pStringTable->getString(STR_QUIT_EVERQUEST, (bool*)(zero)); // 0x007f9490; 0x00550efe
                            goto dostrcpy;
                        }
                        str = g_pStringTable->getString(STR_DELETE_THE_SELECTED_CHARACTER, (bool*)(zero)); // 0x007f9490; 0x00550efe
                        goto dostrcpy;
                    }
                    str = g_pStringTable->getString(STR_ENTER_NORRATH, (bool*)(zero)); // 0x007f9490; 0x00550efe
                    goto dostrcpy;
                }
                if (id == SelectedCharacter) {
                    build_token_string_PARAM((char*)(buffer), (int)(STR_CURRENTLY_CHOSEN_CHARACTER), g_pEverQuest->CharNames[SelectedCharacter], (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
                    goto display;
                }
                if (strcmp(g_pEverQuest->CharNames[id], "<none>") == zero) {  // 0x005c6940; 0x005fc560
                    str = g_pStringTable->getString(STR_CREATE_A_NEW_CHARACTER, (bool*)(zero)); // 0x007f9490; 0x00550efe
                dostrcpy:
                    strcpy(buffer, str);  // 0x005c63c0
                    goto display;
                }
                build_token_string_PARAM((char*)(buffer), (int)(STR_CHARACTER_AUTOHELP), g_pEverQuest->CharNames[id], (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
                goto display;
            }
        }
        return;
    }

display:
    if (g_pEQMain == (EQ_Main*)zero)
        return;
    g_pEQMain->DisplayAutoHelpText(pt.x, pt.y + 0x14, buffer, 0xa); // 0x004891d5
}
