#include "EQPlayer.h"
#include "Packets.h"   // chngName, message 0x40D4
#include "EQ_PC.h"
// 0x004e45eb msg_grant_title
// PPC names it, msg_grant_title(const chngName*), the same record; ours was msg_change_name (file EQPlayer_get_player,
// the old name of its callee GetPlayerFromName 0x005081db). Message 0x40D4 (SetTitle).
#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_Main.h"
extern "C" EQPlayer* GetPlayerFromName(const char* playerName);   // 0x005081db

extern "C" void msg_grant_title(const chngName* msg)   // 0x004e45eb; message 0x40D4
{
    if (g_pCharInfo == 0)
        return;
    EQPlayer* result = GetPlayerFromName(msg->target);   // 0x005081db
    if (!result)
        return;
    if (msg->changed == 0)
        return;
    EQ_Main* eqMain = g_pEQMain;
    if (eqMain != 0)
        eqMain->NeedsRedraw = 1;
    EQPlayer* me = g_pSelf;
    if ((short)(result)->SpawnId != (short)(me)->SpawnId)   // result: the spawn found; me: LocalPlayer
        return;
    const char *src = msg->newname;
    char *dst = g_pCharInfo->Unknown0062;
    strcpy(dst, src);  // 0x005c63c0
}
