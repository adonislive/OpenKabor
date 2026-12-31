#include "EQPlayer.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x004f43bc do_servers
// Mac __Z10do_serversP8EQPlayerPc, PPC do_servers__FP8EQPlayerPc; the old label was _servers (the slash command).
extern "C" void __cdecl send_message(int a, int b, char* c, int d, int e);   // 0x0054e51a

class EQPlayer;   // Mac / PPC parameter type of do_servers
// 0x004f43bc
void do_servers(EQPlayer*, char*)
{
    EQPlayer* self = g_pSelf;
    if (self) {
        send_message((int)&g_world, OP_GMServers, (char*)&self->SpawnId, 2, 1);   // 0x0054e51a
    }
}
