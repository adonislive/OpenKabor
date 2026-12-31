#include <stdlib.h>  // _itoa (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern char g_0x0063dd90; // output buffer

// 0x004cdb0f EQ_Item_ValueSSell  - 411B - __thiscall, RET 8
// ECX = this (EQ_Item*), 2 stack params: float, int
// CFG: 13 branches, 2 loops, 16 calls; SEH=N; float=Y; switch=N; EBP-frame=Y
// Returns the formatted string from sprintf into 0x63dd90 (or empty/zero string)

extern "C" char g_0x0062ffe0;    // EmptyStringValue
extern "C" int g_0x00806154;     // numbuffer1 global



#include "StringTable.h"


#include "EQ_Item.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

// It takes (float, long), as Mac, PPC and MMOBUGS declare it (ours took (float, int)).
char* EQ_Item::ValueSSell(float val, long qty)   // 0x004cdb0f
{
    int zero = 0;
    char* numbuf = (char*)&g_0x00806154;
    if (this->Cost <= zero) {
        return g_pStringTable->getString(STR_ABSOLUTELY_NOTHING, (bool*)(zero)); // 0x007f9490; 0x00550efe
    }
    int remaining = this->ValueSell(val, qty);   // ValueSell 0x004cdac6
    int platinum = remaining / 1000;
    remaining -= platinum * 1000;
    int gold = remaining / 100;
    remaining -= gold * 100;
    int silver = remaining / 10;
    int copper = remaining - silver * 10;

    char platinumText[24];   // [EBP-100]
    char goldText[24];   // [EBP-76]
    char silverText[24];   // [EBP-52]
    char copperText[24];   // [EBP-28]

    if (platinum > 0) {
        build_token_string_PARAM((char*)(platinumText), (int)(STR_PLATINUM), (char*)(_itoa(platinum, numbuf, 10)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x005d65ab */;
    } else {
        strcpy(platinumText, &g_0x0062ffe0);  // 0x005c63c0
    }

    if (gold > 0) {
        build_token_string_PARAM((char*)(goldText), (int)(STR_GOLD), (char*)(_itoa(gold, numbuf, 10)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x005d65ab */;
    } else {
        strcpy(goldText, &g_0x0062ffe0);  // 0x005c63c0
    }

    if (silver > 0) {
        build_token_string_PARAM((char*)(silverText), (int)(STR_SILVER), (char*)(_itoa(silver, numbuf, 10)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x005d65ab */;
    } else {
        strcpy(silverText, &g_0x0062ffe0);  // 0x005c63c0
    }

    if (copper > 0) {
        build_token_string_PARAM((char*)(copperText), (int)(STR_COPPER), (char*)(_itoa(copper, numbuf, 10)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x005d65ab */;
    } else {
        strcpy(copperText, &g_0x0062ffe0);  // 0x005c63c0
    }

    sprintf(&g_0x0063dd90, "%s%s%s%s",  // 0x005c5f6c; 0x005fba38
        platinumText, goldText, silverText, copperText);
    return &g_0x0063dd90;
}
