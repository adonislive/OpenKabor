#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
#include "EQ_Character.h"
#include "CBuffWindow.h"
// 0x00409334 CBuffWindow_RefreshBuffDisplay
// Zeal hooks this address as "BuffWindow_Refresh" (ui_buff.cpp:188), its hook's name, not a name for the member.

#include "CDisplay.h"
extern "C" char g_0x0062ffe0;  // empty string

extern "C" bool IsValidSpellIndex(int spellId);  // 0x004d79ea; IsValidSpellIndex (__cdecl)

#include "CXStr.h"





#include "CXWnd.h"
#include "CButtonWnd.h"
void CBuffWindow::RefreshBuffDisplay()   // 0x00409334
{
    if (g_pCharInfo == 0) return;

    int i;
    int defaultOpacity;
    int altOpacity;
    unsigned int t = g_pDisplay->GameTimeMs;
    defaultOpacity = UnfadedAlpha;
    altOpacity = (100 - (int)((t % 1000) / 10)) * defaultOpacity / 100;
    i = 0;
    EQ_Spell* spell;

    do {
        if (Buff[i] == 0) goto next;

        if (g_pCharInfo->GetBuff((short)i)->BuffType == 0) goto no_spell;   // 0x004c465a
        if (IsValidSpellIndex(g_pCharInfo->GetBuff((short)i)->SpellId) != 0)   // 0x004d79ea; 0x004c465a
        {
            int spellId = g_pCharInfo->GetBuff((short)i)->SpellId;   // 0x004c465a
            if (spellId < 0 || spellId >= 0xfa0)
                spell = g_pSpellManager->DefaultSpell;
            else
                spell = g_pSpellManager->Spells[spellId];

            if (spell == 0) {
                SetBuffIcon(Buff[i], -1, (int)spell); // 0x00409520
                Buff[i]->SetTooltip((const char*)&g_0x0062ffe0);
                goto next;
            }
            {
                int iconNum = spell->Icon;
                if (iconNum < 0) iconNum = 0;
                SetBuffIcon(Buff[i], iconNum, spell->SpellType); // 0x00409520
                Buff[i]->SetTooltip(spell->Name);

                if (Buff[i]->IsVisible == 0) {
                    Buff[i]->Show(1, 0); // 0x00572310
                    goto next;
                }

                if (g_pCharInfo->GetBuff((short)i)->Ticks > 3)   // 0x004c465a
                {
                    Buff[i]->UnfadedAlpha = (unsigned char)defaultOpacity;
                }
                else if (g_pCharInfo->GetBuff((short)i)->Ticks == -1)   // 0x004c465a
                {
                    Buff[i]->UnfadedAlpha = (unsigned char)defaultOpacity;
                }
                else if (g_pCharInfo->BardCastBard(spell, (unsigned char)(char)g_pCharInfo->Class) != 0 // 0x004c61f1
                        && g_pCharInfo->CalculateSpellDuration(spell, g_pCharInfo->GetBuff((short)i)->CasterLevel, 1) < 4) // 0x004ca746, 0x004c465a
                {
                    Buff[i]->UnfadedAlpha = (unsigned char)defaultOpacity;
                }
                else
                {
                    Buff[i]->UnfadedAlpha = (unsigned char)altOpacity;
                }
                goto next;
            }
        }
    no_spell:
        SetBuffIcon(Buff[i], -1, 0); // 0x00409520
        Buff[i]->SetTooltip((const char*)&g_0x0062ffe0);
    next:
        i++;
    } while (i < 15);
}
