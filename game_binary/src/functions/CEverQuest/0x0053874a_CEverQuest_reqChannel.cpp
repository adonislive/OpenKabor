
// 0x0053874a CEverQuest::reqChannel
extern "C" void __cdecl send_message(int a, int b, int c, int d, int e);   // 0x0054e51a

#include "CEverQuest.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
void CEverQuest::reqChannel()   // 0x0053874a
{
    send_message((int)&g_world, OP_RequestChannel, 0, 0, 1);   // 0x0054e51a
}
