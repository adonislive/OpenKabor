
// 0x004f62aa /random
// /random [N] or /random [A] [B] -> picks random number, sends to server

#include <string.h>  // strlen (the real C runtime header)
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include <stdlib.h>  // atol (the real C runtime header)

extern "C" void __cdecl send_message(int, int, void*, int, int);  // 0x0054e51a; send_message

#include "CEverQuest.h"


#include "StringTable.h"


class EQPlayer;   // Mac / PPC parameter type of do_random
// 0x004f62aa
void do_random(EQPlayer* unused_param, char* commandString)
{
    char firstWordBuffer[64];
    randomReq packet;   // message 0x41E7
    char* msg;

    char* remainingString = g_pEverQuest->GrabFirstWord(commandString, firstWordBuffer); // 0x00545aae

    if (strlen(remainingString) <= 6 && strlen(firstWordBuffer) <= 6) {  // 0x005c69d0
        int low = atol(remainingString);  // 0x005c676b
        int b = atol(firstWordBuffer);  // 0x005c676b
        if (low >= 0 && b >= 0) {
            int high;
            if (low > b) {
                high = low;
                low = b;
            } else {
                high = b;
            }
            if (high > 0x7d00) {
                msg = g_pStringTable->getString(STR_PLEASE_USE_NUMBERS_32000, 0); // 0x007f9490; 0x00550efe
                g_pEverQuest->dsp_chat(msg); // 0x005380fd
                return;
            }
            packet.low = low;
            packet.high = high;
            send_message((int)&g_world, OP_RandomReq, &packet, sizeof(packet), 1);   // 0x0054e51a
            return;
        }
        msg = g_pStringTable->getString(STR_PLEASE_USE_POSITIVE_NUMBERS, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        return;
    }
    msg = g_pStringTable->getString(STR_PLEASE_USE_SMALLER_NUMBERS, 0); // 0x007f9490; 0x00550efe
    g_pEverQuest->dsp_chat(msg); // 0x005380fd
}
