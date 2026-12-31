#include "EQ_Spell.h"
#include "SpellManager.h"
extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4
extern "C" unsigned char g_0x007f67f8[];   // container of the data around 0x007f67f8
#include "CHotButtonWnd.h"
#include "CSpellGemWnd.h"
#include "CPetInfoWnd.h"
#include "CInvSlotWnd.h"
#include "CSocialEditWnd.h"
#include "CActionsWnd.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "CButtonWnd.h"
#include "CInvSlotMgr.h"
// 0x0041fae9 CHotButtonWnd_OnProcessFrame
// __thiscall (this=ECX), SEH via __EH_prolog (local CXStr dtors), /O1 /Gy /GX
// 10-iteration loop over hot buttons; 8-way type dispatch (1,2,3,6,4,5,7,8);
// 0x29-case spell-color switch.

#include "Interlocked.h"

#include "CXWnd.h"
class CXStr;

#include "StringTable.h"
#include "CInvSlot.h"

#include "CXStr.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "EQPMInfo.h"



#include "CDisplay.h"
extern "C" char g_0x007cd844;        // RangeAttackReady
extern "C" short g_0x007d0264[4];     // DoAbilityList
extern "C" short g_0x007d026c[6];     // customKeybindArray
#include "SkillManager.h"
extern "C" unsigned char g_0x007cd7e0[];      // DoAbilityAvailable
extern "C" char g_0x0062ffe0[];      // EmptyStringValue
#include "EQMisc.h"   // EQSOCIAL, g_Socials
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).

extern "C" bool IsValidSpellIndex(int spellId);                          // 0x004d79ea; IsValidSpellIndex


struct RowCol { int row; int col; };

static __inline RowCol splitSocial(int packed)
{
    RowCol rc;
    rc.row = packed / 12;
    rc.col = packed % 12;
    return rc;
}

