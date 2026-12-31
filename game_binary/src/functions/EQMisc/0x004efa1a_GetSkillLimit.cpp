// 0x004efa1a GetSkillLimit
// PLAIN SHAPE: no b12/b16/b17 goto-chain. Each arm computes its own
// (level+N)*5 expression and lets c2 cross-jump/tail-merge them.

#include "SkillManager.h"
class EQ_PC;
extern "C" int GetMaxSkill(EQ_PC*, short);          // 0x004ef9e6
extern "C" void GetKunarkThreshold(EQ_PC*, short, int*);   // 0x004d074f

// 0x004efa1a
extern "C" int __cdecl GetSkillLimit(short level, short classId, short skillId, EQ_PC* pc)   // 0x004efa1a; pc: the character (EQ_Character::Skill passes this)
{
    int skill = (int)skillId;
    SkillManager* skillManager = SkillDict[skillId];
    int limit;
    if (skillManager->Unknown0B == 0) {
        return GetMaxSkill(pc, skillId);   // 0x004ef9e6
    }

    if (skill <= 0x1f) {
        if (skill != 0x1f) {
            if (skill <= 0x12) {
                if ((skill != 0x12) && (skill >= 0)) {
                    if (skill > 3) {
                        if ((5 < skill) && (0xc < skill) && (0xe < skill) && (skill == 0xf)) {
                            switch (classId) {
                            case 1:
                                break;
                            case 2: case 6: case 10:
                                goto LAB_be7;
                            case 0xb: case 0xc: case 0xd: case 0xe:
                                {
                                    short t = level;
                                    if (t < 6) { limit = (int)t * 5; goto LAB_b1a; }
                                    if (t < 0xb) { limit = t * 4 + 5; goto LAB_b1a; }
                                    limit = t + 5;
                                }
                                goto LAB_bae;
                            default:
                                goto LAB_be7;
                            }
                        }
                        limit = ((int)level + 1) * 5;
                        goto LAB_b1a;
                    }
                    goto LAB_b83;
                }
            }
            else {
                switch (skill) {
                case 0x16:
                    goto LAB_b41;
                case 0x18:
                    limit = ((int)level + 1) * 5;
                    goto LAB_b1a;
                case 0x1c:
                    if (classId == 7 || classId == 0xf) {
                        if (level > 0xf) {
                            limit = ((int)level + 1) * 5;
                            goto LAB_b1a;
                        }
                        limit = (level + 1) * 5;
                        goto LAB_b1a;
                    }
                    limit = level + 1;
                    goto LAB_bae;
                }
            }
        }
        limit = ((int)level + 1) * 5;
LAB_b1a:
        if (pc != 0) {
            GetKunarkThreshold(pc, skillId, &limit);   // 0x004d074f
        } else {
            int cap = (int)skillManager->SkillCapsPre50[classId];
            if (limit > cap) {
                limit = cap;
            }
        }
        return limit;
    }
    goto LAB_b66;

LAB_b41:
    switch (classId) {
    case 7:
        limit = level * 7 + 5;
        goto LAB_b1a;
    case 9:
        limit = level * 6 + 5;
        goto LAB_b1a;
    }
    limit = ((int)level + 1) * 5;
    goto LAB_b1a;

LAB_b66:
    if (skill <= 0x2d) {
        if (skill == 0x2d) { limit = ((int)level + 1) * 5; goto LAB_b1a; }
        switch (skill) {
        case 0x21:
            goto LAB_bd0;
        case 0x24:
            goto LAB_b83;
        case 0x2b:
            limit = ((int)level + 1) * 5;
            goto LAB_b1a;
        case 0x2c:
            limit = ((int)level + 1) * 5;
            goto LAB_b1a;
        default:
            limit = ((int)level + 1) * 5;
            goto LAB_b1a;
        }
    }
    goto LAB_c33;

LAB_b83:
    switch (classId) {
    case 2: case 6: case 10:
        limit = level * 4 + 4;
        goto LAB_b1a;
    case 7:
        if (level > 0x12) {
            limit = ((int)level + 1) * 5;
            goto LAB_b1a;
        }
        limit = (level + 1) * 5;
        goto LAB_b1a;
    case 0xb: case 0xc: case 0xd: case 0xe:
        limit = level + 1;
        goto LAB_bae;
    }
    limit = ((int)level + 1) * 5;
    goto LAB_b1a;

LAB_bae:
    limit = limit * 3;
    goto LAB_b1a;

LAB_bd0:
    switch (classId) {
    case 1:
        limit = ((int)level + 1) * 5;
        goto LAB_b1a;
    case 2:
        goto LAB_be7;
    case 6:
        limit = (int)level * 5;
        goto LAB_b1a;
    case 7:
        goto LAB_c01;
    case 0xa:
        goto LAB_be7;
    case 0xb: case 0xc: case 0xd: case 0xe:
        limit = level << 2;
        goto LAB_b1a;
    case 0xf:
        goto LAB_c01;
    default:
        goto LAB_be7;
    }

LAB_be7:
    limit = (int)level * 5;
    goto LAB_b1a;

LAB_c01:
    if (level > 0x1d) {
        limit = ((int)level + 2) * 5;
    } else if (level > 0xe) {
        limit = ((int)level + 1) * 5;
    } else {
        limit = (int)level * 5;
    }
    goto LAB_b1a;

LAB_c33:
    if ((skill != 0x2e) && (skill != 0x2f) && (0x38 < skill) && (skill <= 0x3b)) {
        unsigned char minLevel = skillManager->MinLevel[classId];
        if ((short)(unsigned short)minLevel > level) {
            limit = 0;
        } else {
            limit = (level + 1) * 5 + (unsigned int)minLevel * -4;
        }
        goto LAB_b1a;
    }
    limit = ((int)level + 1) * 5;
    goto LAB_b1a;

}
