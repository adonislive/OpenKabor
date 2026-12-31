#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CCursorAttachment.h"
#include "CSpellBookWnd.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
extern int g_0x006306dc; // last timer
extern "C" int g_0x007d0254; // action counter; C, decided for this address
// 0x00434c05 CSpellBookWnd_GetSpellMemTicksLeft
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void __cdecl send_message(int, int, void*, int, int);  // 0x0054e51a; send_message

#pragma optimize("y", off)

#include "EQ_Character.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"





#include "EQMisc.h"   // g_WaitingForServerAck
#include "Packets.h"   // launchSpellInfo, message 0x4182 out
int CSpellBookWnd::GetSpellMemTicksLeft()   // 0x00434c05
{
    launchSpellInfo pkt;   // message 0x4182: the spell now memorized in this gem

    if (MemorizingSpellIndex == -1) {
        return 0;
    } else {
        int spellId = MemorizingSpellId;
        int ticks = 1;
        EQ_Spell* spell;
        if (spellId < 0 || spellId >= 0xfa0)
            spell = g_pSpellManager->DefaultSpell;
        else
            spell = g_pSpellManager->Spells[spellId];

        EQ_PC* ci = g_pCharInfo;
        int cls = ci->Class;
        int lvl = ci->Level;
        int req = (spell->ClassLevel[cls] - lvl + 5) * 100;
        if (req < 100) req = 100;

        int now = g_pDisplay->GameTimeMs;
        if ((unsigned int)(now - g_0x006306dc) > req) {
            g_0x006306dc = now;

            if (ci->Class == CLASS_BARD) {
                int intVal = (short)(ci)->Int(); // 0x004bb484
                int dexVal = (short)g_pCharInfo->Dex(); // 0x004bb34e
                ticks = (intVal + dexVal) / 30 + 1;
                ci = g_pCharInfo;
            }

            if ((short)(ci)->HasSkill(SKILL_MEDITATE)) { // 0x004b9f08
                ci = g_pCharInfo;
                if (ci->Class == CLASS_BARD && ci->SpawnInfo && ci->SpawnInfo->ActorInfo && ci->SpawnInfo->ActorInfo->AltAdvAbilities[0x7b]) {   // a bard with AA ability 0x7b (+0x3B3)
                    ticks += ticks;
                } else {
                    ticks += 2 + ci->Skill(SKILL_MEDITATE) / 10; // 0x004b8efd
                }
            }

            MemTicksLeft -= ticks;
            if (MemTicksLeft < 0) MemTicksLeft = 0;
            if (MemTicksLeft == 0) {
                ++g_WaitingForServerAck;
                pkt.slot = MemorizingSpellIndex;
                pkt.spell = MemorizingSpellId;
                pkt.type = 1;
                send_message((int)&g_world, OP_MemorizeSpell, &pkt, sizeof(pkt), 1);   // 0x0054e51a
                g_0x006306dc = 0;
                g_pCursorAttachment->Deactivate();
                MemorizingSpellIndex = -1;
                MemorizingSpellId = -1;
                return 0;
            }
        }
        return (MemTicksLeft * 1000) / 0x5c;
    }
}

#pragma optimize("y", on)
