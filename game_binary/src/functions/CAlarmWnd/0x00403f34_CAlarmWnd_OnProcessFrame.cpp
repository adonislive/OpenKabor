#include "EqSoundManager.h"
#include "StringTable.h"   // the constants this file now names
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <time.h>  // time (the real C runtime header)
extern int g_0x00807df4; // iAlarmHoursSet
extern int g_0x00807e00; // iAlarmMinutesSet
extern int g_0x008090a4; // alarm trigger time
#include "CConfirmationDialog.h"
// 0x00403f34 CAlarmWnd_OnProcessFrame
// __thiscall, RET 0, this preserved in ESI, EBX = zero cache

extern "C" int  g_0x0080640c;     // bAlarmSet (byte at address)
extern "C" int  g_0x00806154;     // hours num buffer
extern "C" int  g_0x008060d4;     // minutes num buffer

extern "C" {
}

#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


#include "CAlarmWnd.h"

// 0x00403f34 (the real virtual, so the vtable slot reaches it)
int CAlarmWnd::OnProcessFrame()   // 0x00403f34
{
    char buf[1024];
    if ((char)g_0x0080640c != 0) {
        if (time(0) > g_AlarmTime) {  // 0x008090a4; 0x005c664d
            g_pEqSoundManager->WavePlay(0x8d, 0); // 0x004d518b
            build_token_string_PARAM((char*)(buf), (int)(STR_YOUR_SESSION_HOURS_AND_MINUTES_HAS), (char*)(_itoa(g_AlarmHours, (char*)(&g_0x00806154), 10)), (char*)(_itoa(g_AlarmMinutes, (char*)(&g_0x008060d4), 10)), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */ /* 0x005d65ab */;   // 0x00807df4; 0x00807e00
            g_pConfirmationDialog->Activate(0x1d, 0, buf); // 0x0063d5d4; 0x00415a80
            *(char*)&g_0x0080640c = 0;
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CXWnd_pat::g_0x00573490())
}
