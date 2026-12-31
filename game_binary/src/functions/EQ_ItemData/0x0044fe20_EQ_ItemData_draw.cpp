#include "EQ_TextIO.h"
#include "EQ_Item.h"
#include "EQ_Note.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
class EQPlayer;
#include <string.h>  // strlen, strcpy, strcat (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern const float g_0x005e5ba0;   // 0x005e5ba0 .rdata 0.1f (weight scale float constant; const; defined in EQ_ItemData_data.cpp)
extern const float g_0x005e5ba4;   // 0x005e5ba4 .rdata 0.001f (casting-time scale float constant; const; shared with 0x0043600d; defined in CSpellBookWnd_data.cpp)
struct SearchEntry { char name[10]; short value1; short value2; };   // name chosen for this project (not attested); field names chosen for this project
extern const SearchEntry g_0x005e8798[];   // 0x005e8798 the slot SearchEntry table (Mac: search_slot); defined in EQ_ItemData_data.cpp
extern int g_0x0063d3b0; // FontArial14
#include "EQ_Character.h"
// 0x0044fe20 EQ_ItemData_draw  -- MONSTER, full-body build
// Member function, ECX=this (cached EDI), void, plain RET. window+0x90 = EQ_Item*.
// Full 0x2c8 frame. The item's fields are read by name through m_item (window+0x90).

extern "C" {



    bool IsValidSpellIndex(int spellIdx);                        // 0x004d79ea; IsValidSpellIndex
}
#include "EQMisc.h"
void __cdecl AppendItemTag(char* dst, const char* src);   // definer's C++ declaration; 0x0044fdfb
int DisplayPCBonus2HDam(EQ_Character* character, EQ_Equipment* item);   // definer's C++ declaration; 0x004f313b


#include "StringTable.h"
#include "EQ_TextO.h"
#include "EQPlayer.h"

#include "EQ_Overlay.h"
#include "EQ_Equipment.h"
#include "EQ_Container.h"
#include "CEverQuest.h"

#include "EQ_Main.h"
extern "C" char g_0x0079856c;   // InChatMode
#include "SkillManager.h"
extern "C" char g_0x0062ffe0[]; // EmptyStringValue
extern "C" char g_0x005fc66c[]; // "%s"
extern "C" char  g_0x00806154[]; // global cast-time text buffer A
extern "C" char  g_0x008060d4[]; // global cast-time text buffer B

#define STB()  g_pStringTable   // 0x007f9490
#define SELF() (g_pSelf)
#define CEQ()  g_pEverQuest


