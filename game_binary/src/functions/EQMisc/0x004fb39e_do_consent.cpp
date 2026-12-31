
// 0x004fb39e /consent
#include <string.h>  // strlen (the real C runtime header)
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" void __cdecl send_message(void*, int, char*, int, int);  // 0x0054e51a; send_message
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

class EQPlayer;   // Mac / PPC parameter type of do_consent
// 0x004fb39e
void do_consent(EQPlayer* unused, char* playerName)
{
    if (strlen(playerName)) {  // 0x005c69d0
        int len = strlen(playerName) + 1;  // 0x005c69d0
        send_message(&g_world, OP_Consent, playerName, len, 1);   // 0x0054e51a
    }
}
