
// 0x004f8e8f /deletepetition

#include <string.h>  // strlen (the real C runtime header)
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_PC.h"
extern "C" void send_message(char*, int, char*, int, int);  // 0x0054e51a; cdecl

class EQPlayer;   // Mac / PPC parameter type of do_deletepetition
// 0x004f8e8f
void do_deletepetition(EQPlayer*, char*)
{
    char* str = g_pCharInfo->Name;
    int len = strlen(str);  // 0x005c69d0
    send_message((char*)&g_world, OP_DeletePetitionCommand, str, len + 1, 1);   // 0x0054e51a
}
