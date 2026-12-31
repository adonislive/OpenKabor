#include <string.h>  // strcpy, strlen (the real C runtime header)
#include <time.h>  // time, ctime (the real C runtime header)
extern int g_0x007b9648; // best guess: EQ_ZONE_ID
// 0x005471ae CEverQuest::WhatTimeIsIt


#include "StringTable.h"

typedef char* (__cdecl *CtimeFn)(int*);

#include "CEverQuest.h"
#pragma optimize("y", off)
#include "EQWorldData.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::WhatTimeIsIt()   // 0x005471ae
{
    int t;
    char buf[300];
    int zoneId = StartWorldDisplayZoneIndex;   // 0x007b9648
    if (zoneId == 0xdb || zoneId == 0xdf) {
        strcpy(buf,  // 0x005c63c0
            (char*)(int)g_pStringTable->getString(STR_IN_THIS_PLACE_TIME_HAS_NO, 0)); // 0x007f9490; 0x00550efe
    } else if (g_pEQWorldData->ExpansionZone(zoneId) == 3) { // 0x00523ec1
        strcpy(buf,  // 0x005c63c0
            (char*)(int)g_pStringTable->getString(STR_THE_SUN_DOES_NOT_MOVE_HERE, 0)); // 0x007f9490; 0x00550efe
    } else {
        g_pEQWorldData->CurrentGameTime(buf); // 0x00523c89
    }
    dsp_chat(buf);
    t = time(0);  // 0x005c664d
    build_token_string_PARAM(buf, (int)(STR_EARTH_TIME), (char*)(((CtimeFn)ctime)(&t)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005c788d; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    int len = strlen(buf);  // 0x005c69d0
    buf[len] = 0;
    buf[len - 1] = 0;
    dsp_chat(buf);
}
#pragma optimize("y", on)
