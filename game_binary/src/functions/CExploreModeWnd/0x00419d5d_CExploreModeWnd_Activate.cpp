#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include <stdlib.h>  // _itoa (the real C runtime header)
#include "CExploreModeWnd.h"
// 0x00419d5d CExploreModeWnd::Activate
extern "C" int g_0x00806154;     // itoa numbuffer

#include "CXWnd.h"
#include "EQWorldData.h"
#include "CEverQuest.h"

#include "CXStr.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

#define VF virtual void
#undef VF



#pragma optimize("y", off)
void CExploreModeWnd::Activate()   // 0x00419d5d
{
    int zero = 0;
    char tokenBuf[1024];
    char zoneName[512];

    if ((CXWnd*)CharInfoLabel != (CXWnd*)zero) {
        if (g_pSelf != (EQPlayer*)zero) {
            g_pEQWorldData->GetFullZoneName((int)g_pSelf->ZoneId, zoneName); // 0x00523e49

            build_token_string_PARAM((char*)(tokenBuf), (int)(STR_IN_EXPLORE), (char*)(g_pSelf->Name), (char*)(_itoa(g_pSelf->Level, (char*)(&g_0x00806154), 10)), (char*)((const char*)g_pEverQuest->GetClassDesc(g_pSelf->Class)), (char*)(zoneName), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero)) /* 0x005d65ab */ /* 0x0052d5f1 */;

            ((CXWnd*)CharInfoLabel)->SetWindowTextA(CXStr(tokenBuf));
        }
    }

    if ((CXWnd*)ExploreModeWindow3 != (CXWnd*)zero) {
        ((CXWnd*)ExploreModeWindow3)->Bottom(); // 0x00574a40
    }

    Show(1, 1); // 0x00572310
    Activated = 1;
}
#pragma optimize("", on)
