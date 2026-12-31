#include "EQPlayer.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

// 0x0042651f CLootWnd_Deactivate

extern "C" char g_0x007952fc[];   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" void __cdecl send_message(char*, int, char*, int, int);   // 0x0054e51a

#include "CLootWnd.h"
void CLootWnd::Deactivate()   // 0x0042651f
{
    if (IsDone) return;
    EQPlayer* corpse = g_pCorpse;
    if (!corpse) return;
    send_message(g_world, OP_EndLootRequest, (char*)&corpse->SpawnId, 2, 1);   // 0x0054e51a
    IsDone = 1;
}
