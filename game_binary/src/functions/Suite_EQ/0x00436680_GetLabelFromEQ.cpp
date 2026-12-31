#include "EqSoundManager.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern const double g_0x005e6f60;   // 0x005e6f60 .rdata 0.303031 (percent multiplier constant; const: the binary holds it in .rdata; defined in CInvSlotMgr_data.cpp)
extern char g_0x00630718[];
extern char g_0x00630758[];
extern int g_0x00630798;
extern char g_0x0063079c[];
extern char g_0x006307dc[];
extern int g_0x0063081c;
extern char g_0x00630884[];
extern char g_0x00630988[];
extern char g_0x00630a0c[]; // group member name dest (stride 0x40)
extern int g_0x00630ac0[]; // group/raid/gem health array (indexed by labelId)
extern int g_0x00630b74[]; // buff spell-id array (indexed by buff slot)
extern char g_0x00630bd0[];
#include "Mp3Manager.h"
#include "EQ_Character.h"
// 0x00436680 GetLabelFromEQ
// Our code's name, which ranks first; Mac (__Z14GetLabelFromEQiP5CXStrPbPm) and PPC (GetLabelFromEQ__FiP5CXStrPbPUl)
// agree. Zeal calls this address fn_GetLabelFromGame (game_functions.h:20). The file was fn_GetLabelFromEQ, and its
// label called this the CTextureFont TU. One of the Suite_EQ module's free functions.
// switch(labelId) 1..79 -> builds a label string + optional color coding

extern "C" int   g_0x0062ffe0;   // EmptyStringValue

// stat value storage globals (statValuePtr targets)
extern "C" int g_0x00630820, g_0x00630824, g_0x00630828, g_0x0063082c;
extern "C" int g_0x00630830, g_0x00630834, g_0x00630838, g_0x0063083c;
extern "C" int g_0x00630840, g_0x00630844, g_0x00630848, g_0x0063084c;
extern "C" int g_0x00630850, g_0x00630854, g_0x00630858, g_0x0063085c;
extern "C" int g_0x00630860, g_0x00630864, g_0x00630868, g_0x0063086c;
extern "C" int g_0x00630870, g_0x00630874, g_0x00630878;
extern "C" int g_0x00630984, g_0x00630a08;
extern "C" int g_0x0063087c, g_0x00630880;
extern "C" int g_0x00630dd0, g_0x00630dd4, g_0x00630dd8, g_0x00630ddc;

// char buffers (copyString destBuffer targets)

// read-only arrays / pointers

// foreign object pointers
class EQ_PC;
#include "CEverQuest.h"

// helpers (CTextureFont TU local + CXStr)
extern "C" unsigned char __cdecl updateStatValueWithColorCoding(int* statPtr, int cur, int base, int cxstr, char ecc, unsigned long* color, int maxLimit);   // 0x00436612
class CXStr;
extern "C" unsigned char __cdecl copyStringAndInitCXStr(char* dest, const char* src, CXStr* target, bool* needsFmt, unsigned long* unused5);   // 0x0043665b
extern "C" int  __cdecl getComparisonColor(int cur, int base);   // 0x004365e9; getComparisonColor
extern "C" int  __cdecl CalcATKValue();                    // 0x0043655a; CalcATKValue
class EQ_Main {   // the definer's class (?CalcDefense@EQ_Main@@QAEHXZ, 0x004712bc)
public:
    int CalcDefense();   // 0x004712bc
};

#include "CXStr.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_GroupNames, g_GroupIsValidList

void max_encumbrance();   // the definer's declaration (?max_encumbrance@@YAXXZ, 0x004bb8e3)