int CHotButtonWnd::OnProcessFrame()   // 0x0041fae9
{
    char vis = Activated;
    if (vis == 1) {
    CDisplay* tm = g_pDisplay;
    if (tm->GameTimeMs > (unsigned)(Timer + 200)) {
        for (int i = 0; i < 10; i++) {
            CButtonWnd** button = &Button[i];
            if (*button == 0) continue;
            CInvSlotWnd** lp = &InvSlot[i];
            if (*lp == 0) continue;
            CSpellGemWnd** spellGem = &SpellGem[i];
            if (*spellGem == 0) continue;
            if ((unsigned char)((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Type > 0) {   // 0x007f69f6; 0x007f6862
            if (0) {
aaCheck:
                if (g_AltTimerReady == 0) {   // 0x007cd846
aaOn1:
                    (*button)->SetCheck(1); continue; } // 0x00595790
aaOn0:
                (*button)->SetCheck(0); // 0x00595790
                continue;
            }

            (*button)->SetCheck(0); // 0x00595790
            (*button)->TextColor = -1;
            if (((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Type != 5) {   // 0x007f69f6; 0x007f6862
                (*lp)->SetInvSlot(0); // 0x005a7780
                (*lp)->EQType = -1;
                (*lp)->Show(0, 1); // 0x00572310
            }
            if (((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Type != 7) {   // 0x007f69f6; 0x007f6862
                (*spellGem)->Show(0, 1); // 0x00572310
            }
            if (((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Type != 1) {   // 0x007f69f6; 0x007f6862
                (*button)->ButtonTemplate.NormalDecal = 0; (*button)->ButtonTemplate.FlybyDecal = 0; (*button)->ButtonTemplate.PressedDecal = 0; (*button)->ButtonTemplate.PressedFlybyDecal = 0;
            } else {
                (*button)->ButtonTemplate.NormalDecal = g_pActionsWnd->GetCombatBtn(((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id)->ButtonTemplate.NormalDecal;   // 0x007F6862; 0x007f69f6; 0x00403036
                (*button)->ButtonTemplate.FlybyDecal = g_pActionsWnd->GetCombatBtn(((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id)->ButtonTemplate.FlybyDecal;   // 0x007F6862; 0x007f69f6; 0x00403036
                (*button)->ButtonTemplate.PressedDecal = g_pActionsWnd->GetCombatBtn(((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id)->ButtonTemplate.PressedDecal;   // 0x007F6862; 0x007f69f6; 0x00403036
                (*button)->ButtonTemplate.PressedFlybyDecal = g_pActionsWnd->GetCombatBtn(((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id)->ButtonTemplate.PressedFlybyDecal;   // 0x007F6862; 0x007f69f6; 0x00403036
            }

            char ty = ((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Type;   // 0x007f69f6; 0x007f6862
            int abilityId;
            if (ty == 1) {
                int value = ((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6862
                (*button)->SetWindowTextA(g_pActionsWnd->GetCombatBtn(value)->GetWindowTextA());   // 0x00403036
                if (g_PrimaryAttackReady != 0) continue;   // 0x007cd844
                (*button)->SetCheck(1); // 0x00595790
                continue;
            } else if (ty == 2) {
                {
                int value = ((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6862
                value++;
                (*button)->SetWindowTextA(g_pActionsWnd->GetCombatBtn(value + 1)->GetWindowTextA());   // 0x00403036
                short slotId = ((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6862
                if (slotId == -1) continue;
                abilityId = g_DoAbilityList[slotId];
                }
                if (abilityId == -1) continue;
                if (abilityId < 100) {
                    if (SkillDict[abilityId]->AltTimer == 2) goto aaCheck;
                    if (g_DoAbilityAvailable[abilityId] == 0) goto aaOn1;   // 0x007cd7e0
                    goto aaOn0;
                }
                if (abilityId == 0x6f) goto aaCheck;
                if (g_pDisplay->GameTimeMs < g_pSelf->ActorInfo->RecastTimeout[9])
                    { (*button)->SetCheck(1); continue; } // 0x00595790
                (*button)->SetCheck(0); // 0x00595790
                continue;
            } else if (ty == 3) {
                {
                int value = ((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6862
                (*button)->SetWindowTextA(g_pActionsWnd->GetAbilityBtn(value)->GetWindowTextA());   // 0x00402fda
                short slotId = ((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6862
                if (slotId == -1) continue;
                abilityId = g_AbilityList[slotId];
                }
abil:
                if (abilityId == -1) continue;
                if (abilityId < 100) {
                    if (SkillDict[abilityId]->AltTimer == 2) goto aaCheck;
                    if (g_DoAbilityAvailable[abilityId] == 0) { (*button)->SetCheck(1); continue; } // 0x007cd7e0; 0x00595790
                    (*button)->SetCheck(0); // 0x00595790
                    continue;
                }
                if (abilityId == 0x6f) goto aaCheck;
                if (g_pDisplay->GameTimeMs < g_pSelf->ActorInfo->RecastTimeout[9])
                    { (*button)->SetCheck(1); continue; } // 0x00595790
                (*button)->SetCheck(0); // 0x00595790
                continue;
            } else if (ty == 6) {
                short value = ((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6862
                if (value <= 5) {
                    (*button)->SetWindowTextA(g_pActionsWnd->GetMenuBtn(value)->GetWindowTextA());   // 0x00403044
                    continue;
                }
                else if (value == 10) {
                    (*button)->SetWindowTextA(CXStr("Spells"));   // 0x005fcc00
                    continue;
                }
                else {
                    (*button)->SetWindowTextA(CXStr("Menu Button"));   // 0x005fd2d4
                    continue;
                }
                continue;
            } else if (ty == 4) {
                short value = ((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6862
                if (value < 0x78) {
                    RowCol rc = splitSocial(value);
                    int socialIndex = rc.col + rc.row * 12;
                    (*button)->SetWindowTextA(CXStr(g_Socials[socialIndex].Name));
                    (*button)->TextColor = g_pSocialEditWnd->GetSocialTextColor(g_Socials[socialIndex].Color); // 0x004330d3
                    continue;
                }
                {
                CXStr keyStr;
                int aaIdx = value - 0x78;
                if (aaIdx > 0 && aaIdx < 0xe3) {
                    AltAdvEntry* entry = g_pAltAdvManager->Abilities[(short)aaIdx];
                    if (entry->ShortLabel1Id > 0) {
                        keyStr = g_pStringTable->getString(entry->ShortLabel1Id, 0); // 0x007f9490; 0x00550efe
                    }
                    if (g_pAltAdvManager->Abilities[(short)aaIdx]->ShortLabel2Id > 0) {
                        keyStr += " ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fbefc
                        int lvl = g_pAltAdvManager->Abilities[(short)aaIdx]->ShortLabel2Id;
                        keyStr += (const char*)g_pStringTable->getString(lvl, 0);   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
                    }
                    (*button)->SetWindowTextA(keyStr);
                    if ((char)g_pCharInfo->SpawnInfo->ActorInfo->AltAdvAbilities[aaIdx] == 0) {
                        (*button)->SetCheck(1); // 0x00595790
                    } else if (g_pAltAdvManager->Abilities[(short)aaIdx]->ReuseTimer > 0) {
                        int timeRem;
                        g_pAltAdvManager->IsAbilityReady(g_pCharInfo, &aaIdx, &timeRem); // 0x004b755b
                        if (timeRem > 0) (*button)->SetCheck(1); // 0x00595790
                    } else {
                        (*button)->SetCheck(0); // 0x00595790
                    }
                }
                }
                continue;
            } else if (ty == 5) {
                if (*lp == 0) continue;
                short value = ((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6862
                CInvSlot* foundSlot = (CInvSlot*)g_pInvSlotMgr->FindInvSlot(value); // 0x0063d6b4; 0x00423010
                if (foundSlot != 0) {
                    (*lp)->SetInvSlot(foundSlot); // 0x005a7780
                    (*lp)->EQType = value;
                    (*lp)->Quantity = foundSlot->InvSlotWnd->Quantity;
                    (*lp)->Background = foundSlot->InvSlotWnd->Background;
                    (*lp)->SubTexture = foundSlot->TextureAnimation;
                    (*lp)->Show(1, 0); // 0x00572310
                    (*button)->SetWindowTextA(CXStr(g_0x0062ffe0));
                    (*button)->SetCheck(1); // 0x00595790
                    continue;
                }
                (*lp)->SetInvSlot(0); // 0x005a7780
                (*lp)->EQType = -1;
                (*lp)->Show(0, 1); // 0x00572310
                continue;
            } else if (ty == 7) {
                if (*spellGem == 0) continue;
                int spRel = -1;
                int gcolor = 0xff000000;
                int sv = ((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6862
                int spId = g_pCharInfo->MemorizedSpell[sv];
                if (IsValidSpellIndex(spId)) {   // 0x004d79ea
                    int s2 = g_pCharInfo->MemorizedSpell[sv];
                    EQ_Spell* sd;
                    if (s2 < 0 || s2 >= 4000) sd = g_pSpellManager->DefaultSpell;
                    else sd = g_pSpellManager->Spells[s2];
                    spRel = sd->Icon;
                    switch (sd->TargetType) {
                        case 0: case 1: case 5: case 7: case 9: case 0xa: case 0xb:
                        case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11:
                        case 0x12: case 0x13: case 0x14: case 0x1b:
                            gcolor = 0xffde2121; break;
                        case 6: gcolor = 0xffcede29; break;
                        case 8: case 0x15: case 0x16: case 0x17: case 0x1c: case 0x1e:
                            gcolor = (unsigned)sd->AoeDuration < 3000 ? 0xff42de63 : 0xffde7b21; break;
                        case 2: case 4: case 0x18: case 0x19: case 0x1a: case 0x1d: case 0x1f:
                            gcolor = 0xff5242de; break;
                        case 3: case 0x28: case 0x29: gcolor = 0xff9c31de; break;
                    }
                }
                int sehTmp = (*spellGem)->spellicon;
                (*spellGem)->SetSpellIconIndex(spRel); // 0x005a5f60
                (*spellGem)->SetSpellGemTint(gcolor); // 0x005a5fa0
                (*spellGem)->Show(1, 0); // 0x00572310
                if (!IsValidSpellIndex((short)g_pSelf->ActorInfo->CastingSpellId)   // 0x004d79ea
                    && IsValidSpellIndex(g_pCharInfo->MemorizedSpell[sv])   // 0x004d79ea
                    && g_pDisplay->GameTimeMs >= g_pSelf->ActorInfo->RecastTimeout[sv]
                    && g_pDisplay->GameTimeMs > g_pSelf->ActorInfo->FizzleTimeout) {
                    if (sehTmp == -1) {
                        (*spellGem)->SetGemTintStage(2); // 0x005a6020
                    } else {
                        CSpellGemWnd* g = *spellGem;
                        if (g->spellstate == 1) g->SetGemTintStage(2); // 0x005a6020
                    }
                } else {
                    (*spellGem)->SetGemTintStage(1); // 0x005a6020
                }
                (*button)->SetWindowTextA(CXStr(g_0x0062ffe0));
                (*button)->SetCheck(1); // 0x00595790
                continue;
            } else if (ty == 8) {
                int sv = ((HotButtonSlot*)g_HotButtonSlots)[i + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6862
                CXWnd* pb = (CXWnd*)g_pPetInfoWnd->GetButton(sv); // 0x0042d134
                if (pb != 0) {
                    CXStr s8;
                    ((CXStr*)(&s8))->PrintString("Pet %s", pb->GetWindowTextA().operator char*());   // 0x005fcbf0
                    (*button)->SetWindowTextA(s8);
                }
                continue;
            }
            continue;
skip2:
            continue;
            }

            (*button)->SetWindowTextA(CXStr(g_0x0062ffe0));
            (*button)->SetCheck(1); // 0x00595790
            (*button)->ButtonTemplate.NormalDecal = 0; (*button)->ButtonTemplate.FlybyDecal = 0; (*button)->ButtonTemplate.PressedDecal = 0; (*button)->ButtonTemplate.PressedFlybyDecal = 0;
            (*lp)->SetInvSlot(0); // 0x005a7780
            (*lp)->EQType = -1;
            (*lp)->Show(0, 1); // 0x00572310
            (*spellGem)->SetSpellIconIndex(-1); // 0x005a5f60
            (*spellGem)->Show(0, 1); // 0x00572310
        }
        Timer = (*(CDisplay**)0x007f9510)->GameTimeMs;  // left on purpose (measured): the CDisplay global by its literal address -- read through the g_0x007f9510 symbol the code changes (2423B, VERIFY FAIL, R402)
    }
    }
    CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in ((CHotButtonWnd_v*)this)->g_0x00573490())
}
