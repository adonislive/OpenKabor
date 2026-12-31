#include <locale.h>  // setlocale (the real C runtime header)
extern int g_0x00622f0c;
extern "C" int g_0x00799770; // best guess: languageId; C, decided for this address

// 0x004a13ba CDisplay_InitEverQuestLocale
#include "CDisplay.h"
extern "C" unsigned char g_0x008092d8;


#include "CEverQuest.h"
#include "EQMisc.h"   // g_bNewUI
#include "EQGfx_Dx8.h"   // t3dInitFontManager, t3dSetCensorship, t3dSetCurrentLanguage

// 0x004a13ba
void CDisplay::InitEverQuestLocale(int localeId)
{
    if (g_bNewUI != 0) {
        t3dInitFontManager();   // 0x007f9bec
    }

    setlocale(2, (const char *)(*(int*)((int)&g_0x00622f0c + localeId * 4)));  // 0x005c87e8

    if (localeId == 0) {
        t3dSetCensorship(localeId);   // 0x007f9a64
        t3dSetCurrentLanguage(localeId);   // 0x007f9bf4
    } else {
        int one = 1;
        if (localeId == one) {
            t3dSetCensorship(one);   // 0x007f9a64
            t3dSetCurrentLanguage(one);   // 0x007f9bf4
        } else if (localeId == 5) {
            t3dSetCensorship(one);   // 0x007f9a64
            t3dSetCurrentLanguage(localeId);   // 0x007f9bf4
        } else if (localeId == 4) {
            t3dSetCensorship(one);   // 0x007f9a64
            t3dSetCurrentLanguage(localeId);   // 0x007f9bf4
        } else if (localeId == 6) {
            t3dSetCensorship(one);   // 0x007f9a64
            t3dSetCurrentLanguage(localeId);   // 0x007f9bf4
        } else if (localeId == 3) {
            t3dSetCensorship(one);   // 0x007f9a64
            t3dSetCurrentLanguage(localeId);   // 0x007f9bf4
        } else if (localeId == 2) {
            t3dSetCensorship(one);   // 0x007f9a64
            t3dSetCurrentLanguage(localeId);   // 0x007f9bf4
        } else {
            goto skip;
        }
    }

skip:
    g_LocaleIndex = localeId;
    g_pEverQuest->LoadStringTables(); // 0x005263c5
}
