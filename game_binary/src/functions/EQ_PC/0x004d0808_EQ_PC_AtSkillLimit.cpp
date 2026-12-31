// 0x004d0808 EQ_PC::AtSkillLimit (Mac __ZN5EQ_PC12AtSkillLimitEs) -- thiscall, RET 4
// Computes a skill cap and returns whether current skill >= cap.

#include "SkillManager.h"
#include "EQ_PC.h"
extern "C" int GetKunarkThreshold(EQ_PC*, short, int*);  // 0x004d074f (__cdecl)

// 0x004d0808
char EQ_PC::AtSkillLimit(short skillId)
{
    int id = skillId;
    SkillManager* dict = SkillDict[id];
    unsigned int value;
    unsigned int classIndex;
    int cap;
    int val;
    int cnt;
    unsigned char lvl;
    unsigned char code;
    short pre50Cap;
    char ret;

    if (dict->Unknown0B == 0) {
        if (id < 0x3c ||
            (0x3d < id && (id <= 0x3e || (0x41 < id && (id <= 0x43 || 0x45 < id)))))
            return 0;
        cnt = 0;
        cap = 0xfa;
        int i = 0;
        short* p = Skills;
        do {
            if (i != id &&
                (i == 0x3f || i == 0x3d || i == 0x45 || i == 0x44 ||
                 i == 0x40 || i == 0x3c || i == 0x41) &&
                *p > 0xc8)
                cnt++;
            i++;
            p++;
        } while (i < 100);
        if (cnt >= GetAbility(0x8d) + 1)
            cap = 0xc8;
        ret = Skills[id] >= cap;
        return ret;
    }

    switch (id) {
    case 0: case 1: case 2: case 3: goto L_ac0;
    case 6: case 7: case 8: case 9: case 0xa: case 0xb: case 0xc: goto L_bbc;
    case 0xd: case 0xe: goto L_bbc;
    case 0xf:  goto L_0f;
    case 0x12: goto L_bbc;
    case 0x16: goto L_16;
    case 0x18: goto L_bbc;
    case 0x1c: goto L_1c;
    case 0x21: goto L_21;
    case 0x24: goto L_ac0;
    case 0x2b: goto L_2b;
    case 0x2c: goto L_2c;
    case 0x2d: goto L_2d;
    case 0x2e: goto L_2e;
    case 0x2f: goto L_2f;
    case 0x32: goto L_32;
    case 0x39: case 0x3a: case 0x3b: goto L_39;
    case 0x1f: goto L_1f;
    }
    value = Level;
    goto L_bc3;

L_21:
    code = Class;
    if (code == CLASS_WARRIOR) goto L_bbc;
    if (code == CLASS_CLERIC) goto L_a1d;
    if (code == CLASS_DRUID) goto L_a1d;
    if (code != CLASS_MONK) {
        if (code == CLASS_SHAMAN) goto L_a1d;
        if (code <= 10) goto L_a1d;
        if (code <= 0xe) { val = (unsigned int)Level << 2; goto L_bc7; }
        goto L_a1d;
    }
    code = Level;
    if (0x1d < code) {
        value = code + 2;
        goto L_bc4;
    }
    if (code <= 0xe) { value = code; goto L_bc4; }
    value = code;
    goto L_bc3;

L_a1d:
    value = Level;
    goto L_bc4;

L_0f:
    code = Class;
    if (code == CLASS_WARRIOR) goto L_bbc;
    if (code == CLASS_CLERIC) goto L_a1d;
    if (code == CLASS_DRUID) goto L_a1d;
    if (code == CLASS_SHAMAN) goto L_a1d;
    if (code <= 10) goto L_a1d;
    if (0xe < code) goto L_a1d;
    code = Level;
    if (code < 6) { value = code; goto L_bc4; }
    if (code < 0xb) { val = (unsigned int)code * 4 + 5; goto L_bc7; }
    val = code + 5;
    goto L_aec;

L_16:
    switch (Class) {
    case CLASS_MONK:
        val = (unsigned int)Level * 7 + 5;
        goto L_bc7;
    case CLASS_ROGUE:
        value = Level;
        val = value * 6 + 5;
        goto L_bc7;
    default:
        value = Level;
        goto L_bc3;
    }

L_1c:
    code = Class;
    if (code != CLASS_MONK && code != CLASS_BEASTLORD) goto L_ae4;
    code = Level;
    if (code >= 0xf) { value = code; goto L_bc3; }
    value = code + 1;
    goto L_bc4;

L_2e:
    val = 0x32;
    if (Skills[SKILL_SPECIALIZE_ALTERATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_CONJURATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_ABJURE] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_EVOCATION] > 0x32) goto L_bc7;
    goto L_bbc;

L_ac0:
    switch (Class) {
    case CLASS_NECROMANCER: case CLASS_WIZARD: case CLASS_MAGICIAN: case CLASS_ENCHANTER:
L_ae4:
        val = Level + 1;
L_aec:
        val = val * 3;
        goto L_bc7;
    case CLASS_MONK:
L_af4:
        code = Level;
        if (code < 0x12) { value = code + 1; goto L_bc4; }
        value = code;
        goto L_bc3;
    case CLASS_CLERIC: case CLASS_DRUID: case CLASS_SHAMAN:
L_b01:
        val = (unsigned int)Level * 4 + 4;
        goto L_bc7;
    }
    goto L_bbc;

L_2b:
    val = 0x32;
    if (Skills[SKILL_SPECIALIZE_ALTERATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_CONJURATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_DIVINATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_EVOCATION] > 0x32) goto L_bc7;
    goto L_bbc;

L_2c:
    val = 0x32;
    if (Skills[SKILL_SPECIALIZE_ABJURE] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_CONJURATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_DIVINATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_EVOCATION] > 0x32) goto L_bc7;
    goto L_bbc;

L_2d:
    val = 0x32;
    if (Skills[SKILL_SPECIALIZE_ALTERATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_ABJURE] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_DIVINATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_EVOCATION] > 0x32) goto L_bc7;
    goto L_bbc;

L_2f:
    val = 0x32;
    if (Skills[SKILL_SPECIALIZE_ALTERATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_CONJURATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_DIVINATION] > 0x32) goto L_bc7;
    if (Skills[SKILL_SPECIALIZE_ABJURE] > 0x32) goto L_bc7;
    goto L_bbc;

L_32:
    value = Level;
    if (Race == RACE_IKSAR) { value += 0x14; goto L_bc4; }
    goto L_bc3;

L_39:
    classIndex = Class;
    lvl = Level;
    if (dict->MinLevel[classIndex] > lvl) { val = 0; goto L_bc7; }
    value = (unsigned int)lvl - (unsigned int)dict->MinLevel[classIndex];
    goto L_bc3;

L_1f:
    value = Level;
    goto L_bc3;

L_bbc:
    value = Level;
    goto L_bc3;

L_bc3:
    value = value + 1;
L_bc4:
    val = value * 5;

L_bc7:
    cap = val;
    if ((Expansions & 0x1f) != 0) {
        GetKunarkThreshold(this, skillId, &cap);   // 0x004d074f
        val = cap;
    } else {
        pre50Cap = dict->SkillCapsPre50[Class];
        if (val > pre50Cap) val = pre50Cap;
    }
    ret = Skills[id] >= val;
    return ret;
}
