#include <stdlib.h>  // _itoa (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern char g_0x0063dc50; // result buffer
// 0x004cde45 EQ_Item_ValueSRent

extern "C" char g_0x00806154;  // itoa scratch buffer
extern "C" char g_0x0062ffe0;  // default/empty string



#include "StringTable.h"


#include "EQ_Item.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

char* EQ_Item::ValueSRent()   // 0x004cde45
{
    char platBuf[16];
    char goldBuf[16];
    char silverBuf[16];
    char copperBuf[16];
    int origCost = this->Cost;
    int zero = 0;

    this->Cost = origCost / 12;
    if (this->Cost <= zero) {
        this->Cost = origCost;
        return g_pStringTable->getString(STR_0_MONEY, 0); // 0x007f9490; 0x00550efe
    }
    if (this->Platinum() > 0) {   // 0x004cda09
        build_token_string_PARAM((char*)(platBuf), (int)(STR_PLATINUM), (char*)(_itoa(this->Platinum(), &g_0x00806154, 10)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x005d65ab; 0x004cda09 */;
    } else {
        strcpy(platBuf, &g_0x0062ffe0);  // 0x005c63c0
    }
    if (this->Gold() > 0) {   // 0x004cda1f
        build_token_string_PARAM((char*)(goldBuf), (int)(STR_GOLD), (char*)(_itoa(this->Gold(), &g_0x00806154, 10)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x005d65ab; 0x004cda1f */;
    } else {
        strcpy(goldBuf, &g_0x0062ffe0);  // 0x005c63c0
    }
    if (this->Silver() > 0) {   // 0x004cda3d
        build_token_string_PARAM((char*)(silverBuf), (int)(STR_SILVER), (char*)(_itoa(this->Silver(), &g_0x00806154, 10)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x005d65ab; 0x004cda3d */;
    } else {
        strcpy(silverBuf, &g_0x0062ffe0);  // 0x005c63c0
    }
    if (this->Copper() > 0) {   // 0x004cda59
        build_token_string_PARAM((char*)(copperBuf), (int)(STR_COPPER), (char*)(_itoa(this->Copper(), &g_0x00806154, 10)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x005d65ab; 0x004cda59 */;
    } else {
        strcpy(copperBuf, &g_0x0062ffe0);  // 0x005c63c0
    }
    sprintf(&g_0x0063dc50, "%s%s%s%s", platBuf, goldBuf, silverBuf, copperBuf);  // 0x005c5f6c; 0x005fba38
    this->Cost = origCost;
    return &g_0x0063dc50;
}
