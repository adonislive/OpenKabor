#include "EQ_Spell.h"
#include <string.h>  // strlen, memset (the real C runtime header)
extern char strings_UnknownSpell[]; // "Unknown Spell" (.data string, no const -- DC); 0x00608d8c
extern SpellParticleRecord* g_0x006ec6dc; // the spell particle table (SpellsNew.eff)

int ParserGetIntField(char**, char); // 0x005563a1
char* ParserGetStringField(char**, char); // 0x00556411
double ParserGetFpField(char**, char); // 0x005563d9
extern "C" char* Util_AllocateString(const char*); // 0x0049ce1d; Util_AllocateString

extern "C" SpellEffectRecord g_0x0063dec8[]; // the 256 records
extern "C" int g_0x006ec6e0; // spell effect count



// 0x004d6b40 EQ_Spell_EQ_Spell
EQ_Spell::EQ_Spell(char* spellDataString)
{
    int zero = 0;
    memset(this, zero, 0x110);  // 0x005c6810
    if (spellDataString != 0) {
        ID = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Name = ParserGetStringField(&spellDataString, '^');   // 0x00556411
        Target = ParserGetStringField(&spellDataString, '^');   // 0x00556411
        Extra = ParserGetStringField(&spellDataString, '^');   // 0x00556411
        YouCast = ParserGetStringField(&spellDataString, '^');   // 0x00556411
        OtherCasts = ParserGetStringField(&spellDataString, '^');   // 0x00556411
        CastOnYou = ParserGetStringField(&spellDataString, '^');   // 0x00556411
        CastOnAnother = ParserGetStringField(&spellDataString, '^');   // 0x00556411
        WearOff = ParserGetStringField(&spellDataString, '^');   // 0x00556411
        Range = ParserGetFpField(&spellDataString, '^');   // 0x005563d9
        AERange = ParserGetFpField(&spellDataString, '^');   // 0x005563d9
        PushBack = ParserGetFpField(&spellDataString, '^');   // 0x005563d9
        PushUp = ParserGetFpField(&spellDataString, '^');   // 0x005563d9
        CastTime = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        FizzleTime = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        RecastTime = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        DurationType = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        DurationValue1 = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        AoeDuration = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Mana = (short)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        int i;
        short* basePtr = Base;
        i = 12;
        do {
            *basePtr = (short)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
            basePtr++;
            i--;
        } while (i != 0);
        short* maxPtr = Max;
        i = 12;
        do {
            *maxPtr = (short)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
            maxPtr++;
            i--;
        } while (i != 0);
        BookIcon = (short)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        GemIcon = (short)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        short* reagentIdPtr = ReagentId;
        i = 4;
        do {
            *reagentIdPtr = (short)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
            reagentIdPtr++;
            i--;
        } while (i != 0);
        short* reagentCountPtr = ReagentCount;
        i = 4;
        do {
            *reagentCountPtr = (short)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
            reagentCountPtr++;
            i--;
        } while (i != 0);
        short* noExpendPtr = NoExpendReagent;
        i = 4;
        do {
            *noExpendPtr = (short)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
            noExpendPtr++;
            i--;
        } while (i != 0);
        int idx = 0;
        do {
            Calc[idx] = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
            idx++;
        } while (idx < 12);
        LightType = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        SpellType = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Activated = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Resist = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        idx = 0;
        do {
            Attrib[idx] = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
            idx++;
        } while (idx < 12);
        TargetType = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        FizzleAdj = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Skill = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Location = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Environment = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        TimeOfDay = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        idx = 1;
        do {
            ClassLevel[idx] = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
            idx++;
        } while (idx <= 15);
        CastingAnim = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        TargetAnim = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        TravelType = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        OldParticleEffectIndex = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        DisallowSit = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Deities = zero;
        idx = 1;
        do {
            int flagValue = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
            if (flagValue != 0) {
                Deities |= 1 << (idx - 1);
            }
            idx++;
        } while (idx <= 17);
        NpcNoCast = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        AiPtBonus = (short)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Icon = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        SpellAnim = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Uninterruptible = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        ResistDiff = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        DotStackingExempt = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Deleteable = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        RecourseSpellId = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        NoPartialResist = ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Unknown0CD = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        Unknown0CC = (unsigned char)ParserGetIntField(&spellDataString, '^');   // 0x005563a1
        if ((unsigned int)AoeDuration > 14000 && Attrib[0] != 0x4C) {
            AoeDuration = 14000;
        }
    } else {
        SpellType = 1;
        GemIcon = 500;
        Activated = 0;
        ReagentId[0] = -1;
        CastTime = 1000;
        CastingAnim = 0x2B;
        OldParticleEffectIndex = -1;
        SpellAnim = zero;
        LightType = 0;
        ReagentId[1] = -1;
        AERange = 0.0f;
        ReagentId[2] = -1;
        ReagentId[3] = -1;
        NoExpendReagent[0] = -1;
        NoExpendReagent[1] = -1;
        NoExpendReagent[2] = -1;
        NoExpendReagent[3] = -1;
        OldParticleEffect = 0;
        AoeDuration = zero;
        Name = Util_AllocateString(strings_UnknownSpell);   // 0x0049ce1d; 0x00608d8c
        Target = Util_AllocateString(" ");   // 0x0049ce1d; 0x005fbefc
        BookIcon = 0x21E;
        RecastTime = zero;
        DurationType = zero;
        Range = 0.0f;
        Calc[0] = 0;
        Base[0] = 0;
        Attrib[0] = 1;
        PushBack = 0.0f;
        Mana = 0;
        Resist = 0;
        FizzleAdj = 0;
        unsigned char ff = 0xFF;
        ClassLevel[1] = ff;
        ClassLevel[2] = ff;
        ClassLevel[3] = ff;
        ClassLevel[5] = ff;
        ClassLevel[4] = ff;
        ClassLevel[6] = ff;
        ClassLevel[7] = ff;
        ClassLevel[8] = ff;
        ClassLevel[9] = ff;
        ClassLevel[10] = ff;
        ClassLevel[11] = ff;
        ClassLevel[12] = ff;
        ClassLevel[13] = ff;
        ClassLevel[14] = ff;
        YouCast = Util_AllocateString("You cast Unknown Spell.");   // 0x0049ce1d; 0x00608d74
        OtherCasts = Util_AllocateString(" casts Unknown Spell.");   // 0x0049ce1d; 0x00608d5c
        CastOnYou = Util_AllocateString("You feel bogus as an unknown spell accosts you.");   // 0x0049ce1d; 0x00608d2c
        CastOnAnother = Util_AllocateString(" is the victim of an unknown spell.");   // 0x0049ce1d; 0x00608d08
        WearOff = Util_AllocateString("An unknown spell is gone.");   // 0x0049ce1d; 0x00608cec
        SpellType = 0;
        DisallowSit = 0;
    }
    int sai = OldParticleEffectIndex;
    if (sai < 0 || sai >= 256) {
        OldParticleEffect = 0;
    } else {
        OldParticleEffect = &g_0x0063dec8[sai];
    }
    int sa = SpellAnim;
    if (sa <= 0 || sa >= g_0x006ec6e0 || g_0x006ec6dc == 0) {
        NewParticleEffect = 0;
    } else {
        SpellParticleRecord* rec = &g_0x006ec6dc[sa];
        NewParticleEffect = rec;
        if (strlen(rec->name) == 0) {  // 0x005c69d0
            NewParticleEffect = 0;
        }
    }
}
