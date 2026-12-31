// CSpellBookWnd - C++ recovery
// All functions use naked asm for byte-identical match

extern "C" {
    void send_message(char*, int, char*, int, int);   // 0x0054e51a
}

// 0x004356a1 CSpellBookWnd_RequestSpellDeletion
extern "C" char g_0x007952fc[];   // g_world (rdplib.h; its globals block says why the type stays)
#pragma optimize("y", off)
#include "CSpellBookWnd.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "Packets.h"   // spellSwap, message 0x424A out
void CSpellBookWnd::RequestSpellDeletion(int spellSlot)   // 0x004356a1
{
    if (spellSlot < 0 || spellSlot >= 0x100) return;
    spellSwap packet;   // message 0x424A: delete the spell in this book slot
    packet.slotB = 0;
    packet.slotA = spellSlot;
    send_message(g_world, OP_DeleteSpell, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
}
#pragma optimize("y", on)
