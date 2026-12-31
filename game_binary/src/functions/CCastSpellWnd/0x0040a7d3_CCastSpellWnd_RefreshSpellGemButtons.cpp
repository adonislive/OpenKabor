#include "CDisplay.h"
#include "CSpellBookWnd.h"
#include "CGaugeWnd.h"
#include "CCastSpellWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x0040a7d3 CCastSpellWnd::RefreshSpellGemButtons

extern "C" bool __cdecl IsValidSpellIndex(int spellId);  // 0x004d79ea; IsValidSpellIndex



#pragma optimize("y", off)
#include "CSpellGemWnd.h"
#include "EQPMInfo.h"
void CCastSpellWnd::RefreshSpellGemButtons()   // 0x0040a7d3
{
    int gemIndex = 0;
    do {
        if (Spell[gemIndex] != 0) {
            CSpellGemWnd* gauge;
            if (IsValidSpellIndex((int)g_pSelf->ActorInfo->CastingSpellId)) {   // 0x004d79ea
                goto BASIC;
            }
            {
                if (!IsValidSpellIndex((int)g_pCharInfo->MemorizedSpell[gemIndex])) goto BASIC;   // 0x004d79ea
                EQPMInfo* actor2 = g_pSelf->ActorInfo;
                unsigned int Timer = g_pDisplay->GameTimeMs;
                if (Timer >= actor2->RecastTimeout[gemIndex]
                    && Timer > actor2->FizzleTimeout) {
                    gauge = Spell[gemIndex];
                    if (gauge->spellicon == -1) {
                        UpdateSpellGems(gemIndex);
                        gauge = Spell[gemIndex];
                        gauge->SetGemTintStage(2); // 0x005a6020
                        goto NEXT;
                    }
                    if (gauge->spellstate != 1) goto NEXT;
                    gauge->SetGemTintStage(2); // 0x005a6020
                    goto NEXT;
                }
            }
        BASIC:
            gauge = Spell[gemIndex];
            if (gauge->spellicon == -1) {
                UpdateSpellGems(gemIndex);
            }
            gauge = Spell[gemIndex];
            gauge->SetGemTintStage(1); // 0x005a6020
        }
    NEXT:
        gemIndex++;
    } while (gemIndex < 8);
}
#pragma optimize("", on)
