#include "CAAWnd.h"
#include "Packets.h"   // AltTimerMsg, message 0x4214
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include <time.h>  // time (the real C runtime header)
#include "EQMisc.h"   // g_bNewUI
extern int g_0x006ec744; // _timeOffset
// 0x004e15c9 updateAltAdvancementTimers
extern "C" unsigned char g_0x008092d8; // is_new_ui



extern "C" void __cdecl updateAltAdvancementTimers(AltTimerMsg* msg)   // 0x004e15c9; message 0x4214
{
    g_0x006ec744 = time(0) - msg->current_time;  // 0x005c664d
    short messageType = msg->ability;

    if (messageType == 0x3d || messageType == 0x3e || messageType == 0x3f || messageType == 0x40) {
        g_pAltAdvManager->Abilities[0x3d]->LastUsedTime = msg->time_last_used + g_0x006ec744;
        g_pAltAdvManager->Abilities[0x3f]->LastUsedTime = msg->time_last_used + g_0x006ec744;
        g_pAltAdvManager->Abilities[0x3e]->LastUsedTime = msg->time_last_used + g_0x006ec744;
        g_pAltAdvManager->Abilities[0x40]->LastUsedTime = msg->time_last_used + g_0x006ec744;
    }
    else if (messageType == 0x57 || messageType == 0x56) {
        g_pAltAdvManager->Abilities[0x57]->LastUsedTime = msg->time_last_used + g_0x006ec744;
        g_pAltAdvManager->Abilities[0x56]->LastUsedTime = msg->time_last_used + g_0x006ec744;
    }
    else {
        g_pAltAdvManager->Abilities[messageType]->LastUsedTime = msg->time_last_used + g_0x006ec744;
    }

    if (g_bNewUI != 0 && g_pAAWnd != 0) {
        g_pAAWnd->Update();
    }
}
