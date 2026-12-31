#include "CChatWindow.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x00798598[];   // container of the data around 0x00798598
// 0x004fd44a /language

#include <stdlib.h>  // _itoa, atoi (the real C runtime header)
#include <string.h>  // strlen, _stricmp (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" unsigned char g_0x008092d8;   // is_new_ui
extern "C" int g_0x00806154;    // itoa buffer
extern "C" char g_0x005fb6b4;   // "Defaults"
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);    // 0x005e3224 WritePrivateProfileStringA IAT


typedef int (__stdcall *WritePPSFn)(const char*, const char*, const char*, const char*);


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "CChatManager.h"

class EQPlayer;   // Mac / PPC parameter type of do_language
// 0x004fd44a
void do_language(EQPlayer* unused, char* commandArgs)
{
    int languages[32];
    char message[128];
    char numBuf[4];
    int channel = 0x111;
    int count;
    int zero = 0;

    count = zero;
    EQ_PC* charInfo = g_pCharInfo;
    if (charInfo != (EQ_PC*)zero) {
        int* p = languages;
        int i;
        for (i = 0x20; i != 0; i--) {
            *p = -1;
            p++;
        }
        i = 0;
        int* q = languages;
        do {
            if (charInfo->Languages[i] > 0) {
                count++;
                *q = i;
                q++;
            }
            i++;
        } while (i < 0x20);
    }

    if (_stricmp(commandArgs, g_pStringTable->getString(STR_HELP, (bool*)(zero))) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_FORMAT_LANGUAGE, (bool*)(zero)), channel, 1); // 0x007f9490; 0x00550efe
        int i = 0;
        if (zero < count) {
            int* p = languages;
            do {
                int next = i + 1;
                sprintf(message, "%d - %s", next,  // 0x005c5f6c; 0x0060cd60
                    g_pEverQuest->GetLangDesc(*(short*)p)); // 0x0052d997
                g_pEverQuest->dsp_chat(message, channel, 1); // 0x00537f99
                p++;
                i++;
            } while (i < count);
        }
    } else {
        if (strlen(commandArgs) > 0) {  // 0x005c69d0
            int idx = atoi(commandArgs) - 1;  // 0x005c67f6
            if (idx < zero || idx >= count) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_TYPE_LANGUAGE_HELP_FOR_A_LIST, (bool*)(zero)), channel, 1); // 0x007f9490; 0x00550efe
            } else if (g_bNewUI != 0) {
                if ((int)g_pChatManager != zero) {   // 0x0063d5d0
                    ((CChatWindow*)g_pChatManager->GetActiveChatWindow())->DefaultLang = idx;   // 0x0063d5d0; 0x0041114a
                }
            } else {
                g_DefaultLanguage = (short)idx;   // 0x0079859a
                sprintf(numBuf, (const char*)"%d", (short)idx);  // 0x005c5f6c; 0x005fb348
                ((WritePPSFn)((int)WritePrivateProfileStringA))((const char*)&g_0x005fb6b4, // 0x005e3224; cast kept on purpose (measured): without it the expression is not a function (C2064)
                    (const char*)"DefaultLanguage", numBuf, (const char*)".\\eqclient.ini");  // 0x005fc4cc; 0x005fb6d8
            }
        }
    }

    if (g_bNewUI != 0) {
        if ((int)g_pChatManager != zero) {   // 0x0063d5d0
            int w = ((CChatWindow*)g_pChatManager->GetActiveChatWindow())->DefaultLang;   // 0x0063d5d0; 0x0041114a
            build_token_string_PARAM((char*)(message), (int)(STR_CURRENT_LANGUAGE_IS), (char*)(g_pEverQuest->GetLangDesc(*(short*)&languages[w])), (char*)(_itoa(w + 1, (char*)(&g_0x00806154), 10)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x0052d997 */ /* 0x005d65ab */;
        } else {
            message[0] = 0;
            goto do_print;
        }
    } else {
        build_token_string_PARAM((char*)(message), (int)(STR_CURRENT_LANGUAGE_IS), (char*)(g_pEverQuest->GetLangDesc(*(short*)&languages[g_DefaultLanguage])), (char*)(_itoa(g_DefaultLanguage + 1, (char*)(&g_0x00806154), 10)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x0052d997 */ /* 0x005d65ab */;   // 0x0079859a
    }
do_print:
    g_pEverQuest->dsp_chat(message, channel, 1); // 0x00537f99
}
