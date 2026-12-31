#include "EQ_TextIO.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x00798598[];   // container of the data around 0x00798598
#include <string.h>  // memset (the real C runtime header)

// 0x005389d3 CEverQuest::GetCurrentLanguage
extern "C" unsigned char g_0x008092d8;


#pragma optimize("y", off)
#include "CEverQuest.h"
#include "EQMisc.h"   // g_bNewUI
int CEverQuest::GetCurrentLanguage()   // 0x005389d3
{
    int langList[32];
    if (g_bNewUI) {
        if (!g_pCharInfo) goto fail;
        memset(langList, 0xff, 0x80);  // 0x005c6810
        int i = 0;
        int* p = langList;
        do {
            if (g_pCharInfo->Languages[i] > 0) {
                *p = i;
                p++;
            }
            i++;
        } while (i < 32);
        return langList[(int)g_DefaultLanguage];   // 0x0079859a
    }
    if (g_pTextIO) {
        return (int)g_pTextIO->Languages[(int)g_DefaultLanguage];   // 0x0079859a
    }
    fail:
    return 0;
}
#pragma optimize("y", on)
