#include "CBazaarWnd.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

// 0x004075d0 CBazaarWnd_Deactivate

extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a
extern "C" void* __cdecl memset(void*, int, unsigned int);
extern "C" char g_0x007952fc[];   // g_world (rdplib.h; its globals block says why the type stays)

#include "CXWnd.h"


#pragma optimize("y", off)
#pragma function(memset)
void CBazaarWnd::Deactivate()   // 0x004075d0
{
    bazaarCmd packet;   // message 0x4212, type 2: trader mode off
    Activated = 0;
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
    memset(&packet, 0, sizeof(packet));
    packet.type = 2;
    send_message((int)&g_world, OP_Trader, &packet, sizeof(packet), 1);   // 0x0054e51a
}
#pragma intrinsic(memset)
