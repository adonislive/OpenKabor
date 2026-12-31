#include "EQ_Requestor.h"
#include "StringTable.h"   // the constants this file now names
// 0x0053d9bb CEverQuest_Kill
#include "CDisplay.h"
#include <string.h>  // strcpy (the real C runtime header)
extern "C" unsigned char g_0x008092d8;
class CConfirmationDialog;
#pragma optimize("y", off)
#include "CEverQuest.h"
#include "CConfirmationDialog.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::Kill(char* targetName, char* killerName)   // 0x0053d9bb
{
    char confirmMsg[512];
    build_token_string_PARAM((char*)(confirmMsg), (int)(STR_KILL_IS_THIS_CORRECT), targetName, 0, 0, 0, 0, 0, 0, 0, 0);
    if (g_bNewUI) {
        if (g_pConfirmationDialog->Activated) return;   // 0x0063d5d4
        strcpy((char*)&g_pConfirmationDialog->TargetName, targetName);  // 0x0063d5d4; 0x005c63c0
        strcpy((char*)&g_pConfirmationDialog->KillerName, killerName);  // 0x0063d5d4; 0x005c63c0
        g_pConfirmationDialog->Activate(0xd, 0x2710, confirmMsg); // 0x0063d5d4; 0x00415a80
    } else {
        if (!g_pRequestor) return;
        if (g_pRequestor->Active) return;
        g_pRequestor->RequestType = 0xd;
        g_pRequestor->Activate();
        strcpy(g_pRequestor->TargetName, targetName);  // 0x005c63c0
        strcpy(g_pRequestor->KillerName, killerName);  // 0x005c63c0
        strcpy(g_pRequestor->Message, confirmMsg);  // 0x005c63c0
        g_pRequestor->ExpireTime = g_pDisplay->GameTimeMs + 0x2710;
    }
}
#pragma optimize("y", on)
