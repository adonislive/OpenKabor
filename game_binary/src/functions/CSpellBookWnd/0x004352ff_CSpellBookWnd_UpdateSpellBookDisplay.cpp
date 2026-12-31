#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
extern int g_0x005fe5f4; // best guess: null_FFFFFFFFh_005fe5f4
#include "CBuffWindow.h"
#include "CSpellBookWnd.h"
#include "CButtonWnd.h"
// 0x004352ff CSpellBookWnd_UpdateSpellBookDisplay

extern "C" bool IsValidSpellIndex(int);   // 0x004d79ea
extern "C" int  g_0x0062ffe0;

#include "CXStr.h"

#include "CStaticTextTemplate.h"   // SetText 0x0057e440


// pCharInfo struct: SpellBook short[] at 0x6CC. SpellBook[k+0x33] = *(short*)(base + 0x6CC + (k+0x33)*2)
// = *(short*)(base + k*2 + 0x732). Twin: CSpellBookWnd_DisplaySpellInfo (0x0043525a, same class).

#pragma optimize("y", on)


void CSpellBookWnd::UpdateSpellBookDisplay()   // 0x004352ff
{
    char buf[32];
    char* p = (char*)"%d";   // 0x005fb348

    if (LeftPageNumber != 0) {
        sprintf(buf, p, SpellBookIndex + 1);  // 0x005c5f6c
        LeftPageNumber->SetText((const char*)buf);   // 0x0057e440
    }

    if (RightPageNumber != 0) {
        sprintf(buf, p, SpellBookIndex + 2);  // 0x005c5f6c
        RightPageNumber->SetText((const char*)buf);   // 0x0057e440
    }

    int slotBase   = SpellBookIndex * 8;
    int wIdx       = slotBase + 0x33;
    int counter    = 0x10;
    int i          = 0;

    do {
        if (Spell[i] != 0) {
            if (slotBase < 0x100) {
                int sid = (int)g_pCharInfo->SpellBook[wIdx - 51];
                if (IsValidSpellIndex(sid)) {   // 0x004d79ea
                    sid = (int)g_pCharInfo->SpellBook[wIdx - 51];
                    EQ_Spell* spell;
                    if (sid >= 0 && sid < 0xfa0)
                        spell = g_pSpellManager->Spells[sid];
                    else
                        spell = g_pSpellManager->DefaultSpell;
                    if (spell != 0) {
                        int icon = spell->Icon;
                        if (icon < 0) icon = 0;
                        if (SelectedSpell == slotBase) {
                            g_pBuffWindow->SetBuffIcon(Spell[i], icon, g_0x005fe5f4); // 0x00409520
                            ++g_0x005fe5f4;
                            if (g_0x005fe5f4 > 1) g_0x005fe5f4 = -1;
                        } else {
                            g_pBuffWindow->SetBuffIcon(Spell[i], // 0x00409520
                                         icon, spell->SpellType);
                        }
                        if (SpellName[i] != 0) {
                            CXStr r = SpellName[i]->SetText((const char*)spell->Name);   // 0x0057e440
                        }
                        goto LAB_511;
                    }
                }
            }
            g_pBuffWindow->SetBuffIcon(Spell[i], -1, 0); // 0x00409520
            if (SpellName[i] != 0) {
                CXStr r = SpellName[i]->SetText((const char*)&g_0x0062ffe0);   // 0x0057e440
            }
            Spell[i]->ButtonTemplate.Normal = AnimBase;
        }
LAB_511:
        ++wIdx;
        ++i;
        ++slotBase;
    } while (--counter);
}

#pragma optimize("", on)
