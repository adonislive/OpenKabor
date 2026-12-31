#include <string.h>  // _strnicmp, strcpy, strlen, _strlwr (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
// 0x004fddcd /wincolor
// __cdecl command handler. Parse "type r g b a", range-check, pack 0xAARRGGBB,
// then a chain of if(bAll || strnicmp(type,"X")) apply blocks.

#include "EQMisc.h"
extern "C" int WriteWindowColors(char*, int, int, int, int);          // 0x004fdcfb

#include "CEverQuest.h"
#include "EQ_Main.h"

// strnicmp keys

// strcpy window-name sources

// usage strings


class EQPlayer;   // Mac / PPC parameter type of do_wincolor
// 0x004fddcd
void do_wincolor(EQPlayer* entity, char* command_string)
{
    int write_result;
    int bAll;
    int blue;
    int green;
    int alpha;
    int red;
    unsigned int color;
    char* rest;
    char window_type[64];
    char red_str[64];
    char green_str[64];
    char blue_str[64];
    char alpha_str[64];

    write_result = 0;
    bAll = 0;
    blue = -1;
    green = -1;
    alpha = -1;
    if (strlen(command_string) <= 0) goto usage;  // 0x005c69d0

    command_string = g_pEverQuest->GrabFirstWord2(command_string, window_type, 0x40); // 0x00545b0f
    _strlwr(window_type);  // 0x005c9da4
    rest = g_pEverQuest->GrabFirstWord2(command_string, red_str, 0x40); // 0x00545b0f
    rest = g_pEverQuest->GrabFirstWord2(rest, green_str, 0x40); // 0x00545b0f
    rest = g_pEverQuest->GrabFirstWord2(rest, blue_str, 0x40); // 0x00545b0f
    g_pEverQuest->GrabFirstWord2(rest, alpha_str, 0x40); // 0x00545b0f

    if (_strnicmp(red_str, "reset", 5) == 0) {  // 0x005d6660; 0x0060d008
        blue = 1;
        red = 1;
        green = 1;
        alpha = 2;
    } else {
        if (is_number((char*)(red_str)) == 0) goto usage;
        red = atoi(red_str);  // 0x005c67f6
        if (is_number((char*)(green_str)) != 0) green = atoi(green_str);  // 0x005c67f6
        if (is_number((char*)(blue_str)) != 0) blue = atoi(blue_str);  // 0x005c67f6
        if (is_number((char*)(alpha_str)) != 0) alpha = atoi(alpha_str);  // 0x005c67f6
        if (red < 0 || red > 255 ||
            green < 0 || green > 255 ||
            blue < 0 || blue > 255 ||
            alpha < 0 || alpha > 4) goto usage;
    }

    color = ((alpha << 8 | red) << 8 | green) << 8 | blue;

    if (_strnicmp(window_type, "all", 3) == 0) bAll = 1;  // 0x005d6660; 0x0060d004

    if (bAll || _strnicmp(window_type, "chat", 4) == 0) {  // 0x005d6660; 0x0060cffc
        g_pEQMain->ChatWinColor = color;
        strcpy(window_type, "Chat");  // 0x005c63c0; 0x005fc670
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }
    if (bAll || _strnicmp(window_type, "spell", 5) == 0) {  // 0x005d6660; 0x0060cff4
        g_pEQMain->SpellsWinColor = color;
        strcpy(window_type, "Spells");  // 0x005c63c0; 0x005fcc00
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }
    if (bAll || _strnicmp(window_type, "player", 6) == 0) {  // 0x005d6660; 0x0060cfec
        g_pEQMain->PlayerWinColor = color;
        strcpy(window_type, "Player");  // 0x005c63c0; 0x0060cfe4
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }
    if (bAll || _strnicmp(window_type, "party", 5) == 0) {  // 0x005d6660; 0x0060cfdc
        g_pEQMain->PartyWinColor = color;
        strcpy(window_type, "Party");  // 0x005c63c0; 0x0060cfd4
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }
    if (bAll || _strnicmp(window_type, "target", 5) == 0) {  // 0x005d6660; 0x0060cfcc
        g_pEQMain->TargetWinColor = color;
        strcpy(window_type, "Target");  // 0x005c63c0; 0x0060cfc4
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }
    if (bAll || _strnicmp(window_type, "buff", 4) == 0) {  // 0x005d6660; 0x0060cfbc
        g_pEQMain->AffectWinColor = color;
        strcpy(window_type, "Affect");  // 0x005c63c0; 0x0060cfb4
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }
    if (bAll || _strnicmp(window_type, "hotbox", 6) == 0) {  // 0x005d6660; 0x0060cfac
        g_pEQMain->HotButtonWinColor = color;
        strcpy(window_type, "HotButton");  // 0x005c63c0; 0x005fb2fc
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }
    if (bAll || _strnicmp(window_type, "data", 4) == 0) {  // 0x005d6660; 0x0060cfa4
        g_pEQMain->ItemDataWinColor = color;
        strcpy(window_type, "ItemData");  // 0x005c63c0; 0x0060cf98
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }
    if (bAll || _strnicmp(window_type, "main", 4) == 0) {  // 0x005d6660; 0x0060cf90
        g_pEQMain->MainMenuWinColor = color;
        strcpy(window_type, "MainMenu");  // 0x005c63c0; 0x0060cf84
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }
    if (bAll || _strnicmp(window_type, "inv", 3) == 0) {  // 0x005d6660; 0x0060cf80
        g_pEQMain->InventoryWinColor = color;
        strcpy(window_type, "Inventory");  // 0x005c63c0; 0x0060cf74
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }
    if (bAll || _strnicmp(window_type, "track", 5) == 0) {  // 0x005d6660; 0x0060cf6c
        g_pEQMain->TrackWinColor = color;
        strcpy(window_type, "Track");  // 0x005c63c0; 0x0060cf64
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }
    if (bAll || _strnicmp(window_type, "altadv", 6) == 0) {  // 0x005d6660; 0x0060cf5c
        g_pEQMain->AltAdvWinColor = color;
        strcpy(window_type, "AltAdv");  // 0x005c63c0; 0x0060cf54
        write_result = WriteWindowColors(window_type, red, green, blue, alpha);   // 0x004fdcfb
    }

    if (write_result != 0) return;

usage:
    g_pEverQuest->dsp_chat("Format: /wincolor <window name> <red> <green> <blue> <trans>", 0x111, 1); // 0x00537f99; 0x0060cf14
    g_pEverQuest->dsp_chat("<window name> -> CHAT, SPELL, PLAYER, PARTY, TARGET, BUFF, DATA, MAIN, INV, TRACK, HOTBOX, ALTADV", 0x111, 1); // 0x00537f99; 0x0060ceb0
    g_pEverQuest->dsp_chat("<red> <green> <blue> -> 0 to 255", 0x111, 1); // 0x00537f99; 0x0060ce8c
    g_pEverQuest->dsp_chat("<trans> -> 0 = off, 1 = 25, 2 = 50, 3 = 75, 4 = 100 percent", 0x111, 1); // 0x00537f99; 0x0060ce50
    g_pEverQuest->dsp_chat("To reset a window color use /wincolor <window name> reset", 0x111, 1); // 0x00537f99; 0x0060ce14
}
