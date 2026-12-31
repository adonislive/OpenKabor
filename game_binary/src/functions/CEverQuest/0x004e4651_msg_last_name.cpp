#include "EQPlayer.h"
#include "Packets.h"   // chngName, message 0x416E
#include "EQ_PC.h"
// 0x004e4651 msg_last_name
// PPC names it, msg_last_name(const chngName*), the same record; ours was msg_gm_last_name (file
// CDisplay_UpdateNameSprite, the member it calls last, 0x004b0b8c). Message 0x416E (GMLastName).
#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_Main.h"
extern "C" EQPlayer* __cdecl GetPlayerFromName(const char* playerName);   // 0x005081db
#include "CDisplay.h"

void __cdecl msg_last_name(const chngName* msg) {   // 0x004e4651; message 0x416E
    if (g_pCharInfo == 0) return;
    int player = (int)GetPlayerFromName(msg->target);   // 0x005081db
    if (player == 0) return;
    if (msg->changed == 0) return;
    EQ_Main* classicUI = g_pEQMain;
    if (classicUI)
        classicUI->NeedsRedraw = 1;
    const char* name = msg->newname;
    strcpy(((EQPlayer*)player)->LastName, name);  // 0x005c63c0
    if ((short)((EQPlayer*)player)->SpawnId == (short)g_pSelf->SpawnId) {
        strcpy(g_pCharInfo->LastName, name);  // 0x005c63c0
    }
    g_pDisplay->UpdateNameSprite((EQPlayer*)(player)); // 0x004b0b8c
}
