// 0x004fa597 /toggletell

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "StringTable.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "Packets.h"   // nameInt

#include "CEverQuest.h"

extern "C" int __cdecl UTF8_stricmp(char*, char*);  // 0x00555d15; UTF8_stricmp
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a

#pragma optimize("y", off)

class EQPlayer;   // Mac / PPC parameter type of do_toggletell
// 0x004fa597
void do_toggletell(EQPlayer* unused_param, char* command_arg)
{
    int zero = 0;  // ESI cache
    nameInt packet;   // the 0x41DE message (its name is not filled)
    char* msg;

    if (UTF8_stricmp(command_arg, g_pStringTable->getString(STR_ON, (bool*)(zero))) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
        packet.value = 1;
        msg = g_pStringTable->getString(STR_TOGGLE_ON, (bool*)(zero)); // 0x007f9490; 0x00550efe
    }
    else if (UTF8_stricmp(command_arg, g_pStringTable->getString(STR_OFF, (bool*)(zero))) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
        packet.value = 0;
        msg = g_pStringTable->getString(STR_TOGGLE_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
    }
    else {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_PLEASE_SPECIFY_IF_YOU_WANT_TO_TURN_TELLS, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }
    g_pEverQuest->dsp_chat(msg); // 0x005380fd
    send_message((int)&g_world, OP_GMToggle, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
}
