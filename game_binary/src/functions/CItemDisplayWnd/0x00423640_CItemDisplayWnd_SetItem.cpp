#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
#include "EQ_Item.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
class EQPlayer;
#include <stdlib.h>  // _itoa (the real C runtime header)
extern const float g_0x005e5ba0;   // 0.1f at 0x005e5ba0 (data placement: eqgame reads this one, not the literal)
#include <string.h>  // memcpy, strcpy (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern const int g_0x005e59e8[]; // slot-bit table (.rdata, const; was spelled as its first element)
extern const int g_0x005e5a40[]; // slot-stringid table (.rdata, const; was spelled as its first element)
extern int g_0x00799764; // global flag (lore display enabled?)
#include "EQ_Character.h"
#include "CItemDisplayWnd.h"
#include "CButtonWnd.h"
// 0x00423640 CItemDisplayWnd_SetItem  -- God of Monster, multi-session build
#include "Interlocked.h"

extern "C" int g_0x0062ffe0;      // EmptyStringValue
extern "C" char g_0x00806154;     // numbuffer1 (shared itoa scratch)
extern "C" char g_0x008060d4;     // numbuffer2 (itoa scratch)
extern "C" char g_0x008060f4;     // numbuffer3 (itoa scratch)
#include "SkillManager.h"
#include "CEverQuest.h"


extern "C" int  UTF8_strupr(char* s, char* buf, int n);            // 0x0055605b
extern "C" bool IsValidSpellIndex(int spellIndex);                      // 0x004d79ea; IsValidSpellIndex

#include "CXStr.h"

__forceinline void EmptyStr(CXStr* p) { if (p->rep) p->FreeRep(p->rep); p->rep = 0; }


#include "StringTable.h"


#include "CTextureAnimation.h"



// EQ_Item / EQ_Item -- fields filled in incrementally from the assembly offsets.
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

int DisplayPCBonus2HDam(EQ_Character* character, EQ_Equipment* item);   // definer's C++ declaration; 0x004f313b



