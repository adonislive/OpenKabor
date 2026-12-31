#include "CCastSpellWnd.h"
#include "CItemDisplayWnd.h"
#include "EQ_PC.h"
// 0x0040a480 CCastSpellWnd_HandleSpellInfoDisplay
// Zeal's name at this address (game_ui.h:1295), also Mac's and MMOBUGS's list's (EQClasses.h:1012); ours:
// DisplaySpellInfoForGemSlot. It shows the item display window with the clicked gem's spell, or closes it if open.
// Zeal (const BasicWnd*) and Mac (CXWnd*) take the window as a pointer; ours has int, as
// CBuffWindow::HandleSpellInfoDisplay 0x00409072 does. Caller: WndNotification 0x0040a32a (twice).

extern "C" bool __cdecl IsValidSpellIndex(int);   // 0x004d79ea



// vtable at offset 0, so pad = 0x13c puts bLocked at 0x140


// 0x0040a480 CCastSpellWnd_HandleSpellInfoDisplay
void CCastSpellWnd::HandleSpellInfoDisplay(int windowId)   // 0x0040a480
{
    for (int i = 0; i < 8; i++) {
        if (windowId == (int)Spell[i]) {
            EQ_PC* pChar = g_pCharInfo;
            int spellId = (int)pChar->MemorizedSpell[i];
            if (!IsValidSpellIndex(spellId)) return;   // 0x004d79ea

            CItemDisplayWnd* pIDW = *(CItemDisplayWnd**)&g_pItemDisplayWnd;
            if (pIDW->IsActivated) {
                pIDW->Deactivate();
            } else {
                pIDW->SetSpell((int)g_pCharInfo->MemorizedSpell[i], 1, -1);   // 0x00425957 (a member call on the window pointer already in ECX)
                (*(CItemDisplayWnd**)&g_pItemDisplayWnd)->Activate();
            }
            return;
        }
    }
}
