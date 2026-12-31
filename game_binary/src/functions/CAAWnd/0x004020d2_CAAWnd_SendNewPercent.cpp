
// 0x004020d2 CAAWnd_SendNewPercent
// Our earlier name: WndNotification_AAAction. It sends the AA share of experience ("off" or "on <percent>") as OP_AAAction;
// CAAWnd::WndNotification (0x00401df6) calls it after the less / more experience buttons. SendNewPercent is MMOBUGS's name (EQClasses.cpp); the Mac and PPC builds have no such function.
// Zeal calls this address through a local of its own, SendAaExpRatioToServer (experience.cpp:214-215), not a name for the member.
#include <stdio.h>  // sprintf (the real C runtime header)
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_PC.h"
#include "CAAWnd.h"
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" void __cdecl send_message(void*, int, char*, int, int);   // 0x0054e51a


#pragma optimize("y", off)
void CAAWnd::SendNewPercent()   // 0x004020d2
{
    char formatBuffer[64];
    char messageBuffer[256];

    unsigned char val = (unsigned char)g_pCharInfo->AlternateAdvancementShareOfExpPercent;
    if (!val) {
        sprintf(formatBuffer, "off");  // 0x005c5f6c
    } else {
        sprintf(formatBuffer, "on %d", (int)val);  // 0x005c5f6c
    }
    strcpy(messageBuffer, formatBuffer);  // 0x005c63c0
    send_message(&g_world, OP_AAAction, messageBuffer, 0x100, 1);   // 0x0054e51a; message 0x4214: a 256-byte text command, here "off" or "on <percent>"; the Server reads it as text (Handle_OP_AAAction: "on <percent>", "off", "buy <ability>"), so it has no record
}
#pragma optimize("", on)
