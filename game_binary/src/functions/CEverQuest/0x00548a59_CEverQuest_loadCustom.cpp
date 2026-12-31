#include "EQ_PC.h"   // the real class
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" unsigned char g_0x007f67f8[];   // container of the data around 0x007f67f8
#include <stdio.h>  // fclose, fopen, fread, fseek, sprintf (the real C runtime header)
#include <string.h>  // strcat, strcmp, strcspn, _strnicmp, strcpy, strncpy (the real C runtime header)
extern char g_0x007914a8; // header buffer
extern int g_0x007914b0; // version field
extern "C" char g_0x008079a4; // input buffer; C, decided for this address
extern char g_0x008079ac;
#include "CActionsWnd.h"
// 0x00548a59 CEverQuest::loadCustom

#include "EQMisc.h"   // EQSOCIAL, g_Socials

extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)

extern "C" short g_0x007d026c[6];   // g_AbilityList (EQMisc.h)
extern "C" short g_0x007d0264[4];   // g_DoAbilityList (EQMisc.h)

char* __cdecl GetCustomIniFilename();   // definer's C++ declaration; 0x00437498
extern "C" int LoadStringFromCustomIniFile(char*, char*, char*, char*, int);  // 0x00437592; LoadStringFromCustomIniFile


#include "CEverQuest.h"