#include "EQ_ItemData.h"
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char strings_ItemLoreBmp[];   // 0x005fecec (the block; uses below at offsets into it)
extern "C" char strings_ASpellIcons[];   // 0x005fb6f4 (the block; uses below at offsets into it)
extern "C" char strings_GNM[];   // 0x005fede8
void EQ_ItemData::draw()   // 0x0044fe20
{
    char  itemName[128];
    unsigned int tagText[32];
    char  line[128];
    char  bonusText[16];
    char  headingText[20];
    unsigned int tagBuf[32];
    unsigned int text[32];
    unsigned int castTime64[2];
    int   value;
    int   temp;
    int   result;
    int   amount;
    int   textX;
    int   attr;
    int   kind;

    result = 0;

    int y;                         // ESI in asm
    int* q = (int*)Unknown080;   // on purpose: q[4] (= Item) is read through this pointer below, which eqgame keeps in a stack slot

    if (IsActive() == 0) // 0x0049cdab
        return;
    if (g_ScreenMode == 3)
        Deactivate();

    int x;
    if (g_ScreenMode == 2) {
        InitializeOverlayProperties_t* p1 = &g_pEQMain->ItemDataWin;
        p1->Changed = 0;
        attr = 10;
        x = p1->X;
        InitializeOverlayProperties_t* p2 = &g_pEQMain->ItemDataWin;
        p2->Changed = 0;
        x = x + attr;
        y = p2->Y;
        textX = x;
        y = y + 5;
    } else {
        attr = 0;
        x = 0xa5;
        textX = x;
        y = 0x154;
    }

    g_0x0079856c = 1;
    g_pTextIO->NeedsRedraw = 1;

    short sv = ItemSlot;

    // ===================== EQ_Spell branch (slot != -1) =====================
    if (sv != (short)0xffff)
    {
        if (sv >= 0x2710) sv -= 0x2710;
        int spellId = sv;
        EQ_Spell* spellData;
        if (spellId < 0 || spellId >= 0xfa0)
            spellData = g_pSpellManager->DefaultSpell;
        else
            spellData = g_pSpellManager->Spells[spellId];

        if (g_ScreenMode == 1)
            EQ_Overlay::draw(1); // 0x0046a0cc

        sprintf((char*)text, "Spell: %s", (int)spellData->Name);  // 0x005c5f6c; 0x005ff694
        g_pTextO->WriteTextHD((char*)text, textX, y, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        if (ItemSlot >= 0x2710)
            return;

        int cls = g_pCharInfo->Class;
        int lvl = spellData->ClassLevel[cls];
        if (lvl == 0xff) {
            sprintf((char*)text, g_0x005fc66c, strings_GNM + 2208);  // 0x005c5f6c; 0x005ff688
            y += 0x14;
            g_pTextO->WriteTextHD((char*)text, textX, y, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            return;
        }
        sprintf((char*)text, strings_GNM + 2196, lvl);  // 0x005c5f6c; 0x005ff67c
        g_pTextO->WriteTextHD((char*)text, textX, y + 0x14, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

        int skill = spellData->Skill;
        switch (skill) {
        default:
            sprintf((char*)text, strings_GNM + 2184,  // 0x005c5f6c; 0x005ff670
                         STB()->getString(SkillDict[skill]->nName, 0)); // 0x00550efe
            g_pTextO->WriteTextHD((char*)text, textX, y + 0x1e, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            kind = 4;
            break;
        case 4: case 5: case 0xd: case 0xe: case 0x12: case 0x18:
        case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f:
            sprintf((char*)text, strings_GNM + 2184,  // 0x005c5f6c; 0x005ff670
                         STB()->getString(SkillDict[skill]->nName, 0)); // 0x00550efe
            g_pTextO->WriteTextHD((char*)text, textX, y + 0x1e, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            sprintf((char*)text, strings_GNM + 2168, spellData->Mana);  // 0x005c5f6c; 0x005ff660
            g_pTextO->WriteTextHD((char*)text, textX, y + 0x28, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            kind = 5;
            break;
        }
        if (g_pCharInfo->Class == CLASS_BARD)
            return;

        temp = spellData->CastTime;
        amount = g_pCharInfo->GetAACastingTimeModifier(spellData); // 0x004c5fb2
        value = g_pCharInfo->GetFocusCastingTimeModifier(spellData, 0); // 0x004c4071
        castTime64[1] = 0; castTime64[0] = temp;
        float ct = (float)*(__int64*)castTime64;
        result = (int)(ct + ((float)value + amount));
        if (result < temp / 2)
            result = (unsigned int)temp >> 1;
        sprintf(g_0x00806154, "%4.1f",  // 0x005c5f6c; 0x005fd454
                     ct * *(float*)0x005e5ba4);
        if (amount == 0 && value == 0)
            build_token_string_PARAM((char*)text, (int)(STR_CAST_TIME), (char*)(g_0x00806154), 0, 0, 0, 0, 0, 0, 0, 0);
        else {
            sprintf(g_0x008060d4, "%4.1f", result * g_0x005e5ba4);  // 0x005c5f6c; 0x005fd454
            build_token_string_PARAM((char*)text, (int)(STR_NORMAL_CAST_TIME_YOUR_CAST_TIME), (char*)(g_0x00806154), (char*)(g_0x008060d4), 0, 0, 0, 0, 0, 0, 0);
        }
        g_pTextO->WriteTextHD((char*)text, textX, y + (short)kind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        return;
    }

    // ===================== EQ_Item path (slot == -1) =====================
    {
        EQ_Main* cui = g_pEQMain;
        if (cui->InspectActive != 0) {
            short* ptr = &InspectSlot;
            if (*ptr >= 0) {
                if (g_ScreenMode == 1)
                    EQ_Overlay::draw(1); // 0x0046a0cc
                strcpy(itemName, g_pEQMain->InspectItemNames[*ptr]);  // 0x005c63c0
                sprintf((char*)text, g_0x005fc66c, itemName);  // 0x005c5f6c
                g_pTextO->WriteTextHD((char*)text, x, y, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                return;
            }
        }
        int savedKind;
        if (Item == 0)
            return;
        if (g_ScreenMode == 1)
            EQ_Overlay::draw(1); // 0x0046a0cc
        strcpy(itemName, Item->Name);  // 0x005c63c0
        if ((unsigned)strlen(itemName) > 0x2d)  // 0x005c69d0
            *((char*)itemName + 0x2d) = 0;   // local_29f = 0
        sprintf((char*)text, g_0x005fc66c, itemName);  // 0x005c5f6c
        g_pTextO->WriteTextHD((char*)text, textX, y, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        kind = 1;
        strcpy((char*)text, g_0x0062ffe0);  // 0x005c63c0

        EQ_Item* pI = Item;
        char itype = (char)pI->Type;
        if (itype == 0) {

        // ---- NORMAL EQ_Item (Type == 0) ----
        savedKind = kind;
        if (((EQ_Equipment*)pI)->Magic & 1)
            AppendItemTag((char*)text, strings_GNM + 2156);   // 0x0044fdfb; 0x005ff654
        {
            char c0 = Item->LoreName[0];
            if (c0 == '*') { AppendItemTag((char*)text, strings_GNM + 2144); c0 = Item->LoreName[1]; }   // 0x0044fdfb; 0x005ff648
            else if (c0 == '~') { AppendItemTag((char*)text, strings_GNM + 2128); c0 = Item->LoreName[1]; }   // 0x0044fdfb; 0x005ff638
            if (c0 == '#') { AppendItemTag((char*)text, strings_GNM + 2116); }   // 0x0044fdfb; 0x005ff62c
            else if (c0 == '&') { AppendItemTag((char*)text, strings_GNM + 2104); }   // 0x0044fdfb; 0x005ff620
        }
        if (CanDrop(Item, 0x29a) == 0)
            AppendItemTag((char*)text, strings_GNM + 2096);   // 0x0044fdfb; 0x005ff618
        if (Item->NoRent == 0)
            AppendItemTag((char*)text, strings_GNM + 2088);   // 0x0044fdfb; 0x005ff610
        if (*(char*)text != 0) {
            g_pTextO->WriteTextHD((char*)text, textX, y + 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            kind = 2;
        }
        { int* pl8 = &kind; savedKind = *pl8; }
        sprintf((char*)tagText, strings_GNM + 2080);  // 0x005c5f6c; 0x005ff608
        strcpy((char*)text, g_0x0062ffe0);  // 0x005c63c0
        {
            amount = 0;
            do {
                if (Item->EquipableSlots & (1 << g_0x005e8798[(short)amount].value2)) {   // 0x005e87a4
                    sprintf((char*)tagBuf, g_0x005fc66c, g_0x005e8798[(short)amount].name);  // 0x005c5f6c
                    AppendItemTag((char*)text, (char*)tagBuf);   // 0x0044fdfb
                }
                if ((short)amount == 3 || (short)amount == 9 || (short)amount == 0xf)
                    amount++;
                amount++;
            } while ((short)amount < 0x16);
        }
        if (*(char*)text != 0) {
            AppendItemTag((char*)tagText, (char*)text);   // 0x0044fdfb
            g_pTextO->WriteTextHD((char*)tagText, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            savedKind++;
            kind = savedKind;
        }
        // charges / stackable line
        if ((char)((EQ_Equipment*)Item)->EffectTypeEx == 3 || ((EQ_Equipment*)Item)->Skill == 0x15) {
            sprintf((char*)text, strings_GNM + 2024,  // 0x005c5f6c; 0x005ff5d0
                         (int)((EQ_Equipment*)Item)->StackCount);
            g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            savedKind++; kind = savedKind;
        } else if (((EQ_Equipment*)Item)->EffectBuffType >= 2 && ((EQ_Equipment*)Item)->EffectBuffType <= 4
                   && (char)((EQ_Equipment*)Item)->MaxCharges > 0) {
            int chg = ((EQ_Equipment*)Item)->StackCount;
            if (chg > 0) {
                sprintf((char*)text, strings_GNM + 2068, chg);  // 0x005c5f6c; 0x005ff5fc
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++; kind = savedKind;
            } else {
                strcpy((char*)text, strings_GNM + 2052);  // 0x005c63c0; 0x005ff5ec
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++; kind = savedKind;
            }
        }
        // spell-scroll (subtype 0x14) skill/mana
        if (((EQ_Equipment*)Item)->Skill == 0x14) {
            EQ_Spell* ptr = 0;
            int clazz = g_pCharInfo->Class;
            if (((EQ_Equipment*)Item)->Classes & (short)(1 << (clazz - 1))) {
                int spellId = ((EQ_Equipment*)Item)->SpellIdEx;
                if (spellId < 0 || spellId >= 0xfa0) ptr = g_pSpellManager->DefaultSpell;
                else ptr = g_pSpellManager->Spells[spellId];
                sprintf((char*)text, strings_GNM + 2004,  // 0x005c5f6c; 0x005ff5bc
                             (int)ptr->ClassLevel[clazz]);
            } else
                sprintf((char*)text, strings_GNM + 1984, strings_GNM + 2208);  // 0x005c5f6c; 0x005ff5a8; 0x005ff688
            g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            savedKind++;
            {
                int spellId = ((EQ_Equipment*)Item)->SpellIdEx;
                EQ_Spell* ptr;
                if (spellId < 0 || spellId >= 0xfa0) ptr = g_pSpellManager->DefaultSpell;
                else ptr = g_pSpellManager->Spells[spellId];
                sprintf((char*)text, strings_GNM + 2184,  // 0x005c5f6c; 0x005ff670
                             STB()->getString(SkillDict[ptr->Skill]->nName, 0)); // 0x00550efe
            }
            g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            savedKind++;
            {
                int spellId = ((EQ_Equipment*)Item)->SpellIdEx;
                EQ_Spell* ptr;
                if (spellId < 0 || spellId >= 0xfa0) ptr = g_pSpellManager->DefaultSpell;
                else ptr = g_pSpellManager->Spells[spellId];
                sprintf((char*)text, strings_GNM + 2168, (int)ptr->Mana);  // 0x005c5f6c; 0x005ff660
            }
            g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            savedKind++; kind = savedKind;
        }
        // weapon skill/delay
        if (((EQ_Equipment*)Item)->IsWeapon() != 0 || ((EQ_Equipment*)Item)->Skill == 0x1b || ((EQ_Equipment*)Item)->Skill == 0x1c) {   // IsWeapon 0x004cd9c2
            char c = 0;
            unsigned short sk = ((EQPlayer*)(SELF()))->SkillUsed(((EQ_Equipment*)Item)->Skill); // 0x0050ba7e
            c = (char)((EQ_Equipment*)Item)->Skill;
            if (c == 0x1b) sk = 7;
            if (c == 0x1c) sk = 7;
            if (c == 0x13) sk = 0x33;
            if (sk != 0x1c || c == '-') {
                if (c == '#')
                    sprintf((char*)text, strings_GNM + 1948,  // 0x005c5f6c; 0x005ff584
                                 (int)((EQ_Equipment*)Item)->AttackDelay);
                else {
                    int w = ((EQ_Equipment*)Item)->AttackDelay;
                    sprintf((char*)text, strings_GNM + 1920,  // 0x005c5f6c; 0x005ff568
                                 STB()->getString(SkillDict[(short)sk]->nName, 0), w); // 0x00550efe
                }
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++; kind = savedKind;
            }
        }
        // compass / instrument
        if ((char)((EQ_Equipment*)Item)->Skill == '(') {
            int heading = (int)(g_pSelf->Heading);
            strcpy(headingText, g_0x0062ffe0);  // 0x005c63c0
            if ((short)heading < 0x1e0) {
                if ((short)heading > 0x1a0)      strcpy(headingText, strings_GNM + 1908);  // 0x005c63c0; 0x005ff55c
                else if ((short)heading > 0x160) strcpy(headingText, strings_GNM + 1900);  // 0x005c63c0; 0x005ff554
                else if ((short)heading > 0x120) strcpy(headingText, strings_GNM + 1888);  // 0x005c63c0; 0x005ff548
                else if ((short)heading > 0xe0)  strcpy(headingText, strings_GNM + 1880);  // 0x005c63c0; 0x005ff540
                else if ((short)heading > 0xa0)  strcpy(headingText, strings_GNM + 1868);  // 0x005c63c0; 0x005ff534
                else if ((short)heading > 0x60)  strcpy(headingText, strings_GNM + 1860);  // 0x005c63c0; 0x005ff52c
                else if ((short)heading > 0x20)  strcpy(headingText, strings_GNM + 1848);  // 0x005c63c0; 0x005ff520
                else if ((short)heading >= 0)    strcpy(headingText, strings_GNM + 1840);  // 0x005c63c0; 0x005ff518
            } else {
                strcpy(headingText, strings_GNM + 1840);  // 0x005c63c0; 0x005ff518
            }
            sprintf((char*)text, strings_GNM + 1816, headingText);  // 0x005c5f6c; 0x005ff500
            g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            savedKind++; kind = savedKind;
        } else if (((EQ_Equipment*)Item)->IsInstrument() != 0) {   // IsInstrument 0x004cd9fc
            char* d = CEQ()->GetItemClassDesc((short)((EQ_Equipment*)Item)->BardType); // 0x0052d7f2
            strcpy((char*)text, d);  // 0x005c63c0
            g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            savedKind++; kind = savedKind;
        }
        // AC / DMG bonus (uses bonusText) -- full transcription of +0x0b74..+0x0efe
        if (((EQ_Equipment*)Item)->ArmorClass != 0) {
            amount = q[4];
            unsigned int ska = ((EQPlayer*)(SELF()))->SkillUsed(((EQ_Equipment*)amount)->Skill); // 0x0050ba7e
            result = (g_pCharInfo->*(int (EQ_Character::*)(int, int, int))&EQ_Character::AntiTwinkAdj)(amount, (int)((EQ_Equipment*)amount)->ArmorClass, ska);   // 0x004bdbab (re-typed: the caller's int arguments kept)
        }
        if (((EQ_Equipment*)Item)->Damage > 0) {
            int bonus = DisplayPCBonus2HDam(g_pCharInfo, (EQ_Equipment*)Item);   // 0x004f313b
            if (bonus > 0) sprintf(bonusText, strings_GNM + 1800, bonus);  // 0x005c5f6c; 0x005ff4f0
            else sprintf(bonusText, " ");  // 0x005c5f6c; 0x005fbefc
            amount = q[4];
            unsigned int skd = ((EQPlayer*)(SELF()))->SkillUsed(((EQ_Equipment*)amount)->Skill); // 0x0050ba7e
            value = (g_pCharInfo->*(int (EQ_Character::*)(int, int, int))&EQ_Character::AntiTwinkAdj)(amount, (int)((EQ_Equipment*)amount)->Damage, skd);   // 0x004bdbab (re-typed: the caller's int arguments kept)
            if (((EQ_Equipment*)Item)->ArmorClass != 0) {
                if (value < (int)((EQ_Equipment*)Item)->Damage)
                    sprintf((char*)text, strings_GNM + 1776, value,  // 0x005c5f6c; 0x005ff4d8
                                 (int)((EQ_Equipment*)Item)->Damage, bonusText, result);
                else
                    sprintf((char*)text, strings_GNM + 1756, value, bonusText, result);  // 0x005c5f6c; 0x005ff4c4
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            } else if (value < (int)((EQ_Equipment*)Item)->Damage) {
                sprintf((char*)text, strings_GNM + 1748);  // 0x005c5f6c; 0x005ff4bc
                temp = y + (short)kind * 10;
                g_pTextO->WriteTextHD((char*)text, textX, temp, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                int xp = textX + CtPixelWidth((char*)text);
                sprintf((char*)text, strings_GNM + 1744, value);  // 0x005c5f6c; 0x005ff4b8
                g_pTextO->WriteTextHD((char*)text, xp, temp, 0xd, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                xp = xp + CtPixelWidth((char*)text);
                sprintf((char*)text, strings_GNM + 1736, (int)((EQ_Equipment*)Item)->Damage);  // 0x005c5f6c; 0x005ff4b0
                g_pTextO->WriteTextHD((char*)text, xp, temp, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                xp = xp + CtPixelWidth((char*)text);
                sprintf((char*)text, strings_ASpellIcons + 16, bonusText);  // 0x005c5f6c; 0x005fb704
                g_pTextO->WriteTextHD((char*)text, xp, temp, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind = kind;
            } else {
                sprintf((char*)text, strings_GNM + 1724, value, bonusText);  // 0x005c5f6c; 0x005ff4a4
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            }
            savedKind++;
        } else {
            if (((EQ_Equipment*)Item)->ArmorClass != 0) {
                if (result < (int)((EQ_Equipment*)Item)->ArmorClass) {
                    sprintf((char*)text, strings_GNM + 1716);  // 0x005c5f6c; 0x005ff49c
                    temp = y + (short)savedKind * 10;
                    g_pTextO->WriteTextHD((char*)text, textX, temp, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                    amount = textX + CtPixelWidth((char*)text);
                    sprintf((char*)text, strings_GNM + 1744, result);  // 0x005c5f6c; 0x005ff4b8
                    g_pTextO->WriteTextHD((char*)text, amount, temp, 0xd, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                    amount = amount + CtPixelWidth((char*)text);
                    sprintf((char*)text, strings_GNM + 1736, (int)((EQ_Equipment*)Item)->ArmorClass);  // 0x005c5f6c; 0x005ff4b0
                    g_pTextO->WriteTextHD((char*)text, amount, temp, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                } else {
                    sprintf((char*)text, strings_GNM + 1708, result);  // 0x005c5f6c; 0x005ff494
                    g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                }
                savedKind++;
            }
        }

        // elemental damage (ElemDmgType / ElemDmgAmount)
        {
            unsigned char c = ((EQ_Equipment*)Item)->ElemDmgType;
            if (c != 0 && (char)((EQ_Equipment*)Item)->ElemDmgAmount != 0) {
                switch (c) {
                case 5: sprintf((char*)text, strings_GNM + 1692, (int)((EQ_Equipment*)Item)->ElemDmgAmount); break;  // 0x005c5f6c; 0x005ff484
                case 4: sprintf((char*)text, strings_GNM + 1676, (int)((EQ_Equipment*)Item)->ElemDmgAmount); break;  // 0x005c5f6c; 0x005ff474
                case 3: sprintf((char*)text, strings_GNM + 1660, (int)((EQ_Equipment*)Item)->ElemDmgAmount); break;  // 0x005c5f6c; 0x005ff464
                case 2: sprintf((char*)text, strings_GNM + 1644, (int)((EQ_Equipment*)Item)->ElemDmgAmount); break;  // 0x005c5f6c; 0x005ff454
                case 1: sprintf((char*)text, strings_GNM + 1628, (int)((EQ_Equipment*)Item)->ElemDmgAmount); break;  // 0x005c5f6c; 0x005ff444
                }
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++;
            }
        }
        // bane damage (BaneDmgRace / BaneDmgBody)
        if ((((EQ_Equipment*)Item)->BaneDmgBody != 0 || ((EQ_Equipment*)Item)->BaneDmgRace != 0) && ((EQ_Equipment*)Item)->BaneDmgAmount > 0) {
            strcpy((char*)text, g_0x0062ffe0);  // 0x005c63c0
            short s13c = ((EQ_Equipment*)Item)->BaneDmgRace;
            if (s13c != 0 && ((EQ_Equipment*)Item)->BaneDmgBody == 0) {
                sprintf((char*)text, strings_GNM + 1612,  // 0x005c5f6c; 0x005ff434
                             CEQ()->GetRaceDesc(s13c), // 0x0052db3a
                             (int)((EQ_Equipment*)Item)->BaneDmgAmount);
            } else {
                short s13e = ((EQ_Equipment*)Item)->BaneDmgBody;
                if (s13e != 0 && s13c == 0) {
                    sprintf((char*)text, strings_GNM + 1592,  // 0x005c5f6c; 0x005ff420
                                 CEQ()->GetBodyTypeDesc(s13e), // 0x0052d856
                                 (int)((EQ_Equipment*)Item)->BaneDmgAmount);
                } else if (((EQ_Equipment*)Item)->BaneDmgBody != 0 && ((EQ_Equipment*)Item)->BaneDmgRace != 0) {
                    sprintf((char*)text, strings_GNM + 1572,  // 0x005c5f6c; 0x005ff40c
                                 CEQ()->GetBodyTypeDesc(((EQ_Equipment*)Item)->BaneDmgBody), // 0x0052d856
                                 CEQ()->GetRaceDesc(((EQ_Equipment*)Item)->BaneDmgRace), // 0x0052db3a
                                 (int)((EQ_Equipment*)Item)->BaneDmgAmount);
                }
            }
            g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            savedKind++;
        }
        // skill mod (SkillModType / SkillModValue)
        {
            unsigned char b138 = ((EQ_Equipment*)Item)->SkillModType;
            if (b138 != 0 && ((EQ_Equipment*)Item)->SkillModValue != 0) {
                sprintf((char*)text, strings_GNM + 1548,  // 0x005c5f6c; 0x005ff3f4
                             STB()->getString(SkillDict[b138]->nName, 0), // 0x00550efe
                             (int)((EQ_Equipment*)Item)->SkillModValue);
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++;
            }
        }
        // faction modifier (FactionModId / FactionModValue)
        {
            int cnt = 0;
            int i = 0;
            int n = 4;
            do {
                if (((EQ_Equipment*)Item)->FactionModId[i] != 0 && ((EQ_Equipment*)Item)->FactionModValue[i] > 0) cnt++;
                i++; n--;
            } while (n != 0);
            if (cnt != 0) {
                sprintf((char*)text, strings_GNM + 1512);  // 0x005c5f6c; 0x005ff3d0
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++;
            }
        }
        // STR..CHA stat-bonus ladder (the EQ_Equipment stat fields, Health and Mana)
        kind = 0;
        strcpy((char*)text, g_0x0062ffe0);  // 0x005c63c0
        #define STAT_C(FIELD,NEGSTR,POSSTR) \
            { char v = ((EQ_Equipment*)Item)->FIELD; \
            if (v != 0) { \
                if (v > 0) { \
                    EQPlayer* sf = SELF(); \
                    amount = q[4]; \
                    unsigned int sk = sf->SkillUsed(((EQ_Equipment*)amount)->Skill); /* 0x0050ba7e */ \
                    sprintf((char*)tagBuf, (char*)POSSTR, /* 0x005c5f6c */ \
                        (g_pCharInfo->*(int (EQ_Character::*)(int, int, int))&EQ_Character::AntiTwinkAdj)(amount, (int)((EQ_Equipment*)amount)->FIELD, sk)); } /* 0x004bdbab (re-typed: the caller's int arguments kept) */ \
                else \
                    sprintf((char*)tagBuf, (char*)NEGSTR, (int)v); /* 0x005c5f6c */ \
                kind++; \
                strcat((char*)text, (char*)tagBuf); } }  // 0x005c63d0
        #define STAT_S(FIELD,NEGSTR,POSSTR) \
            { short v = ((EQ_Equipment*)Item)->FIELD; \
            if (v != 0) { \
                if (v > 0) { \
                    EQPlayer* sf = SELF(); \
                    amount = q[4]; \
                    unsigned int sk = sf->SkillUsed(((EQ_Equipment*)amount)->Skill); /* 0x0050ba7e */ \
                    sprintf((char*)tagBuf, (char*)POSSTR, /* 0x005c5f6c */ \
                        (g_pCharInfo->*(int (EQ_Character::*)(int, int, int))&EQ_Character::AntiTwinkAdj)(amount, (int)((EQ_Equipment*)amount)->FIELD, sk)); } /* 0x004bdbab (re-typed: the caller's int arguments kept) */ \
                else \
                    sprintf((char*)tagBuf, (char*)NEGSTR, (int)v); /* 0x005c5f6c */ \
                kind++; \
                strcat((char*)text, (char*)tagBuf); } }  // 0x005c63d0
        #define FLUSH() \
            if ((short)kind >= 4) { \
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); /* 0x0049bf8c */ /* 0x0063d3b0 */ \
                kind = 0; savedKind++; strcpy((char*)text, g_0x0062ffe0); }  // 0x005c63c0
        STAT_C(Strength, (int)(strings_GNM + 1484), (int)(strings_GNM + 1496))   // 0x005ff3b4; 0x005ff3c0
        STAT_C(Dexterity, (int)(strings_GNM + 1456), (int)(strings_GNM + 1468))   // 0x005ff398; 0x005ff3a4
        STAT_C(Stamina, (int)(strings_GNM + 1428), (int)(strings_GNM + 1440))   // 0x005ff37c; 0x005ff388
        FLUSH()
        STAT_C(Charisma, (int)(strings_GNM + 1400), (int)(strings_GNM + 1412))   // 0x005ff360; 0x005ff36c
        FLUSH()
        STAT_C(Wisdom, (int)(strings_GNM + 1372), (int)(strings_GNM + 1384))   // 0x005ff344; 0x005ff350
        FLUSH()
        STAT_C(Intelligence, (int)(strings_GNM + 1344), (int)(strings_GNM + 1356))   // 0x005ff328; 0x005ff334
        FLUSH()
        STAT_C(Agility, (int)(strings_GNM + 1316), (int)(strings_GNM + 1328))   // 0x005ff30c; 0x005ff318
        FLUSH()
        STAT_S(Health, (int)(strings_GNM + 1292), (int)(strings_GNM + 1304))   // 0x005ff2f4; 0x005ff300
        FLUSH()
        STAT_S(Mana, (int)(strings_GNM + 1260), (int)(strings_GNM + 1276))   // 0x005ff2d4; 0x005ff2e4
        FLUSH()
        STAT_C(SaveFire, (int)(strings_GNM + 1224), (int)(strings_GNM + 1240))   // 0x005ff2b0; 0x005ff2c0
        FLUSH()
        STAT_C(SaveDisease, (int)(strings_GNM + 1184), (int)(strings_GNM + 1204))   // 0x005ff288; 0x005ff29c
        FLUSH()
        STAT_C(SaveCold, (int)(strings_GNM + 1148), (int)(strings_GNM + 1164))   // 0x005ff264; 0x005ff274
        FLUSH()
        STAT_C(SaveMagic, (int)(strings_GNM + 1108), (int)(strings_GNM + 1128))   // 0x005ff23c; 0x005ff250
        if ((short)kind >= 4) {
            g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            savedKind++; strcpy((char*)text, g_0x0062ffe0);  // 0x005c63c0
        }
        STAT_C(SavePoison, (int)(strings_GNM + 1068), (int)(strings_GNM + 1088))   // 0x005ff214; 0x005ff228
        if ((unsigned)strlen((char*)text) > 0) {  // 0x005c69d0
            g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            savedKind++; strcpy((char*)text, g_0x0062ffe0);  // 0x005c63c0
        }
        #undef STAT_C
        #undef STAT_S
        #undef FLUSH

        // required / recommended level (RecLevel / RecSkill / RequiredLevel)
        if ((char)((EQ_Equipment*)Item)->RecSkill != 0 || (char)((EQ_Equipment*)Item)->RecLevel != 0) {
            unsigned short sk = ((EQPlayer*)(SELF()))->SkillUsed(((EQ_Equipment*)Item)->Skill); // 0x0050ba7e
            if ((char)((EQ_Equipment*)Item)->RecSkill != 0) {
                if (((EQ_Equipment*)Item)->RequiredLevel != 0) {
                    amount = q[4];
                    char* tsA = STB()->getString(SkillDict[(short)sk]->nName, 0); // 0x00550efe
                    sprintf((char*)text, strings_GNM + 1016,  // 0x005c5f6c; 0x005ff1e0
                                 (int)((EQ_Equipment*)amount)->RequiredLevel,
                                 (int)((EQ_Equipment*)amount)->RecSkill,
                                 tsA);
                } else {
                    sprintf((char*)text, strings_GNM + 988,  // 0x005c5f6c; 0x005ff1c4
                                 (int)((EQ_Equipment*)Item)->RecSkill,
                                 STB()->getString(SkillDict[(short)sk]->nName, 0)); // 0x00550efe
                }
            } else if (((EQ_Equipment*)Item)->RequiredLevel != 0) {
                sprintf((char*)text, strings_GNM + 940,  // 0x005c5f6c; 0x005ff194
                             (int)((EQ_Equipment*)Item)->RequiredLevel,
                             (int)((EQ_Equipment*)Item)->RecLevel);
            } else {
                sprintf((char*)text, strings_GNM + 912,  // 0x005c5f6c; 0x005ff178
                             (int)((EQ_Equipment*)Item)->RecLevel);
            }
            g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            savedKind++;
        }
        // Effect / Focus Effect (uses line)
        if (((EQ_Equipment*)Item)->Skill != 0x14) {
            line[0] = 0;
            if (((EQ_Equipment*)Item)->EffectBuffType >= 2 && ((EQ_Equipment*)Item)->EffectBuffType <= 4
                && IsValidSpellIndex(((EQ_Equipment*)Item)->SpellId)) {   // 0x004d79ea
                unsigned char c = ((EQ_Equipment*)Item)->EffectTypeEx;
                switch (c) {
                case 0:
                    strcpy(line, strings_GNM + 768);  // 0x005c63c0; 0x005ff0e8
                    break;
                case 1: case 3: case 5:
                    result = (unsigned int)((EQ_Equipment*)Item)->CastTime;
                    if (result > 0) sprintf(line, strings_GNM + 804,  // 0x005c5f6c; 0x005ff10c
                                      (double)result * 0.001);   // 0x005e4810
                    else strcpy(line, strings_GNM + 780);  // 0x005c63c0; 0x005ff0f4
                    break;
                case 2:
                    strcpy(line, strings_GNM + 828);  // 0x005c63c0; 0x005ff124
                    break;
                case 4:
                    result = (unsigned int)((EQ_Equipment*)Item)->CastTime;
                    if (result > 0) sprintf(line, strings_GNM + 876,  // 0x005c5f6c; 0x005ff154
                                      (double)result * 0.001);   // 0x005e4810
                    else strcpy(line, strings_GNM + 836);  // 0x005c63c0; 0x005ff12c
                    break;
                }
                {
                    int spellId = ((EQ_Equipment*)Item)->SpellId;
                    EQ_Spell* ptr;
                    if (spellId < 0 || spellId >= 0xfa0) ptr = g_pSpellManager->DefaultSpell;
                    else ptr = g_pSpellManager->Spells[spellId];
                    sprintf((char*)text, strings_GNM + 752,  // 0x005c5f6c; 0x005ff0d8
                                 (int)ptr->Name, line);
                }
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++;
            }
            if (((EQ_Equipment*)Item)->FocusSpellId != 0) {
                int spellId = ((EQ_Equipment*)Item)->FocusSpellId;
                EQ_Spell* ptr;
                if (spellId < 0 || spellId >= 0xfa0) ptr = g_pSpellManager->DefaultSpell;
                else ptr = g_pSpellManager->Spells[spellId];
                sprintf((char*)text, strings_GNM + 732,  // 0x005c5f6c; 0x005ff0c4
                             (int)ptr->Name, line);
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++;
            }
        }
        // ---- size-class prefix string into castTime64 (Size) ----
        {
            char cb = (char)Item->Size;
            if (cb == 0)      strcpy((char*)castTime64, strings_GNM + 724);  // 0x005c63c0; 0x005ff0bc
            else if (cb == 1) strcpy((char*)castTime64, strings_GNM + 716);  // 0x005c63c0; 0x005ff0b4
            else if (cb == 2) strcpy((char*)castTime64, strings_GNM + 708);  // 0x005c63c0; 0x005ff0ac
            else if (cb == 3) strcpy((char*)castTime64, strings_GNM + 700);  // 0x005c63c0; 0x005ff0a4
            else              strcpy((char*)castTime64, strings_GNM + 692);  // 0x005c63c0; 0x005ff09c
        }
        // ---- haste / attack rating (Skill == 0x0e / 0x0f) ----
        {
            char cf = (char)((EQ_Equipment*)Item)->Skill;
            if (cf == 0x0e || cf == 0x0f) {
                int hv = ((EQ_Equipment*)Item)->CastTime;
                if (cf == 0x0e) {
                    if (hv < 6)          sprintf((char*)text, strings_GNM + 672);  // 0x005c5f6c; 0x005ff088
                    else if (hv < 0x15)  sprintf((char*)text, strings_GNM + 656);  // 0x005c5f6c; 0x005ff078
                    else if (hv < 0x1f)  sprintf((char*)text, strings_GNM + 632);  // 0x005c5f6c; 0x005ff060
                    else if (hv < 0x29)  sprintf((char*)text, strings_GNM + 600);  // 0x005c5f6c; 0x005ff040
                    else if (hv < 0x33)  sprintf((char*)text, strings_GNM + 576);  // 0x005c5f6c; 0x005ff028
                    else if (hv < 0x3d)  sprintf((char*)text, strings_GNM + 548);  // 0x005c5f6c; 0x005ff00c
                    else                 sprintf((char*)text, strings_GNM + 520);  // 0x005c5f6c; 0x005feff0
                } else if (cf == 0x0f) {
                    if (hv < 6)          sprintf((char*)text, strings_GNM + 492);  // 0x005c5f6c; 0x005fefd4
                    else if (hv < 0x15)  sprintf((char*)text, strings_GNM + 472);  // 0x005c5f6c; 0x005fefc0
                    else if (hv < 0x1f)  sprintf((char*)text, strings_GNM + 444);  // 0x005c5f6c; 0x005fefa4
                    else if (hv < 0x29)  sprintf((char*)text, strings_GNM + 416);  // 0x005c5f6c; 0x005fef88
                    else if (hv < 0x33)  sprintf((char*)text, strings_GNM + 388);  // 0x005c5f6c; 0x005fef6c
                    else if (hv < 0x3d)  sprintf((char*)text, strings_GNM + 360);  // 0x005c5f6c; 0x005fef50
                    else                 sprintf((char*)text, strings_GNM + 332);  // 0x005c5f6c; 0x005fef34
                }
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++;
            }
        }
        // ---- WT / Range / Size line ----
        if (((EQ_Equipment*)Item)->Range > 0) {
            value = Item->Weight;
            sprintf((char*)text, strings_GNM + 296,  // 0x005c5f6c; 0x005fef10
                         (double)(value * g_0x005e5ba0),
                         (int)((EQ_Equipment*)Item)->Range, (char*)castTime64);
        } else {
            value = Item->Weight;
            sprintf((char*)text, strings_GNM + 272,  // 0x005c5f6c; 0x005feef8
                         (double)value * g_0x005e5ba0, (char*)castTime64);
        }
        g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        savedKind++;
        // ---- CLASS flag loop (15-case dense switch on Classes) ----
        strcpy((char*)text, strings_GNM + 264);  // 0x005c63c0; 0x005feef0
        result = 0;
        kind  = 0;
        amount = 0;
        temp = 0;
        do {
            if (((EQ_Equipment*)Item)->Classes & (int)(short)(1 << temp)) {
                switch (temp) {
                case 0:   sprintf((char*)tagBuf, strings_GNM + 256); break;  // 0x005c5f6c; 0x005feee8
                case 1:   sprintf((char*)tagBuf, strings_GNM + 248); break;  // 0x005c5f6c; 0x005feee0
                case 2:   sprintf((char*)tagBuf, strings_GNM + 240); break;  // 0x005c5f6c; 0x005feed8
                case 4:   sprintf((char*)tagBuf, strings_GNM + 232); break;  // 0x005c5f6c; 0x005feed0
                case 3:   sprintf((char*)tagBuf, strings_GNM + 224); break;  // 0x005c5f6c; 0x005feec8
                case 5:   sprintf((char*)tagBuf, strings_GNM + 216); break;  // 0x005c5f6c; 0x005feec0
                case 6:   sprintf((char*)tagBuf, strings_GNM + 208); break;  // 0x005c5f6c; 0x005feeb8
                case 7:   sprintf((char*)tagBuf, strings_GNM + 200); break;  // 0x005c5f6c; 0x005feeb0
                case 8:   sprintf((char*)tagBuf, strings_GNM + 192); break;  // 0x005c5f6c; 0x005feea8
                case 9:   sprintf((char*)tagBuf, strings_GNM + 184); break;  // 0x005c5f6c; 0x005feea0
                case 10:  sprintf((char*)tagBuf, strings_GNM + 176); break;  // 0x005c5f6c; 0x005fee98
                case 0xb: sprintf((char*)tagBuf, strings_GNM + 168); break;  // 0x005c5f6c; 0x005fee90
                case 0xc: sprintf((char*)tagBuf, strings_GNM + 160); break;  // 0x005c5f6c; 0x005fee88
                case 0xd: sprintf((char*)tagBuf, strings_GNM + 152); break;  // 0x005c5f6c; 0x005fee80
                case 0xe: sprintf((char*)tagBuf, strings_GNM + 144); break;  // 0x005c5f6c; 0x005fee78
                }
                result++;
                kind++;
                strcat((char*)text, (char*)tagBuf);  // 0x005c63d0
                if ((short)result == 6 && amount == 0) {
                    strcpy((char*)tagText, (char*)text);  // 0x005c63c0
                    strcpy((char*)text, strings_GNM + 132);  // 0x005c63c0; 0x005fee6c
                    result = 0;
                    amount = 1;
                }
            }
            temp++;
        } while (temp + 1 <= 0xf);
        if ((short)result == 0 && amount == 0) {
            g_pTextO->WriteTextHD(strings_GNM + 116, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x005fee5c
            savedKind++;
        }
        if ((short)kind >= 0xf && amount != 0) {
            g_pTextO->WriteTextHD(strings_GNM + 104, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x005fee50
            savedKind++;
        } else {
            if (amount != 0) {
                g_pTextO->WriteTextHD((char*)tagText, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++;
            }
            if ((short)result != 0) {
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++;
            }
        }
        // ---- RACE flag loop (12-case dense switch on Races) ----
        amount = 0;
        strcpy((char*)text, strings_GNM + 96);  // 0x005c63c0; 0x005fee48
        kind  = 0;
        temp = 0;
        result = 0;
        do {
            if (((EQ_Equipment*)Item)->Races & (int)(short)(1 << result)) {
                switch (result) {
                case 0:   sprintf((char*)tagBuf, strings_GNM + 88); break;  // 0x005c5f6c; 0x005fee40
                case 1:   sprintf((char*)tagBuf, strings_GNM + 80); break;  // 0x005c5f6c; 0x005fee38
                case 2:   sprintf((char*)tagBuf, strings_GNM + 72); break;  // 0x005c5f6c; 0x005fee30
                case 3:   sprintf((char*)tagBuf, strings_GNM + 64); break;  // 0x005c5f6c; 0x005fee28
                case 4:   sprintf((char*)tagBuf, strings_GNM + 56); break;  // 0x005c5f6c; 0x005fee20
                case 5:   sprintf((char*)tagBuf, strings_GNM + 48); break;  // 0x005c5f6c; 0x005fee18
                case 6:   sprintf((char*)tagBuf, strings_GNM + 40); break;  // 0x005c5f6c; 0x005fee10
                case 7:   sprintf((char*)tagBuf, strings_GNM + 32); break;  // 0x005c5f6c; 0x005fee08
                case 8:   sprintf((char*)tagBuf, strings_GNM + 24); break;  // 0x005c5f6c; 0x005fee00
                case 9:   sprintf((char*)tagBuf, strings_GNM + 16); break;  // 0x005c5f6c; 0x005fedf8
                case 10:  sprintf((char*)tagBuf, strings_GNM + 8); break;  // 0x005c5f6c; 0x005fedf0
                case 0xb: sprintf((char*)tagBuf, strings_GNM); break;  // 0x005c5f6c; 0x005fede8
                }
                kind++;
                temp++;
                strcat((char*)text, (char*)tagBuf);  // 0x005c63d0
                if ((short)kind == 6 && amount == 0) {
                    strcpy((char*)tagText, (char*)text);  // 0x005c63c0
                    strcpy((char*)text, strings_GNM + 132);  // 0x005c63c0; 0x005fee6c
                    kind = 0;
                    amount = 1;
                }
            }
            result++;
        } while (result + 1 <= 0xc);
        if (((EQ_Equipment*)Item)->Races & 0x1000) {   // Iksar (Races bit 12)
            strcat((char*)text, "IKS");  // 0x005c63d0; 0x005fede4
            kind++;
            temp++;
        }
        if (((EQ_Equipment*)Item)->Races & 0x2000) {   // Vah Shir (Races bit 13)
            strcat((char*)text, strings_ItemLoreBmp + 240);  // 0x005c63d0; 0x005feddc
            kind++;
            temp++;
        }
        if ((short)temp == 0) {
            g_pTextO->WriteTextHD(strings_ItemLoreBmp + 228, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x005fedd0
            savedKind++;
        }
        if ((short)temp >= 0xe && amount != 0) {
            g_pTextO->WriteTextHD(strings_ItemLoreBmp + 216, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x005fedc4
            savedKind++;
        } else {
            if (amount != 0) {
                g_pTextO->WriteTextHD((char*)tagText, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++;
            }
            if ((short)kind != 0) {
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++;
            }
        }
        // ---- DEITY loop (Deity) ----
        if ((int)((EQ_Equipment*)Item)->Deity == 0)
            return;
        temp = 0;
        strcpy((char*)text, strings_ItemLoreBmp + 208);  // 0x005c63c0; 0x005fedbc
        result = 2;
        do {
            if (((EQ_Equipment*)Item)->Deity & (1 << (result - 1))) {
                char* d = CEQ()->GetDeityDesc((short)(result + 199)); // 0x0052ea51
                AppendItemTag((char*)text, d);   // 0x0044fdfb
                temp++;
            }
            if (temp == 5) {
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                savedKind++;
                strcpy((char*)text, g_0x0062ffe0);  // 0x005c63c0
                temp = 0;
            }
            result++;
        } while (result < 0x12);
        if (*(char*)text == 0)
            return;
        g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        return;
        }

loot_or_book:
        // container / book / note (Type != 0)
        {
            // pItem de-cached: original re-reads [this+0x90] at each site
            if (itype == 1) {
                char got = ((EQ_Container*)Item)->IsOpen();   // IsOpen 0x004cd7dd
                if (got != 0)
                    g_pTextO->WriteTextHD(strings_ItemLoreBmp + 188, textX, y + 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x005feda8
                else
                    g_pTextO->WriteTextHD(strings_ItemLoreBmp + 168, textX, y + 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x005fed94
                kind = 2;
                strcpy((char*)text, g_0x0062ffe0);  // 0x005c63c0
                {
                    char c0 = pI->LoreName[0];
                    if (c0 == '*') { AppendItemTag((char*)text, strings_GNM + 2144); c0 = pI->LoreName[1]; }   // 0x0044fdfb; 0x005ff648
                    else if (c0 == '~') { AppendItemTag((char*)text, strings_GNM + 2128); c0 = pI->LoreName[1]; }   // 0x0044fdfb; 0x005ff638
                    if (c0 == '#') AppendItemTag((char*)text, strings_GNM + 2116);   // 0x0044fdfb; 0x005ff62c
                    else if (c0 == '&') AppendItemTag((char*)text, strings_GNM + 2104);   // 0x0044fdfb; 0x005ff620
                }
                if (CanDrop(pI, (int)(0x29a)) == 0)
                    AppendItemTag((char*)text, strings_GNM + 2096);   // 0x0044fdfb; 0x005ff618
                if (pI->NoRent == 0)
                    AppendItemTag((char*)text, strings_GNM + 2088);   // 0x0044fdfb; 0x005ff610
                if (*(char*)text != 0) {
                    g_pTextO->WriteTextHD((char*)text, textX, y + 0x14, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                    kind = 3;
                }
                {
                    char cb = (char)((EQ_Container*)pI)->SizeCapacity;
                    if (cb == 0)      strcpy((char*)castTime64, strings_GNM + 724);  // 0x005c63c0; 0x005ff0bc
                    else if (cb == 1) strcpy((char*)castTime64, strings_GNM + 716);  // 0x005c63c0; 0x005ff0b4
                    else if (cb == 2) strcpy((char*)castTime64, strings_GNM + 708);  // 0x005c63c0; 0x005ff0ac
                    else if (cb == 3) strcpy((char*)castTime64, strings_GNM + 700);  // 0x005c63c0; 0x005ff0a4
                    else              strcpy((char*)castTime64, strings_GNM + 692);  // 0x005c63c0; 0x005ff09c
                }
                value = Item->Weight;
                sprintf((char*)text, strings_ItemLoreBmp + 132,  // 0x005c5f6c; 0x005fed70
                             (double)value * g_0x005e5ba0,
                             (int)((EQ_Container*)pI)->WeightReduction);
                savedKind = kind;
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                sprintf((char*)text, strings_ItemLoreBmp + 96,  // 0x005c5f6c; 0x005fed4c
                             (int)((EQ_Container*)pI)->Capacity, (char*)castTime64);
                savedKind++;
                g_pTextO->WriteTextHD((char*)text, textX, y + (short)savedKind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                return;
            }
            if (itype != 2)
                return;
            if ((char)((EQ_Note*)pI)->IsBook != 0) {
                strcpy((char*)text, strings_ItemLoreBmp + 80);  // 0x005c63c0; 0x005fed3c
                if ((char)((EQ_Note*)pI)->IsOpen != 0) strcat((char*)text, strings_ItemLoreBmp + 72);  // 0x005c63d0; 0x005fed34
                else                             strcat((char*)text, strings_ItemLoreBmp + 64);  // 0x005c63d0; 0x005fed2c
            } else {
                strcpy((char*)text, strings_ItemLoreBmp + 48);  // 0x005c63c0; 0x005fed1c
                if ((char)((EQ_Note*)pI)->IsOpen != 0) strcpy((char*)text, strings_ItemLoreBmp + 36);  // 0x005c63c0; 0x005fed10
                else                             strcpy((char*)text, strings_ItemLoreBmp + 24);  // 0x005c63c0; 0x005fed04
            }
            g_pTextO->WriteTextHD((char*)text, textX, y + 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            kind = 2;
            strcpy((char*)text, g_0x0062ffe0);  // 0x005c63c0
            {
                char c0 = pI->LoreName[0];
                if (c0 == '*') { AppendItemTag((char*)text, strings_GNM + 2144); c0 = pI->LoreName[1]; }   // 0x0044fdfb; 0x005ff648
                else if (c0 == '~') { AppendItemTag((char*)text, strings_GNM + 2128); c0 = pI->LoreName[1]; }   // 0x0044fdfb; 0x005ff638
                if (c0 == '#') AppendItemTag((char*)text, strings_GNM + 2116);   // 0x0044fdfb; 0x005ff62c
                else if (c0 == '&') AppendItemTag((char*)text, strings_GNM + 2104);   // 0x0044fdfb; 0x005ff620
            }
            if (CanDrop(pI, (int)(0x29a)) == 0)
                AppendItemTag((char*)text, strings_GNM + 2096);   // 0x0044fdfb; 0x005ff618
            if (pI->NoRent == 0)
                AppendItemTag((char*)text, strings_GNM + 2088);   // 0x0044fdfb; 0x005ff610
            if (*(char*)text != 0) {
                g_pTextO->WriteTextHD((char*)text, textX, y + 0x14, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                kind = 3;
            }
            {
                char cb = (char)Item->Size;
                if (cb == 0)      strcpy((char*)castTime64, strings_GNM + 724);  // 0x005c63c0; 0x005ff0bc
                else if (cb == 1) strcpy((char*)castTime64, strings_GNM + 716);  // 0x005c63c0; 0x005ff0b4
                else if (cb == 2) strcpy((char*)castTime64, strings_GNM + 708);  // 0x005c63c0; 0x005ff0ac
                else if (cb == 3) strcpy((char*)castTime64, strings_GNM + 700);  // 0x005c63c0; 0x005ff0a4
                else              strcpy((char*)castTime64, strings_GNM + 692);  // 0x005c63c0; 0x005ff09c
            }
            value = Item->Weight;
            sprintf((char*)text, strings_GNM + 272,  // 0x005c5f6c; 0x005feef8
                         (double)value * g_0x005e5ba0, (char*)castTime64);
        }
    }
    g_pTextO->WriteTextHD((char*)text, textX, y + (short)kind * 10, attr, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
    return;
}
