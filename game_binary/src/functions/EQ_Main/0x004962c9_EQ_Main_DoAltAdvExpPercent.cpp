#include "EQ_PC.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
// 0x004962c9 EQ_Main_DoAltAdvExpPercent
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern "C" void __cdecl send_message(int world, int opcode, char* data, int size, int flag);   // 0x0054e51a

#include "StringTable.h"
#include "EQ_Main.h"

#include "CEverQuest.h"


void EQ_Main::DoAltAdvExpPercent(int percentageChange)   // 0x004962c9
{
    int zero = 0;
    char percentageBuffer[64];
    char messageBuffer[256];

    AltAdvWin.Changed = zero;
    if (AltAdvWin.Visible != zero) {
        EQ_PC* CharInfo = g_pCharInfo;
        if (CharInfo != (EQ_PC*)zero) {
            if (CharInfo->Level < 0x33 && percentageChange > zero) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_MUST_BE_AT_LEAST_LEVEL, (bool*)(zero)), 0xd, 1); // 0x007f9490; 0x00550efe
            } else {
                int currentExpPercent = (unsigned char)(CharInfo)->AlternateAdvancementShareOfExpPercent;
                int newExpPercent = currentExpPercent % 10;
                int difference;
                if (percentageChange < zero) {
                    if (currentExpPercent == zero)
                        return;
                    if (newExpPercent != zero)
                        difference = currentExpPercent - newExpPercent;
                    else
                        difference = currentExpPercent - 10;
                } else {
                    if (currentExpPercent == 100)
                        return;
                    if (newExpPercent != zero)
                        difference = currentExpPercent - newExpPercent + 10;
                    else
                        difference = currentExpPercent + 10;
                }
                if (difference != currentExpPercent) {
                    if (difference == zero)
                        sprintf(percentageBuffer, "off");  // 0x005c5f6c; 0x005fb3a0
                    else
                        sprintf(percentageBuffer, "on %d", difference);  // 0x005c5f6c; 0x005fb398
                    strcpy(messageBuffer, percentageBuffer);  // 0x005c63c0
                    send_message((int)&g_world, OP_AAAction, messageBuffer, 0x100, 1);   // 0x0054e51a; message 0x4214: a 256-byte text command, here "off" or "on <percent>" (the formats at 0x005fb3a0 / 0x005fb398); the Server reads it as text (Handle_OP_AAAction: "on <percent>", "off", "buy <ability>"), so it has no record
                }
            }
        }
    }
}
