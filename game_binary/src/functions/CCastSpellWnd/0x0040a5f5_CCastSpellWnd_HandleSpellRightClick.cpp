#include "CCastSpellWnd.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_PC.h"
#include "EQMisc.h"   // g_WaitingForServerAck
#include "Packets.h"   // launchSpellInfo, message 0x4182 out
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address

// 0x0040a5f5 CCastSpellWnd_HandleSpellRightClick
// Mac's, PPC's and MMOBUGS's list's name (EQClasses.h:1014); ours: HandleSpellRightClick_MemorizeSpellFromGem.
// It sends the gem's spell to the server in message 0x4182 (OP_MemorizeSpell), type 2. Callers:
// WndNotification 0x0040a32a, CHotButtonWnd::DoHotButtonRightClick 0x00420cc6.
extern "C" bool __cdecl IsValidSpellIndex(int);   // 0x004d79ea
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a

#pragma optimize("y", off)
void CCastSpellWnd::HandleSpellRightClick(int gemSlot)
{
    EQ_PC* pChar = g_pCharInfo;
    int spellId = (int)pChar->MemorizedSpell[gemSlot];
    if (IsValidSpellIndex(spellId) && !g_WaitingForServerAck) {   // 0x004d79ea
        launchSpellInfo pkt;   // message 0x4182, type 2, for this gem
        pkt.slot = gemSlot;
        g_WaitingForServerAck = 1;
        pkt.spell = (int)g_pCharInfo->MemorizedSpell[gemSlot];
        pkt.type = 2;
        send_message((int)&g_world, OP_MemorizeSpell, &pkt, sizeof(pkt), 1);   // 0x0054e51a
    }
}
#pragma optimize("y", on)
