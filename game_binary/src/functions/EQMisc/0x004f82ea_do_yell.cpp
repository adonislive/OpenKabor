
// 0x004f82ea /yell

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); buffer


#include "StringTable.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)


#include "CEverQuest.h"

extern "C" void __cdecl send_message(void*, int, int, int, int);  // 0x0054e51a; send_message

class EQPlayer;   // Mac / PPC parameter type of do_yell
// 0x004f82ea
void do_yell(EQPlayer*, char*)
{
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_YELL_FOR_HELP, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    send_message(&g_world, OP_YellForHelp, 0, 0, 1);   // 0x0054e51a
}
