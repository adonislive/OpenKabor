#include "EQ_Equipment.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
class EQPlayer;
extern int g_0x005fd47c; // "%+d"
#include "CItemDisplayWnd.h"
// 0x004256b7 CItemDisplayWnd_CreateModString  279B
// __stdcall returning CXStr by value (RVO with explicit copy ctor inline)
// 4 declared params: equipment, statValue, tokenId, counter -> RET 0x14 (5 args incl hidden return slot)

#include "Interlocked.h"

extern "C" int g_0x0062ffe0;     // EmptyString global

#include <stdio.h>  // sprintf (the real C runtime header)

#include "EQ_Character.h"



#include "CXStr.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

CXStr CItemDisplayWnd::CreateModString(EQ_Equipment* equipment, int statValue, int tokenId, int* counter)   // 0x004256b7
{
    CXStr local((const char*)&g_0x0062ffe0);

    if (statValue != 0) {
        char buf[64];
        int valueToPrint = statValue;
        if (statValue > 0) {
            unsigned char sk = g_pSelf->SkillUsed(equipment->Skill); // 0x0050ba7e
            valueToPrint = g_pCharInfo->AntiTwinkAdj(equipment, statValue, sk); // 0x004bdbab
        }
        if (valueToPrint == statValue) {
            sprintf(buf, (const char*)&g_0x005fd47c, valueToPrint);  // 0x005c5f6c
        } else {
            sprintf(buf, "<c \"#FF4040\"> %+d </C> (%+d)", valueToPrint, statValue);  // 0x005c5f6c; 0x005fd45c
        }
        char tokenBuf[128];
        build_token_string_PARAM((char*)(tokenBuf), tokenId, (char*)(buf), 0, 0, 0, 0, 0, 0, 0, 0);
        local += (const char*)tokenBuf;
        local += "  ";   // 0x005fd450
        ++(*counter);
    }

    return local;
}
