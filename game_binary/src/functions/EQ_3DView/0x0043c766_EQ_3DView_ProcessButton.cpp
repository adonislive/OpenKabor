#include "EQ_ItemData.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
// 0x0043c766 EQ_3DView_ProcessButton
#include "EQ_Main.h"
extern "C" char g_0x00798734;   // g_needsUIRefresh

#include "EQ_Character.h"

extern "C" bool IsValidSpellIndex(int);  // 0x004d79ea; IsValidSpellIndex (cdecl)

#include "EQ_3DView.h"
#include "EQMisc.h"   // g_ScreenMode
void EQ_3DView::ProcessButton(short buttonType, short buffSlotIndex)   // 0x0043c766
{
    BuffSlot = (short)(*(int*)&buffSlotIndex);
    ButtonType = buttonType;

    _GAMEBUFFINFO* buffEffect = g_pCharInfo->GetBuff((*(int*)&buffSlotIndex)); // 0x004c465a

    EQ_Main* eqMain = g_pEQMain;
    int id;
    InitializeOverlayProperties_t* rect;
    if (g_pEQMain != 0 && g_0x00798734 != 0
        && g_pEQMain->CurrentScreen != 5
        && (g_ScreenMode != 2
            || (rect = &eqMain->AffectWin, rect->Changed = 0, rect->Visible != 0)))
    {
        if (buttonType == 1) {
            if (buffEffect->BuffType != 0) {
                if (IsValidSpellIndex((int)buffEffect->SpellId)) {   // 0x004d79ea
                    short spellId = buffEffect->SpellId;
                    EQ_Spell* spell;
                    id = spellId;
                    if (id < 0 || id >= 4000)
                        spell = g_pSpellManager->DefaultSpell;
                    else
                        spell = g_pSpellManager->Spells[id];
                    if (spell != 0) {
                        g_pItemData->ItemSlot = spellId + 10000;
                        g_pItemData->Activate();
                    }
                }
            }
        }
        else if (buttonType == 0) {
            if (buffEffect->BuffType != 0) {
                if (IsValidSpellIndex((int)buffEffect->SpellId)) {   // 0x004d79ea
                    EQ_Spell* spell;
                    id = (int)buffEffect->SpellId;
                    if (id < 0 || id >= 4000)
                        spell = g_pSpellManager->DefaultSpell;
                    else
                        spell = g_pSpellManager->Spells[id];
                    if (spell != 0) {
                        g_pCharInfo->RemoveMyAffect((*(int*)&buffSlotIndex)); // 0x004d0337
                    }
                }
            }
        }
    }
}