extern "C" unsigned char __cdecl GetLabelFromEQ(int labelId, CXStr* outputString, bool* enableColorCodingPtr, unsigned long* textColorPtr)   // 0x00436680
{
    unsigned char returnValue = 0;
    int curMana;

    switch (labelId) {
    case 1:
        returnValue = copyStringAndInitCXStr(g_0x00630718, g_pCharInfo->Name, outputString, enableColorCodingPtr, textColorPtr);   // 0x0043665b
        break;
    case 2:
        *enableColorCodingPtr = 0;
        returnValue = updateStatValueWithColorCoding(&g_0x00630798, ((unsigned char)g_pCharInfo->Level), ((unsigned char)g_pCharInfo->Level),   // 0x00436612
                            (int)outputString, 0, textColorPtr, -9999);
        break;
    case 3:
        returnValue = copyStringAndInitCXStr(g_0x0063079c, (g_pCharInfo->*(char* (EQ_Character::*)(short, int, char, char))&EQ_Character::KunarkClass)(-1, 0, 0, 0),   // 0x0043665b; 0x004bc06a (re-typed: the caller's types kept)
                            outputString, enableColorCodingPtr, textColorPtr);
        break;
    case 4: {
        returnValue = 1;
        short* deityPtr = &g_pCharInfo->Deity;
        g_0x0063081c = *deityPtr;
        *((CXStr*)outputString) = (const char*)g_pEverQuest->GetDeityDesc(*deityPtr);   // CXStr::operator=(const char*) 0x00576190 ; 0x0052ea51
        goto done0;
    }
    case 5:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x00630820, (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Str)(), (short)((short)g_pCharInfo->BaseSTR),   // 0x00436612; 0x004bafcb (re-typed: the caller's types kept)
                            (int)outputString, 1, textColorPtr, -9999);
        break;
    case 6:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x00630824, (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Sta)(), (short)((short)g_pCharInfo->BaseSTA),   // 0x00436612; 0x004bb127 (re-typed: the caller's types kept)
                            (int)outputString, 1, textColorPtr, -9999);
        break;
    case 7:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x00630828, (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Dex)(), (short)((short)g_pCharInfo->BaseDEX),   // 0x00436612; 0x004bb34e (re-typed: the caller's types kept)
                            (int)outputString, 1, textColorPtr, -9999);
        break;
    case 8:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x0063082c, (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Agi)(), (short)((short)g_pCharInfo->BaseAGI),   // 0x00436612; 0x004bb5d8 (re-typed: the caller's types kept)
                            (int)outputString, 1, textColorPtr, -9999);
        break;
    case 10:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x00630834, (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Int)(), (short)((short)g_pCharInfo->BaseINT),   // 0x00436612; 0x004bb484 (re-typed: the caller's types kept)
                            (int)outputString, 1, textColorPtr, -9999);
        break;
    case 9:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x00630830, (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Wis)(), (short)((short)g_pCharInfo->BaseWIS),   // 0x00436612; 0x004bb726 (re-typed: the caller's types kept)
                            (int)outputString, 1, textColorPtr, -9999);
        break;
    case 0xb:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x00630838, (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Cha)(), (short)((short)g_pCharInfo->BaseCHA),   // 0x00436612; 0x004bb255 (re-typed: the caller's types kept)
                            (int)outputString, 1, textColorPtr, -9999);
        break;
    case 0xc:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x0063083c, g_pCharInfo->save_poison(((unsigned char)g_pCharInfo->Level)), // 0x00436612; 0x004bae34
                            g_pCharInfo->basesave_poison(), (int)outputString, 1, textColorPtr, -9999); // 0x004badff
        break;
    case 0xd:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x00630840, g_pCharInfo->save_disease(((unsigned char)g_pCharInfo->Level)), // 0x00436612; 0x004bac4f
                            g_pCharInfo->basesave_disease(), (int)outputString, 1, textColorPtr, -9999); // 0x004bac17
        break;
    case 0xe:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x00630844, g_pCharInfo->save_fire(((unsigned char)g_pCharInfo->Level)), // 0x00436612; 0x004ba8c1
                            g_pCharInfo->basesave_fire(), (int)outputString, 1, textColorPtr, -9999); // 0x004ba884
        break;
    case 0xf:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x00630848, g_pCharInfo->save_cold(((unsigned char)g_pCharInfo->Level)), // 0x00436612; 0x004baa95
                            g_pCharInfo->basesave_cold(), (int)outputString, 1, textColorPtr, -9999); // 0x004baa58
        break;
    case 0x10:
        *enableColorCodingPtr = 1;
        returnValue = updateStatValueWithColorCoding(&g_0x0063084c, g_pCharInfo->save_magic(((unsigned char)g_pCharInfo->Level)), // 0x00436612; 0x004ba710
                            g_pCharInfo->basesave_magic(), (int)outputString, 1, textColorPtr, -9999); // 0x004ba6d7
        break;
    case 0x11:
        *enableColorCodingPtr = 0;
        returnValue = updateStatValueWithColorCoding(&g_0x00630850, g_pCharInfo->Cur_HP(0), 0, // 0x00436612; 0x004b912f
                            (int)outputString, 0, textColorPtr, -9999);
        break;
    case 0x12: {
        *enableColorCodingPtr = 1;
        int sum = (short)g_pCharInfo->TotalSpellAffects(0x45, 1, 0) + (short)g_pCharInfo->TotalSpellAffects(0, 1, 0); // 0x004c6b6d
        returnValue = updateStatValueWithColorCoding(&g_0x00630854, g_pCharInfo->Max_HP(0), g_pCharInfo->Max_HP(0) - sum, // 0x00436612; 0x004b92ec
                            (int)outputString, *enableColorCodingPtr, textColorPtr, -9999);
        break;
    }
    case 0x13: {
        *enableColorCodingPtr = 0;
        int pct = (g_pCharInfo->Cur_HP(0) * 100) / g_pCharInfo->Max_HP(0); // 0x004b912f ; 0x004b92ec
        returnValue = updateStatValueWithColorCoding(&g_0x00630858, pct, 0,   // 0x00436612
                            (int)outputString, *enableColorCodingPtr, textColorPtr, 100);
        break;
    }
    case 0x14: {
        curMana = 0;
        *enableColorCodingPtr = 0;
        if ((short)g_pCharInfo->Max_Mana() > 0) { // 0x004b9483
            curMana = (g_pCharInfo->Cur_Mana() * 100) / (short)g_pCharInfo->Max_Mana(); // 0x004b9450 ; 0x004b9483
        }
        returnValue = updateStatValueWithColorCoding(&g_0x0063085c, curMana, 0,   // 0x00436612
                            (int)outputString, *enableColorCodingPtr, textColorPtr, 100);
        break;
    }
    case 0x15: {
        *enableColorCodingPtr = 0;
        int pct = ((100 - g_pCharInfo->Fatigue) * 100) / 100;
        returnValue = updateStatValueWithColorCoding(&g_0x00630860, pct, 0,   // 0x00436612
                            (int)outputString, 0, textColorPtr, 100);
        break;
    }
    case 0x16: {
        *enableColorCodingPtr = 1;
        union { int (EQ_Main::*m)(); int (__cdecl* f)(); } cd;   // 0x004712bc: the member, called as before (no ECX set)
        cd.m = &EQ_Main::CalcDefense;
        int def = cd.f();
        int sum = (short)g_pCharInfo->TotalSpellAffects(0x37, 1, 0) + (short)g_pCharInfo->TotalSpellAffects(1, 1, 0); // 0x004c6b6d
        returnValue = updateStatValueWithColorCoding(&g_0x00630864, def, def - sum,   // 0x00436612
                            (int)outputString, *enableColorCodingPtr, textColorPtr, -9999);
        break;
    }
    case 0x17: {
        *enableColorCodingPtr = 1;
        int s1 = g_pCharInfo->TotalSpellAffects(2, 1, 0); // 0x004c6b6d
        int atk = CalcATKValue();   // 0x0043655a
        returnValue = updateStatValueWithColorCoding(&g_0x00630868, atk, atk - s1,   // 0x00436612
                            (int)outputString, *enableColorCodingPtr, textColorPtr, -9999);
        break;
    }
    case 0x18: {
        int enc = (short)g_pCharInfo->cur_encumbrance();  // cur_encumbrance ; 0x004bbb78
        returnValue = updateStatValueWithColorCoding(&g_0x0063086c, enc, 0, (int)outputString, 0, textColorPtr, -9999);   // 0x00436612
        *enableColorCodingPtr = 1;
        *textColorPtr = 0xffc0c0c0;
        union { void (__cdecl* f)(); short (EQ_Character::*m)(); } u1;   // 0x004bb8e3: the definer's free function (the Str thunk), called with the char info in ECX as before
        u1.f = &::max_encumbrance;   // 0x004bb8e3
        short str = (g_pCharInfo->*u1.m)();
        if (enc > str) *textColorPtr = 0xffff0000;
        break;
    }
    case 0x19: {
        *enableColorCodingPtr = 0;
        union { void (__cdecl* f)(); short (EQ_Character::*m)(); } u2;   // 0x004bb8e3: the definer's free function (the Str thunk), called with the char info in ECX as before
        u2.f = &::max_encumbrance;   // 0x004bb8e3
        int cur = (short)(g_pCharInfo->*u2.m)();
        returnValue = updateStatValueWithColorCoding(&g_0x00630870, cur, 0,   // 0x00436612
                            (int)outputString, *enableColorCodingPtr, textColorPtr, -9999);
        break;
    }
    case 0x1a: {
        *enableColorCodingPtr = 0;
        __int64 e = (unsigned int)((int)g_pCharInfo->Experience);
        int cur = (int)((double)e * g_0x005e6f60);
        returnValue = updateStatValueWithColorCoding(&g_0x00630874, cur, 0,   // 0x00436612
                            (int)outputString, 0, textColorPtr, 100);
        break;
    }
    case 0x1b: {
        *enableColorCodingPtr = 0;
        __int64 e = (unsigned int)((int)g_pCharInfo->AlternateAdvancementExperience);
        int cur = (int)((double)e * g_0x005e6f60);
        returnValue = updateStatValueWithColorCoding(&g_0x00630878, cur, 0,   // 0x00436612
                            (int)outputString, 0, textColorPtr, 100);
        break;
    }
    case 0x1c: {
        if (g_pTarget != 0)
            returnValue = copyStringAndInitCXStr(global_target_buffer, g_pEverQuest->trimName(g_pTarget->Name), outputString, enableColorCodingPtr, textColorPtr); // 0x0043665b; 0x00630884; 0x00537d39
        else
            returnValue = copyStringAndInitCXStr(global_target_buffer, (char*)&g_0x0062ffe0, outputString, enableColorCodingPtr, textColorPtr);   // 0x0043665b; 0x00630884
        break;
    }
    case 0x1d: {
        *enableColorCodingPtr = 0;
        if (g_pTarget != 0 && g_pTarget->Type < 2)
            returnValue = updateStatValueWithColorCoding(&g_0x00630984, (g_pTarget->HpCurrent * 100) / g_pTarget->HpMax, 0,   // 0x00436612
                                (int)outputString, 0, textColorPtr, 100);
        else
            returnValue = updateStatValueWithColorCoding(&g_0x00630984, 0, 0, (int)outputString, 0, textColorPtr, -9999);   // 0x00436612
        break;
    }
    case 0x44: {  // 68 - pet name
        *enableColorCodingPtr = 0;
        EQPMInfo* actor = g_pSelf->ActorInfo;
        unsigned short petId;
        if (actor != 0 && (petId = (unsigned short)(actor)->PetID) != 0xffff) {
            int value;
            if (petId <= 0 || petId >= 5000) value = 0;
            else value = (int)g_EntityArray[petId];
            if (value != 0)
                returnValue = copyStringAndInitCXStr(g_0x00630988, g_pEverQuest->stripName(((EQPlayer*)value)->Name), outputString, enableColorCodingPtr, textColorPtr); // 0x0043665b; 0x00537e4b
            else
                returnValue = copyStringAndInitCXStr(g_0x00630988, (char*)&g_0x0062ffe0, outputString, enableColorCodingPtr, textColorPtr);   // 0x0043665b
        } else {
            returnValue = copyStringAndInitCXStr(g_0x00630988, (char*)&g_0x0062ffe0, outputString, enableColorCodingPtr, textColorPtr);   // 0x0043665b
        }
        break;
    }
    case 0x45: {  // 69 - pet health
        *enableColorCodingPtr = 0;
        int value = 0;
        EQPMInfo* actor = g_pSelf->ActorInfo;
        unsigned short petId;
        if (actor != 0 && (petId = (unsigned short)(actor)->PetID) != 0xffff) {
            if (petId <= 0 || petId >= 5000) value = 0;
            else value = (int)g_EntityArray[petId];
        }
        if (value != 0)
            returnValue = updateStatValueWithColorCoding(&g_0x00630a08, (((EQPlayer*)value)->HpCurrent * 100) / ((EQPlayer*)value)->HpMax, 0,   // 0x00436612
                                (int)outputString, 0, textColorPtr, 100);
        else
            returnValue = updateStatValueWithColorCoding(&g_0x00630a08, 0, 0,   // 0x00436612
                                (int)outputString, 0, textColorPtr, -9999);
        break;
    }
    case 0x1e: case 0x1f: case 0x20: case 0x21: case 0x22: {  // 30-34 group member name
        int idx = labelId - 0x1e;
        if (g_GroupMembers[idx] != 0)
            returnValue = copyStringAndInitCXStr(g_0x00630a0c + idx * 0x40, g_GroupNames[idx], outputString, enableColorCodingPtr, textColorPtr);   // 0x0043665b; 0x007912b5
        else
            returnValue = copyStringAndInitCXStr(g_0x00630a0c + idx * 0x40, (char*)&g_0x0062ffe0, outputString, enableColorCodingPtr, textColorPtr);   // 0x0043665b
        break;
    }
    case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: {  // 35-39 group member health
        *enableColorCodingPtr = 0;
        int idx = labelId - 0x23;
        int value = (int)g_GroupMembers[idx];
        if (value != 0)
            returnValue = updateStatValueWithColorCoding(&g_0x00630ac0[idx + 0x23], (((EQPlayer*)value)->HpCurrent * 100) / ((EQPlayer*)value)->HpMax, 0,   // 0x00436612
                                (int)outputString, 0, textColorPtr, 100);
        else
            returnValue = updateStatValueWithColorCoding(&g_0x00630ac0[idx + 0x23], 0, 0,   // 0x00436612
                                (int)outputString, 0, textColorPtr, -9999);
        break;
    }
    case 0x28: case 0x29: case 0x2a: case 0x2b: case 0x2c: {  // 40-44 raid member health
        *enableColorCodingPtr = 0;
        int idx = labelId - 0x28;
        EQPlayer* entity = 0;
        int value;
        value = (int)g_GroupMembers[idx];
        if (value != 0) {
            EQPMInfo* actor = ((EQPlayer*)value)->ActorInfo;
            if (actor != 0) {
                unsigned short id = (unsigned short)(actor)->PetID;
                if (id != 0xffff) {
                    if (id <= 0 || id >= 5000) entity = 0;
                    else entity = g_EntityArray[id];
                }
            }
        }
        if (entity != 0)
            returnValue = updateStatValueWithColorCoding(&g_0x00630ac0[idx + 0x28], (entity->HpCurrent * 100) / entity->HpMax, 0,   // 0x00436612
                                (int)outputString, 0, textColorPtr, 100);
        else
            returnValue = updateStatValueWithColorCoding(&g_0x00630ac0[idx + 0x28], 0, 0,   // 0x00436612
                                (int)outputString, 0, textColorPtr, -9999);
        break;
    }
    case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31: case 0x32: case 0x33:
    case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x39: case 0x3a: case 0x3b: {  // 45-59 buff
        int slot = labelId - 0x2d;
        int spellId = g_pCharInfo->GetBuff((short)slot)->SpellId; // 0x004c465a
        if (spellId != -1) {
            EQ_Spell* value;
            if (spellId < 0 || spellId >= 4000) value = g_pSpellManager->DefaultSpell;
            else value = g_pSpellManager->Spells[spellId];
            *((CXStr*)outputString) = (const char*)value->Name;   // CXStr::operator=(const char*) 0x00576190
        } else {
            *((CXStr*)outputString) = (const char*)(char*)&g_0x0062ffe0;   // CXStr::operator=(const char*) 0x00576190
        }
        returnValue = 1;
        g_0x00630b74[slot] = spellId;
        goto done0;
    }
    case 0x3c: case 0x3d: case 0x3e: case 0x3f: case 0x40: case 0x41: case 0x42: case 0x43: {  // 60-67 gems
        int spellId = g_pCharInfo->SpellBook[452 + labelId];
        if (spellId != -1) {
            EQ_Spell* value;
            if (spellId < 0 || spellId >= 4000) value = g_pSpellManager->DefaultSpell;
            else value = g_pSpellManager->Spells[spellId];
            *((CXStr*)outputString) = (const char*)value->Name;   // CXStr::operator=(const char*) 0x00576190
        } else {
            *((CXStr*)outputString) = (const char*)(char*)&g_0x0062ffe0;   // CXStr::operator=(const char*) 0x00576190
        }
        returnValue = 1;
        g_0x00630ac0[labelId] = spellId;
        goto done0;
    }
    case 0x46: {  // 70
        returnValue = 1;
        g_0x00630854 = g_pCharInfo->Max_HP(0); // 0x004b92ec
        g_0x00630850 = g_pCharInfo->Cur_HP(0); // 0x004b912f
        ((CXStr*)(outputString))->PrintString("%d/%d", g_0x00630850, g_0x00630854); // 0x00578110; 0x005fb34c
        *enableColorCodingPtr = 1;
        int sum = (short)g_pCharInfo->TotalSpellAffects(0x45, 1, 0); // 0x004c6b6d
        sum += (short)g_pCharInfo->TotalSpellAffects(0, 1, 0); // 0x004c6b6d
        *textColorPtr = getComparisonColor(sum, 0);   // 0x004365e9
        break;
    }
    case 0x47:
        returnValue = 1;
        g_0x0063087c = (short)((short)g_pCharInfo->AlternateAdvancementUnspent);
        ((CXStr*)(outputString))->PrintString("%d", g_0x0063087c); // 0x00578110; 0x005fb348
        goto done0;
    case 0x48:
        returnValue = 1;
        g_0x00630880 = ((unsigned char)g_pCharInfo->AlternateAdvancementShareOfExpPercent);
        ((CXStr*)(outputString))->PrintString("%d%%", g_0x00630880); // 0x00578110; 0x005fb354
        goto done0;
    case 0x49:
        returnValue = copyStringAndInitCXStr(g_0x00630758, g_pCharInfo->LastName, outputString, enableColorCodingPtr, textColorPtr);   // 0x0043665b
        break;
    case 0x4a: {  // 74 - title
        *enableColorCodingPtr = 0;
        EQPlayer* self = g_pSelf;
        char* title = g_pEverQuest->GetTitleDesc(self->Class, (int)(self)->AlternateAdvancementRank, (char)(self)->Gender); // 0x0052eb69
        returnValue = copyStringAndInitCXStr(g_0x006307dc, title, outputString, enableColorCodingPtr, textColorPtr);   // 0x0043665b
        break;
    }
    case 0x4b: {  // 75 - music name
        const char* src = (char*)&g_0x0062ffe0;
        *enableColorCodingPtr = 0;
        if (g_pEqSoundManager->Mp3Mgr != 0 && g_pEqSoundManager->Mp3Mgr->GetStreamingMp3Status() != 0) {   // 0x0055022c
            int idx = g_pEqSoundManager->Mp3Mgr->GetCurrentSoundIndex(); // 0x0055033c
            src = g_pEqSoundManager->Mp3Mgr->GetMusicPlaylistItemName(idx); // 0x005502ef
        }
        returnValue = copyStringAndInitCXStr(g_0x00630bd0, src, outputString, enableColorCodingPtr, textColorPtr);   // 0x0043665b
        break;
    }
    case 0x4c:  // 76
        g_0x00630dd0 = 0;
        returnValue = 1;
        if (g_pEqSoundManager->Mp3Mgr != 0 && g_pEqSoundManager->Mp3Mgr->GetStreamingMp3Status() != 0)   // 0x0055022c
            g_0x00630dd0 = g_pEqSoundManager->Mp3Mgr->GetSongLength() / 60000;   // 0x005502d0
        ((CXStr*)(outputString))->PrintString("%d", g_0x00630dd0); // 0x00578110; 0x005fb348
        goto done0;
    case 0x4d:  // 77
        g_0x00630dd4 = 0;
        returnValue = 1;
        if (g_pEqSoundManager->Mp3Mgr != 0 && g_pEqSoundManager->Mp3Mgr->GetStreamingMp3Status() != 0)   // 0x0055022c
            g_0x00630dd4 = (g_pEqSoundManager->Mp3Mgr->GetSongLength() % 60000) / 1000;   // 0x005502d0
        ((CXStr*)(outputString))->PrintString("%02d", g_0x00630dd4); // 0x00578110; 0x005fe700
        goto done0;
    case 0x4e:  // 78
        g_0x00630dd8 = 0;
        returnValue = 1;
        if (g_pEqSoundManager->Mp3Mgr != 0 && g_pEqSoundManager->Mp3Mgr->GetStreamingMp3Status() != 0)   // 0x0055022c
            g_0x00630dd8 = g_pEqSoundManager->Mp3Mgr->GetSongPosition() / 60000;   // 0x005502d8
        ((CXStr*)(outputString))->PrintString("%d", g_0x00630dd8); // 0x00578110; 0x005fb348
        goto done0;
    case 0x4f:  // 79
        g_0x00630ddc = 0;
        returnValue = 1;
        if (g_pEqSoundManager->Mp3Mgr != 0 && g_pEqSoundManager->Mp3Mgr->GetStreamingMp3Status() != 0)   // 0x0055022c
            g_0x00630ddc = (g_pEqSoundManager->Mp3Mgr->GetSongPosition() % 60000) / 1000;   // 0x005502d8
        ((CXStr*)(outputString))->PrintString("%02d", g_0x00630ddc); // 0x00578110; 0x005fe700
        goto done0;
    default:
        ((CXStr*)(outputString))->PrintString("Unknown\tLabel%d", labelId); // 0x00578110; 0x005fe6f0
done0:
        *enableColorCodingPtr = 0;
    }

    return returnValue;
}
