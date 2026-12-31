#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
#include "EQ_Character.h"
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x004712ef EQ_Main_drawMemVial
// Mac (__ZN7EQ_Main11drawMemVialEv) and PPC (drawMemVial__7EQ_MainFv) name it; ours was UpdateSpellMemorizationProgress.
// It advances the spell being memorized and sends message 0x4182 when done; its timer g_0x0063b368 is Mac's
// drawMemVial::timeMem, as drawLearnVial 0x00471517 keeps timeLearn. Caller: draw 0x00454aa1.
// member fn, ECX=this (ESI), EBX zero cache, EDI=progressDecrement, FPO.
// m1: 0x004d0c0e (CheckSkillImprove) is a MEMBER of the character (ECX=charInfo), not a free __stdcall.
//     Original +0x016d: fld1; push ecx; fstp [esp]; push 0x1f; call 0x4d0c0e with
//     ECX = [0x7f94e8] loaded at +0x0153 (and hoisted to +0x013d for the other path).

extern "C" int g_0x0079597c;   // spell-gem object*
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void send_message(void*, int, void*, int, int);            // 0x0054e51a (cdecl)
extern "C" __declspec(dllimport) void __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect import ptr
extern int g_0x0063b368;   // lastTimer
extern "C" int g_0x007d0254;  // actionInProgress

#include "EQ_Main.h"

struct DragGem {
};


#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_WaitingForServerAck
#include "Packets.h"   // launchSpellInfo, message 0x4182 out
void EQ_Main::drawMemVial()   // 0x004712ef
{
    launchSpellInfo pkt;   // message 0x4182, type 1: the spell in MemorizeSlot is memorized
    int zero = 0;
    int progressDecrement = 1;
    if (MemorizingSpellId == -1)
        return;

    if (Meditating == zero) {
        if (g_pCharInfo->HasSkill(SKILL_MEDITATE) != 0) { // 0x004b9f08
            Meditating = progressDecrement;
            g_pEQMain->NeedsRedraw = progressDecrement;
        }
    }

    int spellId = MemorizingSpellId;
    EQ_Spell* spell;
    if (spellId < zero || spellId >= 0xfa0)
        spell = g_pSpellManager->DefaultSpell;
    else
        spell = g_pSpellManager->Spells[spellId];

    short memTime = (short)(((unsigned short)spell->ClassLevel[g_pCharInfo->Class]
                            - (unsigned short)g_pCharInfo->Level + 5) * 100);
    if (memTime < 100)
        memTime = 100;

    unsigned int currentTime = g_pDisplay->GameTimeMs;
    unsigned int elapsed = currentTime - (unsigned int)g_0x0063b368;
    if (elapsed > (unsigned int)memTime) {
        g_0x0063b368 = (int)currentTime;
        if (g_pCharInfo->Class == CLASS_BARD) {


            progressDecrement = ((g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Int)() + (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Dex)()) / 0x1e + 1;   // 0x004bb484 Int, 0x004bb34e Dex (definers return int; the caller's short kept)
        }
        if (Meditating != zero) {
            int spawn, actor;
            if (g_pCharInfo->Class == CLASS_BARD
                && (spawn = (int)g_pCharInfo->SpawnInfo) != zero
                && (actor = (int)((EQPlayer*)spawn)->ActorInfo) != zero
                && (char)((EQPMInfo*)actor)->AltAdvAbilities[123] != zero) {
                progressDecrement = progressDecrement * 2;
            } else {
                int skill = g_pCharInfo->Skill(SKILL_MEDITATE); // 0x004b8efd
                progressDecrement = progressDecrement + 2 + skill / 10;
            }
        }
        MemorizeCountdown -= (short)progressDecrement;
    }

    if (MemorizeCountdown < zero)
        MemorizeCountdown = (short)zero;

    short memLeft = MemorizeCountdown;
    if (memLeft == (short)zero) {
        if (Meditating != zero)
            g_pCharInfo->CheckSkillImprove(SKILL_MEDITATE, 1.0f); // 0x004d0c0e
        ++g_WaitingForServerAck;
        pkt.slot = MemorizeSlot;
        pkt.spell = MemorizingSpellId;
        pkt.type = 1;
        send_message(&g_world, OP_MemorizeSpell, &pkt, sizeof(pkt), 1);   // 0x0054e51a
        g_0x0063b368 = zero;
        MemorizingSpellId = -1;
        MemorizeSlot = -1;
        MemorizeCountdown = (short)zero;
        Unknown6327E = (short)zero;
    } else {
        SetRect((void*)(g_0x0079597c + 4), 0xc, 0x143, // 0x005e32b0
                     memLeft + 0xc, 0x14d);
        ((EQ_Image*)(((DragGem*)g_0x0079597c)))->draw(
            (tagRECT*)(ScreenRects[CurrentScreen][384]), 1);
    }
}
