#include "CSpellBookWnd.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
#include "EQPlayer.h"
// 0x004347a1 CSpellBookWnd_HandleRightClickOnSpell — t1
// Twin: 0x0043441f CSpellBookWnd_Activate. __thiscall, ESI=this.

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)







#include "StringTable.h"


#include "CEverQuest.h"
#include "Packets.h"   // spellSwap, message 0x41CE out

extern "C" bool IsValidSpellIndex(int);                          // 0x004d79ea; IsValidSpellIndex
extern "C" void send_message(int, int, char*, int, int);    // 0x0054e51a; send_message


#pragma optimize("y", on)
#include "EQPMInfo.h"
void CSpellBookWnd::HandleRightClickOnSpell(int slot)   // 0x004347a1
{
    EQPlayer* self = g_pSelf;
    if (self->StandingState != 0x6e) {
        EQPlayer* mount = self->ActorInfo->Mount;
        if (mount == 0) return;
        if (mount->MovementSpeed != 0.0f) return;
    }

    int newSpell = slot + SpellBookIndex * 8;
    int curSel   = SelectedSpell;

    if (newSpell == curSel) {
        SelectedSpell = -1;
        UpdateSpellBookDisplay(); // 0x004352ff
        return;
    }

    if (curSel == -1) {
        SelectedSpell = newSpell;
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_RIGHT_CLICK_ON_ANOTHER_SCRIBE_SLOT, 0), 0xf, 1); // 0x007f9490; 0x00550efe

        int sel = SelectedSpell;
        if (sel < 0 || sel >= 0x100) return;

        int sid = (short)g_pCharInfo->SpellBook[sel];
        if (!IsValidSpellIndex(sid)) return;   // 0x004d79ea

        int sel2 = SelectedSpell;
        int sid2 = (short)g_pCharInfo->SpellBook[sel2];
        EQ_Spell* spell;
        if (sid2 >= 0 && sid2 < 0xfa0)
            spell = g_pSpellManager->Spells[sid2];
        else
            spell = g_pSpellManager->DefaultSpell;

        if (spell == 0) return;
        if ((char)spell->Deleteable == 0) return;

        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_THE_CURRENTLY_SELECTED_SPELL_CAN_BE, 0), 0xf, 1); // 0x007f9490; 0x00550efe
        return;
    }

    // newSpell != curSel and curSel != -1 → swap-spell packet
    spellSwap packet;   // message 0x41CE: swap these two spell book slots
    packet.slotB = newSpell;
    packet.slotA = curSel;
    send_message((int)&g_world, OP_SwapSpell, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
}
#pragma optimize("", on)