void CEverQuest::loadCustom()   // 0x00548a59
{
    char iniSetting[32];
    char filename[256];
    char buf2[256];

    initCustom();
    EQ_PC* ci = g_pCharInfo;
    if (ci->Deity == DEITY_MNPC) {
        short cls = ci->Class;
        sprintf(filename, "mnpc_%s",g_pEverQuest->GetClassDesc(cls));  // 0x005c5f6c; 0x0052d5f1; 0x00613e84
        strcat(filename, "_");  // 0x005c63d0; 0x00600208 "_"
    } else {
        strcpy(filename, ci->Name);  // 0x005c63c0
        strcat(filename, "_");  // 0x005c63d0; 0x00600208 "_"
    }

    if (_strnicmp(&g_0x008079a4, "eqworld", 7) == 0) {  // 0x005d6660; 0x005fbb6c
        strncpy(buf2, &g_0x008079ac, 3);  // 0x005c6f90
        buf2[3] = 0;
        if (buf2[2] == 0x2e)
            buf2[2] = 0;
    } else {
        int n = ((int)strcspn(&g_0x008079a4, "."));  // 0x005c70c0; 0x005fbb68 "."
        strncpy(buf2, &g_0x008079a4, n);  // 0x005c6f90
        buf2[n] = 0;
    }
    strcat(filename, buf2);  // 0x005c63d0
    strcat(filename, ".opt");  // 0x005c63d0; 0x00612970
    char* customIni = GetCustomIniFilename();   // 0x00437498
    LoadStringFromCustomIniFile("CustomValid", "Valid", "*NULL*", iniSetting, 0x20);   // 0x00437592; 0x00613dd0; 0x00613ddc; 0x005fbec0

    if (iniSetting[0] != 0x2a) {
        loadCustomFromINI(customIni);   // 0x0054870d
    } else {
        int* fp = ((int*)fopen(filename, "rb"));  // 0x005c7486; 0x005fd168
        if (!fp) {
            strcpy(filename, g_pCharInfo->Name);  // 0x005c63c0
            strcat(filename, ".opt");  // 0x005c63d0; 0x00612970
            fp = ((int*)fopen(filename, "rb"));  // 0x005c7486; 0x005fd168
            if (!fp) {
                saveCustom();
                goto done;
            }
        }
        fseek((FILE *)(fp), (long)(0), 0);  // 0x005c7b34
        ((int)fread(&g_0x007914a8, (size_t)(1), (size_t)(12), (FILE *)(fp)));  // 0x005c733e
        if (strcmp(&g_0x007914a8, "optn") == 0 && g_0x007914b0 >= 2) {  // 0x005c6940; 0x00613e7c
            char* cursor = g_HotButtonSlots;   // 0x007f6862
            unsigned char* statePtr = (unsigned char*)g_HotButtonDirty;   // 0x007f67fd
            for (int a = 10; a; a--) {
                for (int b = 10; b; b--) {
                    ((int)fread(cursor, (size_t)(4), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                    *statePtr = 1;
                    cursor = cursor + 4;
                    statePtr = statePtr + 1;
                }
            }
            char (*st2)[12] = g_SocialDirty;
            int row = 0;
            int pg = 0;
            for (int page = 10; page; page--) {
                int rowBase = row;
                int p = pg;
                for (int btn = 12; btn; btn--) {
                    int k = rowBase + 12 - btn;
                    char* flag = &st2[p][12 - btn];
                    ((int)fread(g_Socials[k].Name, (size_t)(9), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                    ((int)fread(g_Socials[k].Line[0], (size_t)(0x3c), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                    ((int)fread(g_Socials[k].Line[1], (size_t)(0x3c), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                    ((int)fread(g_Socials[k].Line[2], (size_t)(0x3c), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                    ((int)fread(g_Socials[k].Line[3], (size_t)(0x3c), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                    ((int)fread(g_Socials[k].Line[4], (size_t)(0x3c), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                    ((int)fread(&g_Socials[k].Color, (size_t)(1), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                    *flag = 1;
                }
                pg = p + 1;
                row = rowBase + 12;
            }
        } else {
            fseek((FILE *)(fp), (long)(0), 0);  // 0x005c7b34
            char* dataPtr = g_HotButtonSlots;   // 0x007f6862
            unsigned char* stateArrayPtr = (unsigned char*)g_HotButtonDirty;   // 0x007f67fd
            for (int e = 6; e; e--) {
                unsigned char* statePtr = stateArrayPtr;
                char* cursor = dataPtr;
                for (int f = 6; f; f--) {
                    ((int)fread(cursor, (size_t)(4), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                    *statePtr = 1;
                    cursor = cursor + 4;
                    statePtr = statePtr + 1;
                }
                stateArrayPtr = stateArrayPtr + 10;
                dataPtr = dataPtr + 0x28;
            }
            char* dataPtr2 = g_SocialDirty[0];
            int i = 0;
            for (int g = 12; g; g--) {
                ((int)fread(g_Socials[i].Name, (size_t)(9), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                ((int)fread(g_Socials[i].Line[0], (size_t)(0x3c), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                ((int)fread(g_Socials[i].Line[1], (size_t)(0x3c), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                ((int)fread(g_Socials[i].Line[2], (size_t)(0x3c), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                ((int)fread(g_Socials[i].Line[3], (size_t)(0x3c), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                ((int)fread(g_Socials[i].Line[4], (size_t)(0x3c), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                ((int)fread(&g_Socials[i].Color, (size_t)(1), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                i++;
                char* next = dataPtr2 + 1;
                *dataPtr2 = 1;
                dataPtr2 = next;
            }
        }
        {
            char* cursor = (char*)g_AbilityList;
            for (int e1 = 6; e1; e1--) {
                ((int)fread(cursor, (size_t)(2), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                cursor = cursor + 2;
            }
            cursor = (char*)g_DoAbilityList;
            for (int e2 = 4; e2; e2--) {
                ((int)fread(cursor, (size_t)(2), (size_t)(1), (FILE *)(fp)));  // 0x005c733e
                cursor = cursor + 2;
            }
        }
        ((int)fread(g_InspectMessage, (size_t)(0x100), (size_t)(1), (FILE *)(fp)));  // 0x007F69FA; 0x005c733e
        fclose((FILE *)(fp));  // 0x005c72c1
    }

    {
        char* currentPtr = (char*)g_AbilityList;
        for (int remaining = 6; remaining; remaining--) {
            short entry = *(short*)currentPtr;
            if (entry > -1) {
                if (entry >= 100) {
                    if (g_pCharInfo->Skills[entry] != 0)
                        *(short*)currentPtr |= -1;
                    switch (*(short*)currentPtr - 100) {
                    case 5: case 7: case 11:
                        break;
                    default:
                    lab_ece:
                        *(short*)currentPtr |= -1;
                    }
                } else {
                    if ((short)(g_pCharInfo->*(short (EQ_Character::*)(char))&EQ_Character::HasSkill)(*currentPtr) == 0)   // 0x004b9f08 (re-typed: the caller's char argument kept)
                        goto lab_ece;
                }
            }
            currentPtr = currentPtr + 2;
        }
    }
    {
        char* cursor = (char*)g_DoAbilityList;
        for (int remaining = 4; remaining; remaining--) {
            short entry = *(short*)cursor;
            if (entry > -1) {
                if (entry >= 100) {
                    if (g_pCharInfo->Skills[entry] != 0)
                        *(short*)cursor |= -1;
                    switch (*(short*)cursor - 100) {
                    case 5: case 7: case 11:
                        break;
                    default:
                    lab_f2d:
                        *(short*)cursor |= -1;
                    }
                } else {
                    if ((short)(g_pCharInfo->*(short (EQ_Character::*)(char))&EQ_Character::HasSkill)(*cursor) == 0)   // 0x004b9f08 (re-typed: the caller's char argument kept)
                        goto lab_f2d;
                }
            }
            cursor = cursor + 2;
        }
    }
    {
        short* shortPtr = (short*)(g_HotButtonSlots + 2);   // 0x007f6864
        unsigned char* statePtr = (unsigned char*)g_HotButtonDirty;   // 0x007f67fd
        for (int remaining = 10; remaining; remaining--) {
            for (int innerLoopCounter = 10; innerLoopCounter; innerLoopCounter--) {
                if (*(char*)(shortPtr - 1) == 2 && g_DoAbilityList[*shortPtr] == -1) {
                    *(char*)(shortPtr - 1) = 0;
                    *shortPtr = 0;
                    *statePtr = 1;
                }
                if (*(char*)(shortPtr - 1) == 3 && g_AbilityList[*shortPtr] == -1) {
                    *(char*)(shortPtr - 1) = 0;
                    *shortPtr = 0;
                    *statePtr = 1;
                }
                shortPtr = shortPtr + 2;
                statePtr = statePtr + 1;
            }
        }
    }
    saveCustom();
    if (g_bNewUI != 0)
        (g_pActionsWnd)->UpdateButtonText(); // 0x00402b44
done:
    ;
}
