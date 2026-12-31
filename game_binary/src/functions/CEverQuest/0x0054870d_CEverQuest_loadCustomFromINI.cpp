#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
extern "C" int g_0x00799770; // languageId; C, decided for this address
// 0x0054870d CEverQuest::loadCustomFromINI

extern "C" {
#pragma bss_seg(".datz$007d0300")
extern "C" { char g_0x007d0300; }   // 0x007d0300 zero-fill: placed by its section name
#pragma bss_seg()
}

extern "C" void LoadStringFromCustomIniFile(const char* section, const char* key,   // 0x00437592
                             char* fileBuf, char* out, int size);       // LoadStringFromCustomIniFile


#include "CEverQuest.h"
#include "EQMisc.h"   // EQSOCIAL, g_Socials
extern "C" char g_0x007f67fc[];   // 0x007f67fc
extern "C" char g_0x007f6864[];   // 0x007f6864, its own symbol
extern "C" char g_0x007f69f8[];   // 0x007f69f8 (the block; uses below at offsets into it)
extern "C" char g_0x007f67f8[];   // 0x007f67f8 (the block; uses below at offsets into it)
extern "C" short g_0x007d0264[4];   // g_DoAbilityList (EQMisc.h)
extern "C" short g_0x007d026c[6];   // g_AbilityList (EQMisc.h)
void CEverQuest::loadCustomFromINI(char* p1)   // 0x0054870d
{
    char iniKeyBuffer[128];   // [ebp-144]
    char settingBuffer[256];  // [ebp-400]
    char sectionBuffer[64];   // [ebp-464]
    int slot8;                // loop1 inner counter AND loop2 maxNameLength

    // Loop 1: hot buttons
    {
        char* currentArrayPtr = (char*)0;
        int pageNum = 0;
        do {
            int value = 0;
            int nextPage = pageNum + 1;
            #define buttonNumber slot8
            do {
                buttonNumber = value + 1;
                sprintf(iniKeyBuffer, "Page%dButton%d", nextPage, buttonNumber);  // 0x005c5f6c; 0x00613e6c
                LoadStringFromCustomIniFile("HotButtons", iniKeyBuffer, "*NULL*", settingBuffer, 0x100);   // 0x00437592; 0x00613e58; 0x005fbec0
                if (settingBuffer[0] != '*') {
                    unsigned char type = settingBuffer[0] - 0x41;
                    value = (value + (int)currentArrayPtr) * 4;
                    *(char*)((int)(g_0x007f67fc + 102) + value) = type;   // 0x007f6862
                    if (type > 0)
                        *(short*)((int)g_0x007f6864 + value) = (short)atoi(&settingBuffer[1]);  // 0x005c67f6; 0x007f6864
                }
                value = buttonNumber;
            } while (buttonNumber < 10);
            currentArrayPtr += 10;
            pageNum = nextPage;
        } while ((int)currentArrayPtr < 100);
        #undef buttonNumber
    }

    // Loop 2: socials
    {
        char* currentArrayPtr = (char*)0;
        int pageIndex = 0;
        do {
            int value = 0;
            int pageNumber = pageIndex + 1;
            int buttonNumber;
            do {
                buttonNumber = value + 1;
                sprintf(sectionBuffer, "Page%dButton%d", pageNumber, buttonNumber);  // 0x005c5f6c; 0x00613e6c
                sprintf(iniKeyBuffer, "%sName", sectionBuffer);  // 0x005c5f6c; 0x00613e48
                LoadStringFromCustomIniFile("Socials", iniKeyBuffer, "*NULL*", settingBuffer, 0x100);   // 0x00437592; 0x00613e50; 0x005fbec0
                if (settingBuffer[0] != '*') {
                    #define maxNameLength slot8
                    maxNameLength = 8;
                    if (g_LocaleIndex == 0) maxNameLength = 8;
                    else if (g_LocaleIndex == 1) maxNameLength = 0xf;
                    unsigned int len = (unsigned int)strlen(settingBuffer);  // 0x005c69d0
                    if (len > (unsigned int)maxNameLength)
                        settingBuffer[maxNameLength] = 0;
                    value = (int)(currentArrayPtr + value) * sizeof(EQSOCIAL);   // Left on purpose (measured): the social by its byte offset, computed
                    // once as the binary does; by index (g_Socials[n].Name ...) the object's first code section is 854 bytes, and through
                    // one EQSOCIAL* 867, not 844
                    strcpy(((EQSOCIAL*)((char*)g_Socials + value))->Name, settingBuffer);  // 0x005c63c0
                    sprintf(iniKeyBuffer, "%sColor", sectionBuffer);  // 0x005c5f6c; 0x00613e40
                    LoadStringFromCustomIniFile("Socials", iniKeyBuffer, "*NULL*", settingBuffer, 0x100);   // 0x00437592; 0x00613e50; 0x005fbec0
                    if (settingBuffer[0] != '*')
                        ((EQSOCIAL*)((char*)g_Socials + value))->Color = (char)atoi(settingBuffer);  // 0x005c67f6
                    int j = 0;
                    char* ptr = ((EQSOCIAL*)((char*)g_Socials + value))->Line[0];
                    do {
                        int nextJ = j + 1;
                        sprintf(iniKeyBuffer, "%sLine%d", sectionBuffer, nextJ);  // 0x005c5f6c; 0x00613e34
                        LoadStringFromCustomIniFile("Socials", iniKeyBuffer, "*NULL*", settingBuffer, 0x100);   // 0x00437592; 0x00613e50; 0x005fbec0
                        if (settingBuffer[0] != '*')
                            strcpy(ptr, settingBuffer);  // 0x005c63c0
                        ptr += 0x100;
                        j++;
                    } while (j < 5);
                }
                value = buttonNumber;
            } while (buttonNumber < 0xc);
            currentArrayPtr += 0xc;
            pageIndex = pageNumber;
        } while ((int)currentArrayPtr < 0x78);
    }

    // Loop 3: abilities
    {
        int abilityNum = 0;
        short* ap = g_AbilityList;
        do {
            abilityNum++;
            sprintf(iniKeyBuffer, "Ability%d", abilityNum);  // 0x005c5f6c; 0x00613e28
            LoadStringFromCustomIniFile("Abilities", iniKeyBuffer, "*NULL*", settingBuffer, 0x100);   // 0x00437592; 0x00613e1c; 0x005fbec0
            if (settingBuffer[0] != '*')
                *ap = (short)atoi(settingBuffer);  // 0x005c67f6
            ap++;
        } while ((int)ap < (int)(g_AbilityList + 6));
    }

    // Loop 4: combat skills
    {
        int csNum = 0;
        short* cp = g_DoAbilityList;
        do {
            csNum++;
            sprintf(iniKeyBuffer, "CombatSkill%d", csNum);  // 0x005c5f6c; 0x00613e0c
            LoadStringFromCustomIniFile("CombatSkills", iniKeyBuffer, "*NULL*", settingBuffer, 0x100);   // 0x00437592; 0x00613dfc; 0x005fbec0
            if (settingBuffer[0] != '*')
                *cp = (short)atoi(settingBuffer);  // 0x005c67f6
            cp++;
        } while ((int)cp < (int)(g_DoAbilityList + 4));
    }

    // Final single key
    LoadStringFromCustomIniFile("InspectText", "Text", "*NULL*", settingBuffer, 0x100);   // 0x00437592; 0x00613de8; 0x00613df4; 0x005fbec0
    if (settingBuffer[0] != '*' && settingBuffer[4] != '*')
        strcpy((g_0x007f69f8 + 2), settingBuffer);  // 0x005c63c0; 0x007f69fa
}
