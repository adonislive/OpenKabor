
// 0x004f8e67 do_viewpetition
// Mac __Z15do_viewpetitionP8EQPlayerPc, PPC do_viewpetition__FP8EQPlayerPc; the old label was _viewpetition (the slash command).
#include <string.h>  // strlen (the real C runtime header)
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_PC.h"
extern "C" void __cdecl send_message(int a, int b, char* c, int d, int e);   // 0x0054e51a

class EQPlayer;   // Mac / PPC parameter type of do_viewpetition
// 0x004f8e67
void do_viewpetition(EQPlayer*, char*)
{
    char* name = g_pCharInfo->Name;
    int len = strlen(name) + 1;  // 0x005c69d0
    send_message((int)&g_world, OP_PetitionViewPetition, name, len, 1);   // 0x0054e51a
}
