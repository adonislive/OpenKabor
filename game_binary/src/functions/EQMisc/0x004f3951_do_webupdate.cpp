#include "EQPlayer.h"
#include "Packets.h"   // the constants this file now names

// 0x004f3951 do_webupdate
// Mac (__Z12do_webupdateP8EQPlayerPc) and PPC (do_webupdate__FP8EQPlayerPc) name it as our code does; the label said
// _webupdate (the slash command /webupdate).
#include <string.h>  // strlen (the real C runtime header)
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
extern "C" void __cdecl send_message(int a, int b, char* c, int d, int e);   // 0x0054e51a

class EQPlayer;   // Mac / PPC parameter type of do_webupdate
// 0x004f3951
void do_webupdate(EQPlayer*, char*)
{
    EQPlayer* self = g_pSelf;
    if (self) {
        char* name = self->Name;
        int len = strlen(name) + 1;  // 0x005c69d0
        send_message(0x7952fc, OP_WebUpdate, name, len, 1);   // 0x0054e51a; label: g_world's address as a number: as &g_world (this file's first reference to g_world) the build goes 0 of 4; the merged body at 0x570af0 (~CButtonDrawTemplate, CXStr::Empty and the other folded copies) moves to 0x57f0c0 and 310 code symbols move with it (measured 18:58 on a 4-of-4 build with no other file written during the test; the cause is not established)
    }
}
