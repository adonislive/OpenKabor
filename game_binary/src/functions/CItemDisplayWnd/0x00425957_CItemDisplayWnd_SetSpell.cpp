#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
extern const float g_0x005e5ba4;   // 0.001f at 0x005e5ba4 (data placement: eqgame reads this one; the literal is 0x005e3c94)
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CBuffWindow.h"
#include "CItemDisplayWnd.h"
#include "CButtonWnd.h"
// 0x00425957 CItemDisplayWnd_SetSpell
// member function, ECX=this, RET 0xc cleans 3 stack args
// vD: vC + build_token DUPLICATED per branch (no tokenId/arg register hoist).
//     orig Laca ends `push eax; push 0xc21; jmp 0x425b67`, Laef ends `push eax; push 0xbbe`
//     falling through to 0x425b67 -- i.e. c2 tail-merged `lea tokenBuf; push; call; add esp,0x2c`.

#include "SkillManager.h"
extern "C" char  g_0x00806154[];   // numbuffer1
extern "C" char  g_0x008060d4[];   // numbuffer2
// g_0x005e5ba4: declared below (data placement)


#include "CXStr.h"


#include "StringTable.h"


#include "EQ_Character.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8



#pragma optimize("y", off)
void CItemDisplayWnd::SetSpell(int spellId, char hasDescription, int param_3)   // param_3 kept on purpose: our code shows only that -1 together with level 0xff selects one branch, not what it is
{

    char tokenBuf[512];
    int st;
    int lim;
    unsigned int castTime;
    int aaMod;
    int focusMod;
    int castTimeResult;
    int half;
    unsigned int level;
    EQ_Spell* spellData;
#define VTHIS this

    this->ItemValid = 0;
    if (spellId < 0 || spellId >= 0xfa0)
        spellData = g_pSpellManager->DefaultSpell;
    else
        spellData = g_pSpellManager->Spells[spellId];

    // reset m148 then build "Spell:" line
    CXStr* name = &WindowTitle;
    if (name->rep) name->FreeRep(name->rep);
    name->rep = 0;
    *name += (const char*)g_pStringTable->getString(STR_SPELL, 0);   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
    *name += "  ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fd450
    *name += (const char*)spellData->Name;   // CXStr::operator+=(const char*) 0x00577310

    // reset m144
    CXStr* desc = &VTHIS->DisplayText;
    if (VTHIS->DisplayText.rep) desc->FreeRep(VTHIS->DisplayText.rep);
    desc->rep = 0;
    if (hasDescription == 0) goto Lend;



    level = spellData->ClassLevel[g_pCharInfo->Class];

    if (level == 0xff && param_3 == -1) {
        *desc += (const char*)g_pStringTable->getString(STR_CANNOT_USE, 0);   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
        *desc += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
        if (spellData->Icon >= 0) goto Lend;
        if (spellData->SpellType != 0) goto Lend;
        goto Lend;
    }

    build_token_string_PARAM((char*)(tokenBuf), (int)(STR_LEVEL_ITEMDISPLAY), (char*)(_itoa(level, g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
    *desc += (const char*)tokenBuf;   // CXStr::operator+=(const char*) 0x00577310
    VTHIS->DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c

    st = spellData->Skill;
    switch (st) {
    default:
        build_token_string_PARAM((char*)(tokenBuf), (int)(STR_SKILL_SPELL), (char*)(g_pStringTable->getString(SkillDict[st]->nName, 0)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00550efe */;   // 0x007f9490
        VTHIS->DisplayText += (const char*)tokenBuf;   // CXStr::operator+=(const char*) 0x00577310
        VTHIS->DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
        break;
    case 4: case 5:
    case 0xd: case 0xe:
    case 0x12:
    case 0x18:
    case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f:
        build_token_string_PARAM((char*)(tokenBuf), (int)(STR_SKILL_SPELL), (char*)(g_pStringTable->getString(SkillDict[st]->nName, 0)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00550efe */;   // 0x007f9490
        VTHIS->DisplayText += (const char*)tokenBuf;   // CXStr::operator+=(const char*) 0x00577310
        VTHIS->DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
        build_token_string_PARAM((char*)(tokenBuf), (int)(STR_MANA_COST), (char*)(_itoa((short)spellData->Mana, g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
        VTHIS->DisplayText += (const char*)tokenBuf;   // CXStr::operator+=(const char*) 0x00577310
        VTHIS->DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c
        break;
    }

    if (g_pCharInfo->Class == CLASS_BARD) goto Lend;

    castTime = (unsigned int)spellData->CastTime;
    aaMod = g_pCharInfo->GetAACastingTimeModifier(spellData); // 0x004c5fb2
    focusMod = g_pCharInfo->GetFocusCastingTimeModifier(spellData, 0); // 0x004c4071
    castTimeResult = (int)((float)castTime + ((float)focusMod + aaMod));
    half = (int)castTime / 2;
    if (castTimeResult < half)
        castTimeResult = castTime >> 1;

    sprintf(g_0x00806154, "%4.1f", castTime * g_0x005e5ba4);  // 0x005c5f6c; 0x005fd454
    if (aaMod == 0 && focusMod == 0) {
        build_token_string_PARAM((char*)(tokenBuf), (int)(STR_CAST_TIME), (char*)(g_0x00806154), 0, 0, 0, 0, 0, 0, 0, 0);
    } else {
        sprintf(g_0x008060d4, "%4.1f", castTimeResult * g_0x005e5ba4);  // 0x005c5f6c; 0x005fd454
        build_token_string_PARAM((char*)(tokenBuf), (int)(STR_NORMAL_CAST_TIME_YOUR_CAST_TIME), (char*)(g_0x00806154), (char*)(g_0x008060d4), 0, 0, 0, 0, 0, 0, 0);
    }
    VTHIS->DisplayText += (const char*)tokenBuf;   // CXStr::operator+=(const char*) 0x00577310
    VTHIS->DisplayText += "<BR>";   // CXStr::operator+=(const char*) 0x00577310; 0x005fb35c

Lend:
    CItemDisplayWnd* t = VTHIS;
    t->IconButton->ButtonTemplate.NormalDecal = t->SpellIcons;
    int icon = spellData->Icon >= 0 ? spellData->Icon : 0;
    g_pBuffWindow->SetBuffIcon(t->IconButton, icon, spellData->SpellType); // 0x00409520
    ((CItemDisplayWnd*)(VTHIS))->UpdateStrings(); // 0x0042359a
}