void CItemDisplayWnd::SetItem(EQ_Item* item, char flag)
{
    CXStr status;
    int zero = 0;
    int counter;
    int i;
    // Buffers live in ONE aggregate: member order == frame order (deepest member first).
    // Base -0x6a4, total 0x680 -> b88 ends at -0x24, exactly the original's partition.
    struct Bufs {
        char m6a4[0x100];     // [EBP-0x6a4]  second build_token output
        char m5a4[0x80];      // [EBP-0x5a4]  GetSizeString 0x00425130 output
        char m524[0x400];     // [EBP-0x524]  build_token_string output
        char m124[0x80];      // [EBP-0x124]  spell/effect scratch
        char m_a4[0x1c];      // [EBP-0xa4]   DisplayPCBonus2HDam token output
        char m88[104];        // [EBP-0x88]   FormatCharNameToUppercase output + adjustedDamage tail
    };
    Bufs fb;
    int* adjustedDamagePtr = (int*)(fb.m88 + 100);
#define buf6a4 fb.m6a4
#define buf5a4 fb.m5a4
#define buf524 fb.m524
#define buf124 fb.m124
#define buf_a4 fb.m_a4
#define buf88  fb.m88
#define adjustedDamage (*adjustedDamagePtr)   // the damage after AntiTwinkAdj (set through adjustedDamageSlot below), kept in the frame after FormatCharNameToUppercase's output
#define adjustedDamageSlot (((int*)fb.m88)[25])

    // clear DisplayText (str148) / WindowTitle (str144) -- each site gets its OWN address temp,
    // so &str144 can coalesce with the dying `this` register (orig: `add edi,0x144`).
    EmptyStr(&WindowTitle);
    CXStr* q = &DisplayText;
#define DisplayText (*q)
    EmptyStr(q);

    this->ItemValid = 0;
    if (flag) {
        memcpy(&this->Item, item, 0xe4);  // 0x005c6c50
        this->ItemValid = 1;
    }
    if (item == 0) return;

    this->WindowTitle += (const char*)item->Name;   // CXStr::operator+=(const char*) 0x00577310 // append the item's Name
    counter = 0;

    if (item->Type == 0) {
        if (g_AutoIdentify != 0) {   // 0x00799764
            *q += (const char*)g_pStringTable->getString(STR_LORE_ITEM_DISPLAY, 0);   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
            *q += (const char*)item->LoreName;   // CXStr::operator+=(const char*) 0x00577310
            *q += "<BR>";   // CXStr::operator+=(const char*) 0x00577310 // NEWLINE; 0x005fb35c
            counter = 1;
        }
        {
            CXStr local18;
            local18 = CreateEquipmentStatusString(item);   // 0x004257ce; CXStr::operator=(const CXStr&) 0x00576140 // local18 = CreateEquipmentStatusString(item)
            DisplayText += local18;   // CXStr::operator+=(const CXStr&) 0x005770d0
            DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
            counter++;

            CXStr local1c((const char*)&g_0x0062ffe0);
            i = 0;
            do {
                if (i != 0x10 && i != 0x28 && i != 0x40 &&
                    (item->EquipableSlots & (1 << *(unsigned int*)((char*)g_0x005e59e8 + i)))) {
                    char* s = g_pStringTable->getString(*(unsigned int*)((char*)g_0x005e5a40 + i), 0); // 0x007f9490; 0x00550efe
                    UTF8_strupr(s, buf88, 100);   // 0x0055605b
                    local1c += " ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fbefc
                    local1c += (const char*)buf88;   // CXStr::operator+=(const char*) 0x00577310
                }
                i += 4;
            } while (i < 0x58);

            if ((local1c.rep ? *(int*)(local1c.rep + 8) : 0) != 0) {
                build_token_string_PARAM((char*)(buf524), (int)(STR_SLOT), (char*)(local1c.operator char*()), 0, 0, 0, 0, 0, 0, 0, 0);
                DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;
            }

            // stack-count block (0x42384e)
            if (((EQ_Equipment*)item)->EffectTypeEx == 3 || ((EQ_Equipment*)item)->Skill == 0x15) {
                build_token_string_PARAM((char*)(buf524), (int)(STR_EXPENDABLE_CHARGES), (char*)(_itoa(((EQ_Equipment*)item)->StackCount, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;
            } else {
                if (((EQ_Equipment*)item)->EffectBuffType >= 2 && ((EQ_Equipment*)item)->EffectBuffType <= 4 && (char)(unsigned char)((EQ_Equipment*)item)->MaxCharges > 0) {
                    int sc = ((EQ_Equipment*)item)->StackCount;
                    if (sc > 0) {
                        build_token_string_PARAM((char*)(buf524), (int)(STR_CHARGES), (char*)(_itoa(sc, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                    } else {
                        strcpy(buf524, g_pStringTable->getString(STR_CHARGES_NONE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                    }
                    DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                    DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                    counter++;
                }
            }

            // ItemType==0x14 block (0x42392a): 3 spell-derived stat lines
            if (((EQ_Equipment*)item)->Skill == 0x14) {
                unsigned char cls = g_pCharInfo->Class;
                int mask = 1 << (cls - 1);
                if ((((EQ_Equipment*)item)->Classes & mask) != 0) {
                    int sid = (short)((EQ_Equipment*)item)->SpellIdEx;
                    build_token_string_PARAM((char*)(buf524), (int)(STR_LEVEL_NEEDED), (char*)(_itoa(((sid < 0 || sid >= 0xfa0) ? g_pSpellManager->DefaultSpell : g_pSpellManager->Spells[sid])->ClassLevel[cls], &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                } else {
                    sprintf(buf524, g_pStringTable->getString(STR_LEVEL_NEEDED_CANNOT_USE, 0));  // 0x007f9490; 0x005c5f6c; 0x00550efe
                }
                DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;

                int sid2 = (short)((EQ_Equipment*)item)->SpellIdEx;
                EQ_Spell* spell2 = (sid2 < 0 || sid2 >= 0xfa0) ? g_pSpellManager->DefaultSpell
                                                         : g_pSpellManager->Spells[sid2];
                build_token_string_PARAM((char*)(buf524), (int)(STR_SKILL_ITEM), (char*)(g_pStringTable->getString(SkillDict[spell2->Skill]->nName, 0)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00550efe */;   // 0x007f9490
                DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;

                int sid3 = (short)((EQ_Equipment*)item)->SpellIdEx;
                EQ_Spell* spell3 = (sid3 < 0 || sid3 >= 0xfa0) ? g_pSpellManager->DefaultSpell
                                                         : g_pSpellManager->Spells[sid3];
                build_token_string_PARAM((char*)(buf524), (int)(STR_MANA_COST), (char*)(_itoa(spell3->Mana, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;
            }

            // IsWeapon / SkillUsed block (0x423b05)
            if (((EQ_Equipment*)item)->IsWeapon() != 0 || ((EQ_Equipment*)item)->Skill == 0x1b || ((EQ_Equipment*)item)->Skill == 0x1c) {   // IsWeapon 0x004cd9c2
                int value = (unsigned char)g_pSelf->SkillUsed(((EQ_Equipment*)item)->Skill); // 0x0050ba7e
                if (((EQ_Equipment*)item)->Skill == 0x1b) value = 7;
                if (((EQ_Equipment*)item)->Skill == 0x1c) value = 7;
                if (((EQ_Equipment*)item)->Skill == 0x13) value = 0x33;
                if (value != 0x1c || ((EQ_Equipment*)item)->Skill == 0x2d) {
                    if (((EQ_Equipment*)item)->Skill == 0x23) {
                        build_token_string_PARAM((char*)(buf524), (int)(STR_SKILL_2H_PIERCING_ATK_DELAY), (char*)(_itoa(((EQ_Equipment*)item)->AttackDelay, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                    } else {
                        build_token_string_PARAM((char*)(buf524), (int)(STR_SKILL_ATK_DELAY), (char*)(g_pStringTable->getString(SkillDict[value]->nName, 0)), (char*)(_itoa(((EQ_Equipment*)item)->AttackDelay, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0) /* 0x00550efe */ /* 0x005d65ab */;   // 0x007f9490
                    }
                    DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                    DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                    counter++;
                }
            }

            // ItemType==0x28 (range) / IsInstrument block (0x423c02)
            if (((EQ_Equipment*)item)->Skill == 0x28) {
                int value = (int)g_pSelf->Heading;   // __ftol(Self->fRange)
                strcpy(buf88, (char*)&g_0x0062ffe0);  // 0x005c63c0; strcpy(buf88, EmptyString)
                short w = (short)value;
                if (w >= 0x1e0)
                    strcpy(buf88, g_pStringTable->getString(STR_NORTH, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else if (w > 0x1a0)
                    strcpy(buf88, g_pStringTable->getString(STR_NORTHEAST, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else if (w > 0x160)
                    strcpy(buf88, g_pStringTable->getString(STR_EAST, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else if (w > 0x120)
                    strcpy(buf88, g_pStringTable->getString(STR_SOUTHEAST, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else if (w > 0xe0)
                    strcpy(buf88, g_pStringTable->getString(STR_SOUTH, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else if (w > 0xa0)
                    strcpy(buf88, g_pStringTable->getString(STR_SOUTHWEST, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else if (w > 0x60)
                    strcpy(buf88, g_pStringTable->getString(STR_WEST, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else if (w > 0x20)
                    strcpy(buf88, g_pStringTable->getString(STR_NORTHWEST, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else if (w >= 0)
                    strcpy(buf88, g_pStringTable->getString(STR_NORTH, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                build_token_string_PARAM((char*)(buf524), (int)(STR_THE_COMPASS_POINTS), (char*)(buf88), 0, 0, 0, 0, 0, 0, 0, 0);
                DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;
            } else if (((EQ_Equipment*)item)->IsInstrument() != 0) {   // IsInstrument 0x004cd9fc
                strcpy(buf524, g_pEverQuest->GetItemClassDesc((short)((EQ_Equipment*)item)->BardType));  // 0x005c63c0; 0x0052d7f2
                DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;
            }

            // AC block (0x423d41) -- builds into buf6a4, appended later by the Damage block
            int adjustedAC = 0;
            if (((EQ_Equipment*)item)->ArmorClass != 0) {
                int skill = (unsigned char)g_pSelf->SkillUsed(((EQ_Equipment*)item)->Skill); // 0x0050ba7e
                adjustedAC = g_pCharInfo->AntiTwinkAdj((EQ_Equipment*)(item), ((EQ_Equipment*)item)->ArmorClass, skill); // 0x004bdbab
                build_token_string_PARAM((char*)(buf6a4), (int)(STR_AC_ITEMDISPLAY), (char*)(_itoa(((EQ_Equipment*)item)->ArmorClass, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            }

            // Damage block (0x423daa)
            if (((EQ_Equipment*)item)->Damage > 0) {
                // Damage != 0 (0x423db6) -- FALL-THROUGH arm, matches orig `jbe` to the AC-only block
                int bonus = DisplayPCBonus2HDam(g_pCharInfo, (EQ_Equipment*)item);   // 0x004f313b
                buf_a4[0] = 0;
                if (bonus > 0) {
                    build_token_string_PARAM((char*)(buf_a4), (int)(STR_DMG_BONUS), (char*)(_itoa(bonus, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                }
                int dmgSkill = (unsigned char)g_pSelf->SkillUsed(((EQ_Equipment*)item)->Skill); // 0x0050ba7e
                adjustedDamageSlot = g_pCharInfo->AntiTwinkAdj((EQ_Equipment*)(item), ((EQ_Equipment*)item)->Damage, dmgSkill); // 0x004bdbab
                if (((EQ_Equipment*)item)->ArmorClass != 0) {
                    if (adjustedDamage < (int)((EQ_Equipment*)item)->Damage) {
                        build_token_string_PARAM((char*)(buf524), (int)(STR_DMG_AC_COLORED), (char*)(_itoa(adjustedDamage, &g_0x00806154, 10)), (char*)(_itoa(((EQ_Equipment*)item)->Damage, &g_0x008060d4, 10)), (char*)(buf_a4), (char*)(_itoa(adjustedAC, &g_0x008060f4, 10)), 0, 0, 0, 0, 0) /* 0x005d65ab */ /* 0x005d65ab */ /* 0x005d65ab */;
                    } else {
                        build_token_string_PARAM((char*)(buf524), (int)(STR_DMG_AC_ITEMDISPLAY), (char*)(_itoa(adjustedDamage, &g_0x00806154, 10)), (char*)(buf_a4), (char*)(_itoa(adjustedAC, &g_0x008060d4, 10)), 0, 0, 0, 0, 0, 0) /* 0x005d65ab */ /* 0x005d65ab */;
                    }
                } else {
                    if (adjustedDamage < (int)((EQ_Equipment*)item)->Damage) {
                        build_token_string_PARAM((char*)(buf524), (int)(STR_DMG_COLORED), (char*)(_itoa(adjustedDamage, &g_0x00806154, 10)), (char*)(_itoa(((EQ_Equipment*)item)->Damage, &g_0x008060d4, 10)), (char*)(buf_a4), 0, 0, 0, 0, 0, 0) /* 0x005d65ab */ /* 0x005d65ab */;
                    } else {
                        build_token_string_PARAM((char*)(buf524), (int)(STR_DMG_ITEMDISPLAY), (char*)(_itoa(adjustedDamage, &g_0x00806154, 10)), (char*)(buf_a4), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                    }
                }
                DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;
                sprintf(buf6a4, "%d/%d", ((EQ_Equipment*)item)->Damage, ((EQ_Equipment*)item)->AttackDelay);  // 0x005c5f6c; 0x005fb34c
                build_token_string_PARAM((char*)(buf524), (int)(STR_DMG_ITEMDISPLAY), (char*)(buf6a4), (char*)&g_0x0062ffe0, 0, 0, 0, 0, 0, 0, 0);
            } else {
                // Damage == 0 -> AC-only display (0x423f9a)
                if (((EQ_Equipment*)item)->ArmorClass != 0) {
                    if (adjustedAC < (int)((EQ_Equipment*)item)->ArmorClass) {
                        build_token_string_PARAM((char*)(buf524), (int)(STR_AC_COLORED), (char*)(_itoa(adjustedAC, &g_0x00806154, 10)), (char*)(_itoa(((EQ_Equipment*)item)->ArmorClass, &g_0x008060d4, 10)), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */ /* 0x005d65ab */;
                    } else {
                        build_token_string_PARAM((char*)(buf524), (int)(STR_AC_ITEMDISPLAY), (char*)(_itoa(adjustedAC, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                    }
                    DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                    DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                    counter++;
                }
            }

            // EffectType block (0x42402f) -- switch on field_148, itoa(field_149)
            unsigned char elemDmgType = ((EQ_Equipment*)item)->ElemDmgType;
            if (elemDmgType != 0) {
                unsigned char elemDmgAmount = ((EQ_Equipment*)item)->ElemDmgAmount;
                if (elemDmgAmount != 0) {
                    switch (elemDmgType) {
                    case 1:
                        build_token_string_PARAM((char*)(buf524), (int)(STR_MAGIC_DMG), (char*)(_itoa(elemDmgAmount, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                        break;
                    case 2:
                        build_token_string_PARAM((char*)(buf524), (int)(STR_FIRE_DMG), (char*)(_itoa(elemDmgAmount, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                        break;
                    case 3:
                        build_token_string_PARAM((char*)(buf524), (int)(STR_COLD_DMG), (char*)(_itoa(elemDmgAmount, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                        break;
                    case 4:
                        build_token_string_PARAM((char*)(buf524), (int)(STR_POISON_DMG), (char*)(_itoa(elemDmgAmount, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                        break;
                    case 5:
                        build_token_string_PARAM((char*)(buf524), (int)(STR_DISEASE_DMG), (char*)(_itoa(elemDmgAmount, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                        break;
                    }
                    DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                    DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                    counter++;
                }
            }

            // Race/BodyType block (0x424138) -- tokens 0xbce/0xbcf/0xbd0
            if ((((EQ_Equipment*)item)->BaneDmgBody != 0 || ((EQ_Equipment*)item)->BaneDmgRace != 0) && ((EQ_Equipment*)item)->BaneDmgAmount > 0) {
                buf524[0] = 0;
                if (((EQ_Equipment*)item)->BaneDmgRace != 0 && ((EQ_Equipment*)item)->BaneDmgBody == 0) {
                    build_token_string_PARAM((char*)(buf524), (int)(STR_BANE_DMG_X_X), (char*)(g_pEverQuest->GetRaceDesc(((EQ_Equipment*)item)->BaneDmgRace)), (char*)(_itoa(((EQ_Equipment*)item)->BaneDmgAmount, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0) /* 0x0052db3a */ /* 0x005d65ab */;   // 0x0052db3a
                } else if (((EQ_Equipment*)item)->BaneDmgBody != 0 && ((EQ_Equipment*)item)->BaneDmgRace == 0) {
                    build_token_string_PARAM((char*)(buf524), (int)(STR_BANE_DMG_X_PLUS_X), (char*)(g_pEverQuest->GetBodyTypeDesc(((EQ_Equipment*)item)->BaneDmgBody)), (char*)(_itoa(((EQ_Equipment*)item)->BaneDmgAmount, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0) /* 0x0052d856 */ /* 0x005d65ab */;
                } else if (((EQ_Equipment*)item)->BaneDmgBody != 0 && ((EQ_Equipment*)item)->BaneDmgRace != 0) {
                    build_token_string_PARAM((char*)(buf524), (int)(STR_BANE_DMG_X_X_X), (char*)(g_pEverQuest->GetBodyTypeDesc(((EQ_Equipment*)item)->BaneDmgBody)), (char*)(g_pEverQuest->GetRaceDesc(((EQ_Equipment*)item)->BaneDmgRace)), (char*)(_itoa(((EQ_Equipment*)item)->BaneDmgAmount, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0) /* 0x0052d856 */ /* 0x0052db3a */ /* 0x005d65ab */;   // 0x0052db3a
                }
                DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;
            }

            // SkillMod block (0x424272) -- token 0xbd1
            if (((EQ_Equipment*)item)->SkillModType != 0 && ((EQ_Equipment*)item)->SkillModValue != 0) {
                build_token_string_PARAM((char*)(buf524), (int)(STR_SKILL_MOD), (char*)(g_pStringTable->getString(SkillDict[((EQ_Equipment*)item)->SkillModType]->nName, 0)), (char*)(_itoa(((EQ_Equipment*)item)->SkillModValue, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0) /* 0x00550efe */ /* 0x005d65ab */;   // 0x007f9490
                DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;
            }

            // effects-count loop (0x4242f9) -- token 0xbd2
            {
                int count = 0;
                int i = 0;
                int remaining = 4;
                do {
                    if (((EQ_Equipment*)item)->FactionModId[i] != 0 && ((EQ_Equipment*)item)->FactionModValue[i] > 0) {
                        count++;
                    }
                    i++;
                    remaining--;
                } while (remaining != 0);
                if (count != 0) {
                    sprintf(buf524, g_pStringTable->getString(STR_THIS_ITEM_HAS_A_FACTION_MODIFIER, 0));  // 0x007f9490; 0x005c5f6c; 0x00550efe
                    DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                    DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                    counter++;
                }
            }

            // ModString section (0x424364) -- str144 += CreateModString(item, stat, token, &modCounter)
            int modCounter = 0;
            strcpy(buf524, (char*)&g_0x0062ffe0);  // 0x005c63c0
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->Strength, 0x30a9, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->Dexterity, 0x30aa, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->Stamina, 0x30ab, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->Charisma, 0x30ac, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->Wisdom, 0x30ad, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->Intelligence, 0x30ae, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->Agility, 0x30af, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            if (modCounter > 5) {
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;
                modCounter = 0;
            }
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->Health, 0x30b0, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->Mana, 0x30b1, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            if (modCounter > 0) {
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                counter++;
                modCounter = 0;
            }
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->SaveFire, 0x30b2, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->SaveDisease, 0x30b3, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->SaveCold, 0x30b4, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->SaveMagic, 0x30b5, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            if (counter < 4 && modCounter > 3) {
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
            }
            DisplayText += CreateModString((EQ_Equipment*)item, ((EQ_Equipment*)item)->SavePoison, 0x30b6, &modCounter);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x004256b7
            if (modCounter > 0) {
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
            }
            if (((EQ_Equipment*)item)->RecSkill != 0 || ((EQ_Equipment*)item)->RecLevel != 0 || ((EQ_Equipment*)item)->RequiredLevel != 0) {
                counter = (unsigned char)g_pSelf->SkillUsed(((EQ_Equipment*)item)->Skill); // 0x0050ba7e
                if (((EQ_Equipment*)item)->RecSkill != 0) {
                    if (((EQ_Equipment*)item)->RequiredLevel != 0)
                        build_token_string_PARAM((char*)(buf524), (int)(STR_RECOMMENDED_SKILL_OF_REQUIRED_LEVEL_OF), (char*)(_itoa(((EQ_Equipment*)item)->RecSkill, &g_0x00806154, 10)), (char*)(g_pStringTable->getString(SkillDict[counter]->nName, 0)), (char*)(_itoa(((EQ_Equipment*)item)->RequiredLevel, &g_0x008060d4, 10)), 0, 0, 0, 0, 0, 0);  // 0x007f9490; 0x005d65ab; 0x00550efe
                    else
                        build_token_string_PARAM((char*)(buf524), (int)(STR_RECOMMENDED_SKILL_OF), (char*)(_itoa(((EQ_Equipment*)item)->RecSkill, &g_0x00806154, 10)), (char*)(g_pStringTable->getString(SkillDict[counter]->nName, 0)), 0, 0, 0, 0, 0, 0, 0);  // 0x007f9490; 0x005d65ab; 0x00550efe
                } else {
                    if (((EQ_Equipment*)item)->RequiredLevel != 0 && ((EQ_Equipment*)item)->RecLevel != 0)
                        build_token_string_PARAM((char*)(buf524), (int)(STR_RECOMMENDED_LEVEL_OF_REQUIRED_LEVEL_OF), (char*)(_itoa(((EQ_Equipment*)item)->RecLevel, &g_0x00806154, 10)), (char*)(_itoa(((EQ_Equipment*)item)->RequiredLevel, &g_0x008060d4, 10)), 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                    else if (((EQ_Equipment*)item)->RecLevel != 0)
                        build_token_string_PARAM((char*)(buf524), (int)(STR_RECOMMENDED_LEVEL_OF), (char*)(_itoa(((EQ_Equipment*)item)->RecLevel, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                    else if (((EQ_Equipment*)item)->RequiredLevel != 0)
                        build_token_string_PARAM((char*)(buf524), (int)(STR_REQUIRED_LEVEL_OF), (char*)(_itoa(((EQ_Equipment*)item)->RequiredLevel, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                }
                DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
            }

            // spell/effect block (0x42494f) -- ItemType(field_fd) != 0x14
            if (((EQ_Equipment*)item)->Skill != 0x14) {
                unsigned char stk = ((EQ_Equipment*)item)->EffectBuffType;
                if (stk >= 2 && stk <= 4) {
                    if (IsValidSpellIndex(((EQ_Equipment*)item)->SpellId)) {   // 0x004d79ea
                        buf124[0] = 0;
                        switch (((EQ_Equipment*)item)->EffectTypeEx) {
                        case 0:
                            strcpy(buf124, g_pStringTable->getString(STR_COMBAT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                            break;
                        case 1:
                        case 3:
                        case 5:
                            if (((EQ_Equipment*)item)->CastTime > 0)
                                sprintf(buf124, g_pStringTable->getString(STR_CASTING_TIME_1F, 0),  // 0x007f9490; 0x005c5f6c; 0x00550efe
                                             (double)((EQ_Equipment*)item)->CastTime * 0.001);
                            else
                                strcpy(buf124, g_pStringTable->getString(STR_CASTING_TIME_INSTANT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                            break;
                        case 2:
                            strcpy(buf124, g_pStringTable->getString(STR_WORN, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                            break;
                        case 4:
                            if (((EQ_Equipment*)item)->CastTime > 0)
                                sprintf(buf124, g_pStringTable->getString(STR_MUST_EQUIP_CASTING_TIME_1F, 0),  // 0x007f9490; 0x005c5f6c; 0x00550efe
                                             (double)((EQ_Equipment*)item)->CastTime * 0.001);
                            else
                                strcpy(buf124, g_pStringTable->getString(STR_MUST_EQUIP_CASTING_TIME_INSTANT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                            break;
                        default:
                            strcpy(buf124, g_pStringTable->getString(STR_UNKNOWN_ACTIVATION, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                            break;
                        }
                        {
                            int sid = ((EQ_Equipment*)item)->SpellId;
                            EQ_Spell* spell;
                            if (sid < 0 || sid >= 0xfa0) spell = g_pSpellManager->DefaultSpell;
                            else spell = g_pSpellManager->Spells[sid];
                            build_token_string_PARAM((char*)(buf524), (int)(STR_EFFECT), spell->Name, (char*)(buf124), 0, 0, 0, 0, 0, 0, 0);
                        }
                        DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                        DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                    }
                }
                if (((EQ_Equipment*)item)->FocusSpellId != 0) {
                    int sid2 = ((EQ_Equipment*)item)->FocusSpellId;
                    EQ_Spell* secondSpell;
                    if (sid2 < 0 || sid2 >= 0xfa0) secondSpell = g_pSpellManager->DefaultSpell;
                    else secondSpell = g_pSpellManager->Spells[sid2];
                    build_token_string_PARAM((char*)(buf524), (int)(STR_FOCUS_EFFECT), secondSpell->Name, 0, 0, 0, 0, 0, 0, 0, 0);
                    DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
                    DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                }
            }

            // 0x424b3f -- item level description (RVO temp @EBP+0xc)
            DisplayText += CreateMealSizeString((EQ_Equipment*)item);   // CXStr::operator+=(const CXStr&) 0x005770d0 ; 0x0042553a

            // 0x424b73 -- size / weight / range line
            GetSizeString(item->Size, buf5a4); // 0x00425130
            sprintf(&g_0x00806154, "%4.1f", (double)((float)item->Weight * g_0x005e5ba0));  // 0x005c5f6c; 0x005fd454
            if (((EQ_Equipment*)item)->Range > 0) {
                build_token_string_PARAM((char*)(buf524), (int)(STR_WT_RANGE_SIZE), (char*)(&g_0x00806154), (char*)(_itoa(((EQ_Equipment*)item)->Range, &g_0x008060d4, 10)), (char*)(buf5a4), 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            } else {
                build_token_string_PARAM((char*)(buf524), (int)(STR_WT_SIZE), (char*)(&g_0x00806154), (char*)(buf5a4), 0, 0, 0, 0, 0, 0, 0);
            }
            DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
            DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c

            // 0x424c29 -- class three letter code
            local18 = CreateClassString((EQ_Equipment*)item);   // CXStr::operator=(const CXStr&) 0x00576140 ; 0x0042534c
            DisplayText += local18;   // CXStr::operator+=(const CXStr&) 0x005770d0
            DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c

            // 0x424c78 -- race compatibility string
            local18 = CreateRaceString((EQ_Equipment*)item);   // CXStr::operator=(const CXStr&) 0x00576140 ; 0x0042516a
            DisplayText += local18;   // CXStr::operator+=(const CXStr&) 0x005770d0
            DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c

            // 0x424cc7 -- deity list
            if ((int)((EQ_Equipment*)item)->Deity != 0) {
                int dcount = 0;
                DisplayText += (const char*)g_pStringTable->getString(STR_DEITY, 0);   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
                for (counter = 2; counter < 0x12; counter++) {
                    if ((int)((EQ_Equipment*)item)->Deity & (1 << (counter - 1))) {
                        DisplayText += "  ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fd450
                        DisplayText += (const char*)g_pEverQuest->GetDeityDesc(counter + 0xc7);   // CXStr::operator+=(const char*) 0x00577310 ; 0x0052ea51
                        dcount++;
                    }
                    if (dcount == 5) {
                        DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                        dcount = 0;
                    }
                }
                if (dcount != 0) {
                    DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
                }
            }
        }
    } else {
        if (item->Type == 1) {
        // container branch (0x424db1)
        DisplayText += " ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fbefc
        if (g_AutoIdentify != 0) {   // 0x00799764
            DisplayText += (const char*)g_pStringTable->getString(STR_LORE_ITEM_DISPLAY, 0);   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
            DisplayText += (const char*)item->LoreName;   // CXStr::operator+=(const char*) 0x00577310
            DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
        }
        if (((EQ_Container*)item)->IsOpen()) {   // IsOpen 0x004cd7dd
            DisplayText += (const char*)g_pStringTable->getString(STR_CONTAINER_OPEN, 0);   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
        } else {
            DisplayText += (const char*)g_pStringTable->getString(STR_CONTAINER_CLOSED, 0);   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
        }
        DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
        DisplayText += CreateEquipmentStatusString(item);   // 0x004257ce; CXStr::operator+=(const CXStr&) 0x005770d0
        DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
        GetSizeString(((EQ_Container*)item)->SizeCapacity, buf5a4); // 0x00425130
        sprintf(&g_0x00806154, "%4.1f", (double)((float)item->Weight * g_0x005e5ba0));  // 0x005c5f6c; 0x005fd454
        sprintf(&g_0x008060d4, "%d%%", ((EQ_Container*)item)->WeightReduction);  // 0x005c5f6c; 0x005fb354
        build_token_string_PARAM((char*)(buf524), (int)(STR_WT_WEIGHT_REDUCTION), (char*)(&g_0x00806154), (char*)(&g_0x008060d4), 0, 0, 0, 0, 0, 0, 0);
        DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
        DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
        build_token_string_PARAM((char*)(buf524), (int)(STR_CAPACITY_SIZE_CAPACITY), (char*)(_itoa(((EQ_Container*)item)->Capacity, &g_0x00806154, 10)), (char*)(buf5a4), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
        DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
        DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
        goto LAB_end;
        }
        if (item->Type == 2) {
            // book branch (0x424f4e)
            DisplayText += " ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fbefc
            if (g_AutoIdentify != 0) {   // 0x00799764
                DisplayText += (const char*)g_pStringTable->getString(STR_LORE_ITEM_DISPLAY, 0);   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
                DisplayText += (const char*)item->LoreName;   // CXStr::operator+=(const char*) 0x00577310
                DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
            }
            if (((EQ_Note*)item)->IsBook != 0) {
                if (((EQ_Note*)item)->IsOpen != 0)
                    strcpy(buf524, g_pStringTable->getString(STR_THE_BOOK_IS_OPEN, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else
                    strcpy(buf524, g_pStringTable->getString(STR_THE_BOOK_IS_CLOSED, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            } else {
                if (((EQ_Note*)item)->IsOpen != 0)
                    strcpy(buf524, g_pStringTable->getString(STR_THE_NOTE_IS_UNROLLED, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else
                    strcpy(buf524, g_pStringTable->getString(STR_THE_NOTE_IS_ROLLED_UP, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            }
            DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
            DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
            DisplayText += CreateEquipmentStatusString(item);   // 0x004257ce; CXStr::operator+=(const CXStr&) 0x005770d0
            DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
            GetSizeString(item->Size, buf5a4); // 0x00425130
            sprintf(&g_0x00806154, "%4.1f", (double)((float)item->Weight * g_0x005e5ba0));  // 0x005c5f6c; 0x005fd454
            build_token_string_PARAM((char*)(buf524), (int)(STR_WT_SIZE), (char*)(&g_0x00806154), (char*)(buf5a4), 0, 0, 0, 0, 0, 0, 0);
            DisplayText += (const char*)buf524;   // CXStr::operator+=(const char*) 0x00577310
            DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
        }
    }

LAB_end:
    // 0x4250c7 -- push item into the icon/inv-slot widgets, then refresh
    IconButton->ButtonTemplate.NormalDecal = 0;
    IconButton->ButtonTemplate.Normal = DragItem;
    DragItem->SetCurCell(item->IconID - 0x1f4); // 0x00596430
    UpdateStrings(); // 0x0042359a
}
