#include "EQ_Requestor.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // sacrificeMsg, message 0x41EA
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include <string.h>  // strcpy (the real C runtime header)
#include "CConfirmationDialog.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPlayer.h"
// 0x004e1afe msg_sacrifice



extern "C" {
    // each "extern" line below that names a data file is defined there
    extern unsigned char g_0x008092d8;          // is_new_ui (CEverQuest_data.cpp)
    EQPlayer* g_EntityArray[];        // 0x0078c47c; EQP_IDArray

}

void __cdecl msg_sacrifice(sacrificeMsg* msg)   // 0x004e1afe; message 0x41EA
{
    int zero = 0;
    char playerName[64];
    char sacrificeMessage[512];
    EQPlayer* playerEntityId;

    unsigned short spawnId = msg->necroID;
    if (spawnId > 0 && spawnId < 5000)
        playerEntityId = g_EntityArray[spawnId];
    else
        playerEntityId = 0;

    if (playerEntityId == 0)
        strcpy(playerName, "Someone");  // 0x005c63c0; 0x006093d8
    else
        strcpy(playerName, playerEntityId->Name);  // 0x005c63c0
    build_token_string_PARAM((char*)(sacrificeMessage), (int)(STR_WANTS_TO_SACRIFICE_YOU_YOU_GET), playerName, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));

    if (g_bNewUI != 0) {
        if (g_pConfirmationDialog->Activated != 0)   // 0x0063d5d4
            g_pConfirmationDialog->ProcessNo(0x14); // 0x0063d5d4; 0x00416070
        else
            g_pConfirmationDialog->Activate(0x14, 0x36ee80, sacrificeMessage); // 0x0063d5d4; 0x00415a80
    } else {
        if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
            g_pHSlider2->Deactivate();
        if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
            g_pHSlider->Cancelled = 1;
            g_pHSlider->Deactivate();
        }
        if (g_pRequestor != 0 && g_pRequestor->Active == 0 &&
            msg->playerID == g_pSelf->SpawnId) {
            g_pRequestor->RequestType = 0x14;
            g_pRequestor->Activate();
            strcpy(g_pRequestor->Message, sacrificeMessage);  // 0x005c63c0
            g_pRequestor->ExpireTime = g_pDisplay->GameTimeMs + 0x36ee80;
        }
    }
}
