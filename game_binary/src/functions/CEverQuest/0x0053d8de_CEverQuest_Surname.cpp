#include "EQ_Requestor.h"
#include "StringTable.h"   // the constants this file now names

// 0x0053d8de CEverQuest_Surname
#include "CDisplay.h"
#include <string.h>  // strcpy (the real C runtime header)
extern "C" unsigned char g_0x008092d8;
class CConfirmationDialog;

#include "CEverQuest.h"
#include "CConfirmationDialog.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::Surname(char* surname)   // 0x0053d8de
{
    char buf[512];
    build_token_string_PARAM((char*)(buf), (int)(STR_YOUR_LAST_NAME_WILL_BE_IS), surname, 0, 0, 0, 0, 0, 0, 0, 0);
    if (g_bNewUI) {
        if (g_pConfirmationDialog->Activated) return;   // 0x0063d5d4
        strcpy((char*)&g_pConfirmationDialog->Surname, surname);  // 0x0063d5d4; 0x005c63c0
        g_pConfirmationDialog->Activate(0xa, 0x2710, buf); // 0x0063d5d4; 0x00415a80
    } else {
        if (!g_pRequestor) return;
        if (g_pRequestor->Active) return;
        g_pRequestor->RequestType = 0xa;
        g_pRequestor->Activate();
        strcpy(g_pRequestor->Surname, surname);  // 0x005c63c0
        strcpy(g_pRequestor->Message, buf);  // 0x005c63c0
        g_pRequestor->ExpireTime = g_pDisplay->GameTimeMs + 0x2710;
    }
}
