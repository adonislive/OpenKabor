extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" unsigned char g_0x007f67f8[];   // container of the data around 0x007f67f8
extern "C" unsigned char g_0x00799774[];   // container of the data around 0x00799774
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x00548348 CEverQuest::saveCustom
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

extern "C" short g_0x007d026c[6];   // g_AbilityList (EQMisc.h)
extern "C" short g_0x007d0264[4];   // g_DoAbilityList (EQMisc.h)


char* __cdecl GetCustomIniFilename();   // definer's C++ declaration; 0x00437498
void __cdecl SaveToCustomIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x0043751e

#include "CEverQuest.h"
#include "EQMisc.h"   // EQSOCIAL, g_Socials
void CEverQuest::saveCustom()   // 0x00548348
{
    char valueBuffer[256];
    char sectionName[64];
    char keyName[128];

    if (passed_solo != 0 ||
        (g_LeaveWorld == 0 && in_game != 0 && g_ZoneServer == 0))   // 0x00799776, 0x00799777
    {
        GetCustomIniFilename();   // 0x00437498

        int pageIndex = 0;
        do {
            char* currentButton = g_HotButtonSlots + pageIndex * 0x28;   // 0x007f6862
            int buttonIndex = 0;
            do {
                if ((g_HotButtonDirty)[pageIndex * 10 + buttonIndex] == 1) {   // 0x007f67fd
                    sprintf(keyName, "Page%dButton%d", pageIndex + 1, buttonIndex + 1);  // 0x005c5f6c; 0x00613e6c
                    unsigned char t = (unsigned char)*currentButton;
                    if (t > 0) {
                        sprintf(valueBuffer, "%c%d", t + 0x41, *(short*)(currentButton + 2));  // 0x005c5f6c; 0x00613e64
                        SaveToCustomIniFile("HotButtons", keyName, valueBuffer);   // 0x0043751e; 0x00613e58
                    } else {
                        SaveToCustomIniFile("HotButtons", keyName, 0);   // 0x0043751e; 0x00613e58
                    }
                    (g_HotButtonDirty)[pageIndex * 10 + buttonIndex] = 0;   // 0x007f67fd
                }
                buttonIndex++;
                currentButton += 4;
            } while (buttonIndex < 10);
            pageIndex++;
        } while (pageIndex < 10);

        int socialIndex = 0;
        do {
            int socialButtonIndex = 1;
            char* socialStatePtr = g_SocialDirty[socialIndex];
            EQSOCIAL* social = &g_Socials[socialIndex * 12];
            do {
                // Left on purpose (measured): the zero added here takes socialStatePtr's address, which keeps it in its stack slot
                // as eqgame has it; read as *socialStatePtr (or g_SocialDirty[socialIndex][socialButtonIndex - 1]) the frame is 4 bytes larger and
                // the code 2 bytes longer.
                if (*(socialStatePtr + ((char*)&socialStatePtr - (char*)&socialStatePtr)) == 1) {   // g_SocialDirty[socialIndex][socialButtonIndex - 1]
                    if (social->Name[0] != 0) {
                        sprintf(sectionName, "Page%dButton%d", socialIndex + 1, socialButtonIndex);  // 0x005c5f6c; 0x00613e6c
                        sprintf(keyName, "%sName", sectionName);  // 0x005c5f6c; 0x00613e48
                        SaveToCustomIniFile("Socials", keyName, social->Name);   // 0x0043751e; 0x00613e50
                        sprintf(keyName, "%sColor", sectionName);  // 0x005c5f6c; 0x00613e40
                        sprintf(valueBuffer, "%d", social->Color);  // 0x005c5f6c; 0x005fb348
                        SaveToCustomIniFile("Socials", keyName, valueBuffer);   // 0x0043751e; 0x00613e50
                        int lastLine = 0;
                        int lineNum;
                        char* buttonStatePtr = social->Line[0];   // Left on purpose (measured): the lines by a pointer stepped one line (0x100) at a time; as social->Line[lastLine] the object's first code section is 990 bytes, not 965
                        do {
                            lineNum = lastLine + 1;
                            sprintf(keyName, "%sLine%d", sectionName, lineNum);  // 0x005c5f6c; 0x00613e34
                            if (*buttonStatePtr != 0)
                                SaveToCustomIniFile("Socials", keyName, buttonStatePtr);   // 0x0043751e; 0x00613e50
                            else
                                SaveToCustomIniFile("Socials", keyName, 0);   // 0x0043751e; 0x00613e50
                            buttonStatePtr += 0x100;
                            lastLine = lineNum;
                        } while (lineNum < 5);
                    } else {
                        sprintf(sectionName, "Page%dButton%d", socialIndex + 1, socialButtonIndex);  // 0x005c5f6c; 0x00613e6c
                        sprintf(keyName, "%sName", sectionName);  // 0x005c5f6c; 0x00613e48
                        SaveToCustomIniFile("Socials", keyName, 0);   // 0x0043751e; 0x00613e50
                        sprintf(keyName, "%sColor", sectionName);  // 0x005c5f6c; 0x00613e40
                        SaveToCustomIniFile("Socials", keyName, 0);   // 0x0043751e; 0x00613e50
                        int lastLine = 0;
                        int lineNum;
                        do {
                            lineNum = lastLine + 1;
                            sprintf(keyName, "%sLine%d", sectionName, lineNum);  // 0x005c5f6c; 0x00613e34
                            SaveToCustomIniFile("Socials", keyName, 0);   // 0x0043751e; 0x00613e50
                            lastLine = lineNum;
                        } while (lineNum < 5);
                    }
                    *socialStatePtr = 0;
                }
                social++;
                socialButtonIndex++;
                socialStatePtr++;
            } while (socialButtonIndex - 1 < 0xc);
            socialIndex++;
        } while (socialIndex < 10);

        // Left on purpose (measured): the two lists are saved by a pointer walk. g_AbilityList's walk ends at its own end; the
        // g_DoAbilityList walk ends at keybindStart, the register that still holds g_AbilityList's start: g_DoAbilityList + 4 is that
        // same address (the lists are adjacent), and eqgame compares against the register (as g_DoAbilityList + 4 the code is 2 bytes
        // longer; as index loops too).
        short* keybindStart = g_AbilityList;
        int idx = 0;
        short* p = keybindStart;
        do {
            idx++;
            sprintf(keyName, "Ability%d", idx);  // 0x005c5f6c; 0x00613e28
            sprintf(valueBuffer, "%d", *p);  // 0x005c5f6c; 0x005fb348
            SaveToCustomIniFile("Abilities", keyName, valueBuffer);   // 0x0043751e; 0x00613e1c
            p++;
        } while ((int)p < (int)(g_AbilityList + 6));

        int idx2 = 0;
        short* q = g_DoAbilityList;
        do {
            idx2++;
            sprintf(keyName, "CombatSkill%d", idx2);  // 0x005c5f6c; 0x00613e0c
            sprintf(valueBuffer, "%d", *q);  // 0x005c5f6c; 0x005fb348
            SaveToCustomIniFile("CombatSkills", keyName, valueBuffer);   // 0x0043751e; 0x00613dfc
            q++;
        } while ((int)q < (int)keybindStart);   // g_DoAbilityList + 4 (see the label above)

        if (g_InspectMessage[0] != 0)   // 0x007f69fa
            SaveToCustomIniFile("InspectText", "Text", g_InspectMessage);   // 0x0043751e; 0x007f69fa; 0x00613de8; 0x00613df4
        else
            SaveToCustomIniFile("InspectText", "Text", 0);   // 0x0043751e; 0x00613de8; 0x00613df4
        SaveToCustomIniFile("CustomValid", "Valid", "42");   // 0x0043751e; 0x00613dd0; 0x00613ddc; 0x00613de4
    }
}
