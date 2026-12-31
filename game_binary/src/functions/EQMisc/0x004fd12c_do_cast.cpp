#include "EQPlayer.h"
#include "EQ_PC.h"
#include <stdlib.h>  // atoi (the real C runtime header)
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
#include "CCastSpellWnd.h"
#include "EQ_Character.h"
// 0x004fd12c /cast
// __cdecl (EQPlayer* unused, char* spellIndexStr) -> void

#include "EQ_Main.h"
extern "C" unsigned char g_0x008092d8;  // is_new_ui
extern "C" int g_0x007d0258;   // g_characterStatusEffect



#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // allowslashcommand 0x004f3cbb
#include "EQPMInfo.h"
int IsPlaying();   // the definer's declaration (?IsPlaying@@YAHXZ, 0x00485184; called with g_pEQMain in ECX through an EQ_Main member pointer)

class EQPlayer;   // Mac / PPC parameter type of do_cast
// 0x004fd12c
void do_cast(EQPlayer* unused, char* spellIndexStr)
{
    if (allowslashcommand() == 0)
        return;

    int slot = atoi(spellIndexStr) - 1;  // 0x005c67f6
    if (slot < 0 || slot > 7) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_FORMAT_CAST_1_8, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        return;
    }

    int zero = 0;
    if (g_bNewUI != zero) {
        g_pCastSpellWnd->HandleSpellLeftClick(slot); // 0x0040a4f5
        return;
    }

    if (g_pEQMain->SpellGemState[slot] == zero &&
        g_pSelf->ActorInfo->CastingSpellId == -1) {
        short ext = g_pCharInfo->MemorizedSpell[slot];
        if (ext == -1)
            return;
        if (g_pEQMain->CursorObject != zero)
            return;
        if (g_WaitingForServerAck != zero)
            return;
        if (g_WaitingForNPC != zero)
            return;
        if ((g_pCharInfo->*(char (EQ_Character::*)(int, short, int, int))&EQ_Character::CastSpell)(slot, ext, 0, -1) == 0)   // 0x004c483b (definer takes int, int, void**, short)
            return;
        int i = 0;
        do {
            if (g_pEQMain->SpellGemState[i] == zero)
                g_pEQMain->SpellGemState[i] = 1;
            g_pEQMain->SpellGemRecastReady[i] = zero;
            i++;
        } while (i < 8);
        return;
    }

    union { int (__cdecl* f)(); int (EQ_Main::*m)(); } u;   // 0x00485184: the definer's free function IsPlaying, called with g_0x007f9574 in ECX as before
    u.f = &::IsPlaying;   // 0x00485184
    if ((g_pEQMain->*u.m)() != 0) {
        g_pCharInfo->StopSpellCast2(0); // 0x004cb4e8
        return;
    }

    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_SPELL_NOT_RECOVERED, 0), 0x108, 1); // 0x007f9490; 0x00550efe
}
