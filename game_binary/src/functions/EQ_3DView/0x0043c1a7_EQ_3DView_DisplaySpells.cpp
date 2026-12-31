#include "EQ_Main2.h"
#include "CDisplay.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x0043c1a7 EQ_3DView_DisplaySpells
// member function (ECX=this, EQ_3DView_v). Ghidra "viewContext" == this.

typedef long LONG;
#include "EQ_Overlay.h"
struct tagRECT { LONG left; LONG top; LONG right; LONG bottom; };
typedef struct tagRECT RECT;
typedef struct tagRECT* LPRECT;

extern "C" __declspec(dllimport) int __stdcall CopyRect(LPRECT dst, const RECT* src); // 0x005e32ac CopyRect
extern "C" __declspec(dllimport) int __stdcall SetRect(LPRECT lprc, int l, int t, int r, int b); // 0x005e32b0 SetRect
extern short g_0x005fea60;   // stored air value (init 0xff)
extern char  g_0x0063aea4;   // g_uiStateFlags (byte)
extern int   g_0x0063aea8;   // stored copy of refresh
extern int   g_0x0063aeac;   // last timer
extern int   g_0x00795a48;   // image ptr
extern int   g_0x00795a4c;   // image ptr
extern int   g_0x00797b64;   // buff icon image ptr


extern "C" char  g_0x00798734;   // g_needsUIRefresh (byte)
extern "C" char  g_0x00798560;   // passed_solo (EQMisc.h)
#include "EQ_Main.h"
extern "C" int   g_0x00795778;   // image ptr
extern "C" int   g_0x00795584;   // image ptr

#include "EQMisc.h"   // EqGetTime 0x004f35e0

__inline EQ_Spell* GetSpellData(int id)
{
    if (id < 0 || id >= 0xfa0) return g_pSpellManager->DefaultSpell;
    return g_pSpellManager->Spells[id];
}

class EQ_PC;

