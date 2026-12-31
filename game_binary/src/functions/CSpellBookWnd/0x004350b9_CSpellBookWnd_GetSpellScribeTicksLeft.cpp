#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
extern int g_0x006306e0; // best guess: CSpellBookWnd_GetSpellScribeTicksLeft_timeLearntimeLearn
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address

// 0x004350b9 CSpellBookWnd_GetSpellScribeTicksLeft
extern "C" void __cdecl send_message(int, int, int, int, int);   // 0x0054e51a



#pragma optimize("y", off)
#include "CSpellBookWnd.h"
#include "EQMisc.h"   // g_WaitingForServerAck
#include "Packets.h"   // launchSpellInfo, message 0x4182 out
int CSpellBookWnd::GetSpellScribeTicksLeft()   // 0x004350b9
{
    if (ScribeIndex == -1) {
        return 0;
    } else {
        int spellId = MemorizingSpellId;
        EQ_Spell* spell;
        if (spellId < 0 || spellId >= 0xFA0) {
            spell = g_pSpellManager->DefaultSpell;
        } else {
            spell = g_pSpellManager->Spells[spellId];
        }
        int cls = g_pCharInfo->Class;
        int lvl = g_pCharInfo->Level;
        int t = (spell->ClassLevel[cls] - lvl + 5) * 100;
        if (t < 100) {
            t = 100;
        }
        int timer = g_pDisplay->GameTimeMs;
        if ((unsigned int)(timer - g_0x006306e0) > (unsigned int)t) {
            g_0x006306e0 = timer;
            ScribeTicksLeft -= 1;
        }
        if (ScribeTicksLeft == 0) {
            g_WaitingForServerAck++;
            launchSpellInfo pkt;   // message 0x4182: the spell now scribed in this book slot (type 0)
            pkt.slot = ScribeIndex;
            pkt.spell = MemorizingSpellId;
            pkt.type = 0;
            send_message((int)&g_world, OP_MemorizeSpell, (int)&pkt, sizeof(pkt), 1);   // 0x0054e51a
            MemorizingSpellId = -1;
            ScribeIndex = -1;
            ScribeTicksLeft = 0;
            g_0x006306e0 = 0;
            return 0;
        }
        return (ScribeTicksLeft * 1000) / 0x5c;
    }
}
#pragma optimize("y", off)
