#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen, strcat, _stricmp (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include "CDisplay.h"
// 0x004fe3a2 /usercolor  (EQ command handler, __cdecl)











#include "CEverQuest.h"

#include "EQMisc.h"
extern "C" void GetDefaultUserDefinedColor(int, unsigned int*, unsigned int*, unsigned int*); // 0x004aa2ee; GetDefaultUserDefinedColor

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char*, const char*, const char*, const char*);   // IAT slot 0x005e3224

class EQPlayer;   // Mac / PPC parameter type of do_usercolor
// 0x004fe3a2
void do_usercolor(EQPlayer* entity, char* commandArgs)
{
    int colorIndex = -1;
    unsigned int redValue = 0xffffffff;
    unsigned int greenValue = 0xffffffff;
    unsigned int blueValue = 0xffffffff;
    char firstArg[64];
    char secondArg[64];
    char thirdArg[64];
    char fourthArg[64];
    char userPrefix[16];
    char configKey[32];
    char valueBuffer[16];

    if (strlen(commandArgs) > 0) {  // 0x005c69d0
        char* p = g_pEverQuest->GrabFirstWord2(commandArgs, firstArg, 0x40); // 0x00545b0f
        p = g_pEverQuest->GrabFirstWord2(p, secondArg, 0x40); // 0x00545b0f
        p = g_pEverQuest->GrabFirstWord2(p, thirdArg, 0x40); // 0x00545b0f
        g_pEverQuest->GrabFirstWord2(p, fourthArg, 0x40); // 0x00545b0f

        if (is_number((char*)(firstArg)) != 0)
            colorIndex = atoi(firstArg);  // 0x005c67f6

        if (_stricmp(secondArg, "reset") == 0) {  // 0x005ca3d0; 0x0060d008
            GetDefaultUserDefinedColor(colorIndex - 1, &redValue, &greenValue, &blueValue);   // 0x004aa2ee
        }
        else if (_stricmp(firstArg, "help") == 0 || _stricmp(firstArg, "page1") == 0) {  // 0x005ca3d0; 0x0060d8d0; 0x0060d8c8
            g_pEverQuest->dsp_chat("Here is a list of usercolor numbers:", 0x111, 1); // 0x00537f99; 0x0060d198
            g_pEverQuest->dsp_chat(" 1 - Say", 0x111, 1); // 0x00537f99; 0x0060d18c
            g_pEverQuest->dsp_chat(" 2 - Tell", 0x111, 1); // 0x00537f99; 0x0060d180
            g_pEverQuest->dsp_chat(" 3 - Group", 0x111, 1); // 0x00537f99; 0x0060d174
            g_pEverQuest->dsp_chat(" 4 - Guild", 0x111, 1); // 0x00537f99; 0x0060d168
            g_pEverQuest->dsp_chat(" 5 - OOC", 0x111, 1); // 0x00537f99; 0x0060d15c
            g_pEverQuest->dsp_chat(" 6 - Auction", 0x111, 1); // 0x00537f99; 0x0060d14c
            g_pEverQuest->dsp_chat(" 7 - Shout", 0x111, 1); // 0x00537f99; 0x0060d140
            g_pEverQuest->dsp_chat(" 8 - Emote", 0x111, 1); // 0x00537f99; 0x0060d134
            g_pEverQuest->dsp_chat(" 9 - Spells (meming, scribing, casting, etc.)", 0x111, 1); // 0x00537f99; 0x0060d104
            g_pEverQuest->dsp_chat(" 10 - You hit other", 0x111, 1); // 0x00537f99; 0x0060d0f0
            g_pEverQuest->dsp_chat(" Type /usercolor page2 for numbers 11 - 20", 0x111, 1); // 0x00537f99; 0x0060d0c4
            return;
        }
        else if (_stricmp(firstArg, "page2") == 0) {  // 0x005ca3d0; 0x0060d8c0
            g_pEverQuest->dsp_chat(" 11 - Other hits you", 0x111, 1); // 0x00537f99; 0x0060d8a8
            g_pEverQuest->dsp_chat(" 12 - You miss other", 0x111, 1); // 0x00537f99; 0x0060d890
            g_pEverQuest->dsp_chat(" 13 - Other misses you", 0x111, 1); // 0x00537f99; 0x0060d878
            g_pEverQuest->dsp_chat(" 14 - Some broadcasts (duels)", 0x111, 1); // 0x00537f99; 0x0060d858
            g_pEverQuest->dsp_chat(" 15 - Skills (ups, non-combat use, etc.)", 0x111, 1); // 0x00537f99; 0x0060d82c
            g_pEverQuest->dsp_chat(" 16 - Disciplines or special abilities", 0x111, 1); // 0x00537f99; 0x0060d804
            g_pEverQuest->dsp_chat(" 17 - Unused at this time", 0x111, 1); // 0x00537f99; 0x0060d7e8
            g_pEverQuest->dsp_chat(" 18 - Default text and stuff you type", 0x111, 1); // 0x00537f99; 0x0060d7c0
            g_pEverQuest->dsp_chat(" 19 - Unused at this time", 0x111, 1); // 0x00537f99; 0x0060d7a4
            g_pEverQuest->dsp_chat(" 20 - Merchant Offer Price", 0x111, 1); // 0x00537f99; 0x0060d788
            g_pEverQuest->dsp_chat(" Type /usercolor page3 for numbers 21 - 30", 0x111, 1); // 0x00537f99; 0x0060d75c
            return;
        }
        else if (_stricmp(firstArg, "page3") == 0) {  // 0x005ca3d0; 0x0060d754
            g_pEverQuest->dsp_chat(" 21 - Merchant Buy/Sell", 0x111, 1); // 0x00537f99; 0x0060d73c
            g_pEverQuest->dsp_chat(" 22 - Your death message", 0x111, 1); // 0x00537f99; 0x0060d720
            g_pEverQuest->dsp_chat(" 23 - Others death message", 0x111, 1); // 0x00537f99; 0x0060d704
            g_pEverQuest->dsp_chat(" 24 - Other damage other", 0x111, 1); // 0x00537f99; 0x0060d6e8
            g_pEverQuest->dsp_chat(" 25 - Other miss other", 0x111, 1); // 0x00537f99; 0x0060d6d0
            g_pEverQuest->dsp_chat(" 26 - /who command", 0x111, 1); // 0x00537f99; 0x0060d6bc
            g_pEverQuest->dsp_chat(" 27 - yell for help", 0x111, 1); // 0x00537f99; 0x0060d6a8
            g_pEverQuest->dsp_chat(" 28 - Hit for non-melee", 0x111, 1); // 0x00537f99; 0x0060d690
            g_pEverQuest->dsp_chat(" 29 - Spell worn off", 0x111, 1); // 0x00537f99; 0x0060d678
            g_pEverQuest->dsp_chat(" 30 - Money splits", 0x111, 1); // 0x00537f99; 0x0060d664
            g_pEverQuest->dsp_chat(" Type /usercolor page4 for numbers 31 - 40", 0x111, 1); // 0x00537f99; 0x0060d638
            return;
        }
        else if (_stricmp(firstArg, "page4") == 0) {  // 0x005ca3d0; 0x0060d630
            g_pEverQuest->dsp_chat(" 31 - Loot message", 0x111, 1); // 0x00537f99; 0x0060d61c
            g_pEverQuest->dsp_chat(" 32 - Dice Roll (/random)", 0x111, 1); // 0x00537f99; 0x0060d600
            g_pEverQuest->dsp_chat(" 33 - Others spells", 0x111, 1); // 0x00537f99; 0x0060d5ec
            g_pEverQuest->dsp_chat(" 34 - Spell Failures (resists, fizzles, missing component, bad target, etc.)", 0x111, 1); // 0x00537f99; 0x0060d59c
            g_pEverQuest->dsp_chat(" 35 - Chat Channel Messages", 0x111, 1); // 0x00537f99; 0x0060d580
            g_pEverQuest->dsp_chat(" 36 - Chat Channel 1", 0x111, 1); // 0x00537f99; 0x0060d568
            g_pEverQuest->dsp_chat(" 37 - Chat Channel 2", 0x111, 1); // 0x00537f99; 0x0060d550
            g_pEverQuest->dsp_chat(" 38 - Chat Channel 3", 0x111, 1); // 0x00537f99; 0x0060d538
            g_pEverQuest->dsp_chat(" 39 - Chat Channel 4", 0x111, 1); // 0x00537f99; 0x0060d520
            g_pEverQuest->dsp_chat(" 40 - Chat Channel 5", 0x111, 1); // 0x00537f99; 0x0060d508
            g_pEverQuest->dsp_chat(" Type /usercolor page5 for numbers 41 - 50", 0x111, 1); // 0x00537f99; 0x0060d4dc
            return;
        }
        else if (_stricmp(firstArg, "page5") == 0) {  // 0x005ca3d0; 0x0060d4d4
            g_pEverQuest->dsp_chat(" 41 - Chat Channel 6", 0x111, 1); // 0x00537f99; 0x0060d4bc
            g_pEverQuest->dsp_chat(" 42 - Chat Channel 7", 0x111, 1); // 0x00537f99; 0x0060d4a4
            g_pEverQuest->dsp_chat(" 43 - Chat Channel 8", 0x111, 1); // 0x00537f99; 0x0060d48c
            g_pEverQuest->dsp_chat(" 44 - Chat Channel 9", 0x111, 1); // 0x00537f99; 0x0060d474
            g_pEverQuest->dsp_chat(" 45 - Chat Channel 10", 0x111, 1); // 0x00537f99; 0x0060d45c
            g_pEverQuest->dsp_chat(" 46 - Melee Crits", 0x111, 1); // 0x00537f99; 0x0060d448
            g_pEverQuest->dsp_chat(" 47 - Spell Crits", 0x111, 1); // 0x00537f99; 0x0060d434
            g_pEverQuest->dsp_chat(" 48 - Too far away (melee)", 0x111, 1); // 0x00537f99; 0x0060d418
            g_pEverQuest->dsp_chat(" 49 - NPC Rampage", 0x111, 1); // 0x00537f99; 0x0060d404
            g_pEverQuest->dsp_chat(" 50 - NPC Flurry", 0x111, 1); // 0x00537f99; 0x0060d3f0
            g_pEverQuest->dsp_chat(" Type /usercolor page6 for numbers 51 and up", 0x111, 1); // 0x00537f99; 0x0060d3c0
            return;
        }
        else if (_stricmp(firstArg, "page6") == 0) {  // 0x005ca3d0; 0x0060d3b8
            g_pEverQuest->dsp_chat(" 51 - NPC Enrage", 0x111, 1); // 0x00537f99; 0x0060d3a4
            g_pEverQuest->dsp_chat(" 52 - Say echo", 0x111, 1); // 0x00537f99; 0x0060d394
            g_pEverQuest->dsp_chat(" 53 - Tell echo", 0x111, 1); // 0x00537f99; 0x0060d384
            g_pEverQuest->dsp_chat(" 54 - Group echo", 0x111, 1); // 0x00537f99; 0x0060d370
            g_pEverQuest->dsp_chat(" 55 - Guild echo", 0x111, 1); // 0x00537f99; 0x0060d35c
            g_pEverQuest->dsp_chat(" 56 - OOC echo", 0x111, 1); // 0x00537f99; 0x0060d34c
            g_pEverQuest->dsp_chat(" 57 - Auction echo", 0x111, 1); // 0x00537f99; 0x0060d338
            g_pEverQuest->dsp_chat(" 58 - Shout echo", 0x111, 1); // 0x00537f99; 0x0060d324
            g_pEverQuest->dsp_chat(" 59 - Emote echo", 0x111, 1); // 0x00537f99; 0x0060d310
            g_pEverQuest->dsp_chat(" 60 - Chat Channel 1 echo", 0x111, 1); // 0x00537f99; 0x0060d2f4
            g_pEverQuest->dsp_chat(" Type /usercolor page7 for numbers 61 and up", 0x111, 1); // 0x00537f99; 0x0060d2c4
            return;
        }
        else if (_stricmp(firstArg, "page7") == 0) {  // 0x005ca3d0; 0x0060d2bc
            g_pEverQuest->dsp_chat(" 61 - Chat Channel 2 echo", 0x111, 1); // 0x00537f99; 0x0060d2a0
            g_pEverQuest->dsp_chat(" 62 - Chat Channel 3 echo", 0x111, 1); // 0x00537f99; 0x0060d284
            g_pEverQuest->dsp_chat(" 63 - Chat Channel 4 echo", 0x111, 1); // 0x00537f99; 0x0060d268
            g_pEverQuest->dsp_chat(" 64 - Chat Channel 5 echo", 0x111, 1); // 0x00537f99; 0x0060d24c
            g_pEverQuest->dsp_chat(" 65 - Chat Channel 6 echo", 0x111, 1); // 0x00537f99; 0x0060d230
            g_pEverQuest->dsp_chat(" 66 - Chat Channel 7 echo", 0x111, 1); // 0x00537f99; 0x0060d214
            g_pEverQuest->dsp_chat(" 67 - Chat Channel 8 echo", 0x111, 1); // 0x00537f99; 0x0060d1f8
            g_pEverQuest->dsp_chat(" 68 - Chat Channel 9 echo", 0x111, 1); // 0x00537f99; 0x0060d1dc
            g_pEverQuest->dsp_chat(" 69 - Chat Channel 10 echo", 0x111, 1); // 0x00537f99; 0x0060d1c0
            return;
        }
        else {
            if (is_number((char*)(secondArg)) != 0) {
                redValue = atoi(secondArg);  // 0x005c67f6
                if (is_number((char*)(thirdArg)) != 0)
                    greenValue = atoi(thirdArg);  // 0x005c67f6
                if (is_number((char*)(fourthArg)) != 0)
                    blueValue = atoi(fourthArg);  // 0x005c67f6
            }
        }

        if ((int)redValue >= 0 && (int)redValue <= 0xff &&
            (int)greenValue >= 0 && (int)greenValue <= 0xff &&
            (int)blueValue >= 0 && (int)blueValue <= 0xff &&
            colorIndex >= 0 && colorIndex <= 0x48) {
            CDisplay::SetUserDefinedColor(colorIndex - 1, redValue, greenValue, blueValue); // 0x004aa40e
            sprintf(userPrefix, "User_%d_", colorIndex);  // 0x005c5f6c; 0x005fdc94

            strcpy(configKey, userPrefix);  // 0x005c63c0
            strcat(configKey, "Red");  // 0x005c63d0; 0x005fdc90
            sprintf(valueBuffer, "%d", redValue);  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA("TextColors", configKey, valueBuffer, ".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8

            strcpy(configKey, userPrefix);  // 0x005c63c0
            strcat(configKey, "Green");  // 0x005c63d0; 0x005fdc7c
            sprintf(valueBuffer, "%d", greenValue);  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA("TextColors", configKey, valueBuffer, ".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8

            strcpy(configKey, userPrefix);  // 0x005c63c0
            strcat(configKey, "Blue");  // 0x005c63d0; 0x005fdc74
            sprintf(valueBuffer, "%d", blueValue);  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA("TextColors", configKey, valueBuffer, ".\\eqclient.ini");  // 0x005fdc84; 0x005fb6d8
            return;
        }
    }

    g_pEverQuest->dsp_chat("Format: /usercolor <number> <red> <green> <blue>", 0x111, 1); // 0x00537f99; 0x0060d090
    g_pEverQuest->dsp_chat("<number> -> 1 to 69", 0x111, 1); // 0x00537f99; 0x0060d07c
    g_pEverQuest->dsp_chat("<red> <green> <blue> -> 0 to 255", 0x111, 1); // 0x00537f99; 0x0060ce8c
    g_pEverQuest->dsp_chat("To reset a user color use /usercolor <number> reset", 0x111, 1); // 0x00537f99; 0x0060d048
    g_pEverQuest->dsp_chat("To display a list of usercolor #'s use /usercolor help", 0x111, 1); // 0x00537f99; 0x0060d010
}