#pragma optimize("s", on)
#include "EQ_3DView.h"
#include "EQ_Character.h"
#include "EQPMInfo.h"
void EQ_3DView::DisplaySpells()   // 0x0043c1a7
{
    int redraw;
    InitializeOverlayProperties_t* uir;
    int maxAir = g_pCharInfo->MaxAirSupply(); // 0x004d064f
    unsigned int now = ((unsigned int)EqGetTime());
    redraw = 0;

    if ((g_0x0063aea4 & 1) == 0) {
        g_0x0063aea8 = (unsigned char)g_0x00798734;
        g_0x0063aea4 |= 1;
    }

    if (IsActive() == 0) return; // 0x0049cdab
    if (passed_solo != 0) return;
    if (passed_tutorial != 0) return;

    if ((unsigned int)(g_pDisplay->GameTimeMs - g_0x0063aeac) > 0x1f4) {
        BlinkToggle ^= 1;
        g_0x0063aeac = g_pDisplay->GameTimeMs;
    }

    {
        unsigned int nr = (unsigned char)g_0x00798734;
        if ((unsigned int)g_0x0063aea8 != nr) {
            redraw = 1;
            g_0x0063aea8 = nr;
            if (g_0x00798734 == 0) {
                int* active = BuffActive;
                for (int k = 0x10; k != 0; k--) { *active = 0; active++; }
            }
        }
    }

    if (g_pEQMain != 0 && g_0x00798734 != 0 && g_pCharInfo != 0) {
        int i = 0;
        int* statePtr = BuffActive;
        for (; i < 0xf; i++, statePtr++) {
            if (g_pCharInfo->GetBuff(i)->BuffType != 0) {   // 0x004c465a
                if (GetSpellData(g_pCharInfo->GetBuff(i)->SpellId) == 0) continue;   // 0x004c465a
                if (*statePtr != 0) continue;
                *statePtr = 1;
                redraw = 1;
            } else {
                if (*statePtr == 0) continue;
                *statePtr = 0;
                redraw = 1;
            }
        }
    }

    if (redraw != 0) goto DO_UPD;
    if (g_ScreenMode != 2) goto NO_UPD;
    uir = &g_pEQMain->AffectWin;
    uir->Changed = 0;
    if (uir->Visible == 0) goto NO_UPD;
DO_UPD:
    UpdateRects(); // 0x0043bec9
NO_UPD:

    {
        EQ_Main* cui = g_pEQMain;
        char e88 = cui->CurrentScreen;
        if ((e88 < 4 || (g_ScreenMode == 2 && e88 == 4)) && cui != 0 && g_0x00798734 != 0) {
            int j = 0;
            int* slotRect = BuffRects[0];
            for (; j < 0xf; j++, slotRect += 4) {
                _GAMEBUFFINFO* eff = g_pCharInfo->GetBuff(j);   // 0x004c465a
                if (eff->BuffType != 0) {
                    EQ_Spell* sd = GetSpellData(eff->SpellId);
                    if (sd != 0 &&
                        ((char)sd->SpellType == 0 || eff->Ticks > 3 || eff->Ticks < 0 ||
                         BlinkToggle != 0 || (char)g_pCharInfo->Class == CLASS_BARD)) {
                        if (g_ScreenMode == 2) {
                            uir = &g_pEQMain->AffectWin;
                            uir->Changed = 0;
                            if (uir->Visible != 0) {
                                InitializeOverlayProperties_t* p1 = &g_pEQMain->AffectWin;
                                p1->Changed = 0;
                                int base = p1->X;
                                InitializeOverlayProperties_t* r2 = &g_pEQMain->AffectWin;
                                r2->Changed = 0;
                                if (slotRect[1] > r2->Y && slotRect[0] > base) {
                                    DrawImage((tagRECT*)(slotRect), sd->BookIcon);
                                    ((EQ_Image*)g_0x00797b64)->draw((tagRECT*)(slotRect), 1);
                                }
                            }
                        } else {
                            DrawImage((tagRECT*)(slotRect), sd->BookIcon);
                            ((EQ_Image*)g_0x00797b64)->draw((tagRECT*)(slotRect), 1);
                        }
                    }
                }
            }
        }
    }

    {
        if (g_0x005fea60 == (short)0xff) {
            g_0x005fea60 = (short)maxAir;
        }
        if (g_0x005fea60 != (short)maxAir) {
            EQ_PC* ci = g_pCharInfo;
            ci->AirSupply =
                (unsigned short)(unsigned char)((((int)ci->AirSupply) * (int)(short)maxAir) / (int)g_0x005fea60);
            g_0x005fea60 = (short)maxAir;
        }
    }

    char breathe = g_pCharInfo->CanIBreathe(); // 0x004c0dab
    if (breathe != 0 || g_pCharInfo->AirSupply >= (short)maxAir) {
        AirBarWidth = (short)0xffff;
        goto LAB_5df;
    }
    {
        RECT displayRect;
        short airLen = (short)((g_pCharInfo->AirSupply * 0x42) /
                               (short)g_pCharInfo->MaxAirSupply()); // 0x004d064f
        if (airLen < 0) airLen = 0;
        if (airLen > 0x42) airLen = 0x42;
        short cur = AirBarWidth;
        if (cur == -1) {
            AirBarWidth = airLen;
        } else {
            if (airLen > cur) cur++;
            else { if (airLen >= cur) goto LAB_54a; cur--; }
            AirBarWidth = cur;
        }
    LAB_54a:
        CopyRect(&displayRect, (const RECT*)BarRect); // 0x005e32ac
        ((EQ_Image*)g_0x00795a48)->draw((tagRECT*)((int*)(&displayRect)), 1);
        SetRect(&displayRect, 0x93, 0x14, 0xd4, 0x19); // 0x005e32b0
        ((EQ_Image*)g_0x00795778)->draw((tagRECT*)((int*)(&displayRect)), 1);
        *(int*)g_0x00795584 = g_pMain2->OverlayHandle;
        SetRect((LPRECT)(g_0x00795584 + 4), 0x1b, 0x152, // 0x005e32b0
            AirBarWidth + 0x1c, 0x157);
        ((EQ_Image*)g_0x00795584)->draw((tagRECT*)((int*)(&displayRect)), 1);
    }

LAB_5df:
    {
        RECT displayRect;
        EQ_Spell* spellData;
        if (g_pSelf != 0) {
            short eff = g_pSelf->ActorInfo->CastingSpellId;
            if (eff != -1) {
                spellData = GetSpellData(eff);
                goto HAVE_SD;
            }
        }
        spellData = 0;
    HAVE_SD:;

        char bv;
        if ((char)g_pCharInfo->Class == CLASS_BARD && (int)g_pSelf->ActorInfo->CastingTimeout == 0)
            bv = 0;
        else
            bv = 1;

        if (g_pCharInfo != 0 && bv != 0 && g_pSelf != 0) {
            int actor;
            unsigned int timeout;
            unsigned int sd14;
            if (spellData != 0
                && (actor = (int)g_pSelf->ActorInfo,
                    timeout = ((EQPMInfo*)actor)->CastingTimeout,
                    now <= timeout)
                && (sd14 = (unsigned int)spellData->CastTime,
                    sd14 > 0 || (int)((EQPMInfo*)actor)->CastingSpellCastTime != 0)) {
                unsigned int dur = ((EQPMInfo*)actor)->CastingSpellCastTime;
                if (dur == 0) dur = sd14;
                short s = (short)((timeout * 0x42 - now * 0x42) / dur);
                if (s < 0) s = 0;
                if (s > 0x42) s = 0x42;
                CastBarWidth = s;
                CopyRect(&displayRect, (const RECT*)BarRect); // 0x005e32ac
                ((EQ_Image*)g_0x00795a4c)->draw((tagRECT*)((int*)(&displayRect)), 1);
                SetRect(&displayRect, 0x93, 0x14, 0x280, 0x1e0); // 0x005e32b0
                ((EQ_Image*)g_0x00795778)->draw((tagRECT*)((int*)(&displayRect)), 1);
                *(int*)g_0x00795584 = g_pMain2->OverlayHandle;
                SetRect((LPRECT)(g_0x00795584 + 4), 0x1b, 0x18b, // 0x005e32b0
                    CastBarWidth + 0x1c, 0x190);
                ((EQ_Image*)g_0x00795584)->draw((tagRECT*)((int*)(&displayRect)), 1);
            } else {
                CastBarWidth = (short)0xffff;
            }
        }
    }
}
