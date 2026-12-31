#include "CCursorAttachment.h"
#include "CCastSpellWnd.h"
#include "EQPlayer.h"
#include "CSpellBookWnd.h"
#include "EQ_PC.h"
#include "EQPMInfo.h"

// 0x0043472e CSpellBookWnd_HandleLeftClickOnSpell
// MMOBUGS's list's name only (EQClasses.h:4170, void HandleLeftClickOnSpell(int); EQClasses.cpp:2690, right before
// HandleRightClickOnSpell, our next function 0x004347a1); Mac and PPC have no such name. Ours: HandleSpellSlotClick; the
// file and label carried WndNotification 0x004345cb's name. A left click on a spell slot: it scribes the cursor's
// scroll into an empty slot, or else starts dragging the spell to memorize it. Caller: WndNotification 0x004345cb.
extern "C" bool __cdecl IsValidSpellIndex(int);  // 0x004d79ea; IsValidSpellIndex






void CSpellBookWnd::HandleLeftClickOnSpell(int slot)   // 0x0043472e
{
    EQPlayer* self = g_pSelf;

    if (self->StandingState != 0x6E) {
        if ((int)self->ActorInfo->Mount == 0)
            return;
    }

    int globalIndex = slot + SpellBookIndex * 8;

    if (g_pCursorAttachment->AttachType == 2) {
        if (!IsValidSpellIndex(   // 0x004d79ea
                (int)(short)g_pCharInfo->SpellBook[globalIndex])) {
            StartSpellScribe(globalIndex); // 0x00434da1
        }
    } else {
        StartSpellMemorizationDrag(globalIndex, Spell[slot]); // 0x004348f8
    }
}
