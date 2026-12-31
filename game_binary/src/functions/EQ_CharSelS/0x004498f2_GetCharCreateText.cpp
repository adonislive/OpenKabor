// 0x004498f2 GetCharCreateText
#include <string.h>  // strcat, strcpy (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names


#include "StringTable.h"
  // StringTable::getString (__thiscall)


#define GS(id)  (g_pStringTable->getString((id), 0)) // 0x007f9490; 0x00550efe
#define CPY(id) strcpy(buffer, GS(id))  // 0x005c63c0
#define CAT(id) strcat(buffer, GS(id))  // 0x005c63d0

char* GetCharCreateText(char* buffer, int race, int classIndex, int deity, int startCity)   // 0x004498f2
{
    unsigned int stringId;

    race = race + 1;
    *buffer = 0;
    switch (race) {
            case RACE_HUMAN:
                if (0) {
L_c4:
                    CPY(0x7a7);
                    CAT(0x848);
                    CAT(stringId);
                    CAT(0x842);
                    goto caseD_c;
L_d4:
                    CPY(0x7a7);
                    CAT(0x84d);
                    CAT(stringId);
                    CAT(0x842);
                    goto caseD_c;
L_c12:
                    CPY(0x816);
                    CAT(0x822);
                    CAT(0x823);
                    CAT(0x824);
                    CAT(0x819);
                    CAT(0x83f);
                    goto caseD_c;
L_c13:
                    CPY(0x816);
                    CAT(0x825);
                    CAT(0x823);
                    CAT(0x826);
                    CAT(0x819);
                    CAT(0x83f);
                    goto caseD_c;
L_c14:
                    CPY(0x816);
                    CAT(0x827);
                    CAT(0x823);
                    CAT(0x828);
                    CAT(0x819);
                    CAT(0x83f);
                    goto caseD_c;
                }
                switch (classIndex) {
                case CLASS_WARRIOR - 1:
                    switch (deity) {
                    case 1:
                        CPY(0x7a3);
                        CAT(0x7a4);
                        return buffer;
                    case 4:
                        CPY(0x7a7);
                        CAT(0x7fe);
                        return buffer;
                    default:
                        switch (startCity) {
                        case 1:
                            CPY(0x7a3);
                            CAT(0x7a5);
                            CAT(0x7a6);
                            return buffer;
                        case 4:
                            CPY(0x7a7);
                            CAT(0x7a5);
                            CAT(0x7a8);
                            return buffer;
                        default:
                            return buffer;
                        }
                    }
                    break;
                case CLASS_CLERIC - 1:
                    switch (deity) {
                    case 1:
                        CPY(0x7a3);
                        CAT(0x7ad);
                        return buffer;
                    case 4:
                        CPY(0x7a7);
                        CAT(0x7ae);
                        return buffer;
                    case 5:
                        CPY(0x7a3);
                        CAT(0x7ab);
                        return buffer;
                    case 6:
                        CPY(0x7a7);
                        CAT(0x7aa);
                        return buffer;
                    case 7:
                        CPY(0x7a7);
                        CAT(0x7a9);
                        return buffer;
                    case 8:
                        CPY(0x7a3);
                        CAT(0x7ac);
                        return buffer;
                    default:
                        return buffer;
                    }
                    break;
                case CLASS_PALADIN - 1:
                    switch (deity) {
                    case 5:
LAB_00449bab:
                        CPY(0x7a3);
                        CAT(0x7b1);
                        return buffer;
                    case 6:
LAB_00449b86:
                        CPY(0x7a7);
                        CAT(0x7b0);
                        return buffer;
                    case 7:
LAB_00449b61:
                        CPY(0x7a7);
                        CAT(0x7af);
                        return buffer;
                    case 8:
LAB_00449b3c:
                        CPY(0x7a3);
                        CAT(0x7b2);
                        return buffer;
                    default:
                        return buffer;
                    }
                case CLASS_RANGER - 1:
LAB_00449bd1:
                    CPY(0x7b3);
                    CAT(0x7b4);
                    break;
                case CLASS_SHADOWKNIGHT - 1:
                    switch (startCity) {
                    case 1:
                        CPY(0x7a3);
                        CAT(0x7b6);
                        return buffer;
                    case 4:
                        CPY(0x7a7);
                        CAT(0x7b5);
                        return buffer;
                    default:
                        return buffer;
                    }
                    break;
                case CLASS_DRUID - 1:
                    switch (deity) {
                    case 5:
                        CPY(0x7b3);
                        CAT(0x7b8);
                        CAT(0x7b7);
                        CAT(0x7ba);
                        return buffer;
                    case 0xe:
                        CPY(0x7b3);
                        CAT(0x7b8);
                        CAT(0x7b9);
                        CAT(0x7ba);
                        return buffer;
                    }
                    break;
                case CLASS_MONK - 1:
                    switch (startCity) {
                    case 1:
                        CPY(0x7a3);
                        CAT(0x7bb);
                        return buffer;
                    case 4:
                        CPY(0x7a7);
                        CAT(0x7bc);
                        return buffer;
                    default:
                        return buffer;
                    }
                    break;
                case CLASS_BARD - 1:
                    switch (startCity) {
                    case 1:
LAB_00449d36:
                        CPY(0x7a3);
                        CAT(0x7be);
                        CAT(0x7bd);
                        return buffer;
                    case 4:
LAB_00449d31:
                        CPY(0x7a7);
                        CAT(0x7be);
                        CAT(0x7bf);
                        return buffer;
                    default:
                        return buffer;
                    }
                    break;
                case CLASS_ROGUE - 1:
                    switch (startCity) {
                    case 1:
                        switch (deity) {
                        case 1:
                            CPY(0x7a3);
                            CAT(0x7c0);
                            CAT(0x7c1);
                            return buffer;
                        }
                        CPY(0x7a3);
                        CAT(0x7c0);
                        CAT(0x7c2);
                        return buffer;
                    case 4:
                        if (deity != 4) {
                            CPY(0x7a7);
                            CAT(0x7c3);
                            CAT(0x7c5);
                            return buffer;
                        }
                        else {
                            CPY(0x7a7);
                            CAT(0x7c3);
                            CAT(0x7c4);
                            return buffer;
                        }
                    }
                    return buffer;
                case CLASS_NECROMANCER - 1:
                    switch (startCity) {
                    case 1:
                        CPY(0x7a3);
                        CAT(0x836);
                        CAT(0x7f1);
                        CAT(0x838);
                        return buffer;
                    case 4:
                        CPY(0x7a7);
                        CAT(0x839);
                        CAT(0x838);
                        return buffer;
                    default:
                        return buffer;
                    }
                    break;
                case CLASS_WIZARD - 1:
                    switch (startCity) {
                    case 1:
                        switch (deity) {
                        case 1:
                            CPY(0x7a3);
                            CAT(0x83a);
                            CAT(0x7f1);
                            CAT(0x841);
                            CAT(0x83d);
                            break;
                        default:
                            CPY(0x7a3);
                            CAT(0x83e);
                            CAT(0x841);
                            CAT(0x83f);
                        }
                    case 4:
                        if (deity != 4) {
                            CPY(0x7a7);
                            CAT(0x843);
                            CAT(0x841);
                            CAT(0x83f);
                            goto caseD_c;
                        }
                        else {
                            CPY(0x7a7);
                            CAT(0x840);
                            CAT(0x841);
                            CAT(0x842);
                            goto caseD_c;
                        }
                    default:
                        return buffer;
                    }
                case CLASS_MAGICIAN - 1:
                    stringId = 0x846;
                    switch (startCity) {
                    case 1:
                        switch (deity) {
                        case 1:
                            CPY(0x7a3);
                            CAT(0x844);
                            CAT(0x7f1);
                            CAT(stringId);
                            CAT(0x83d);
                            break;
                        default:
                            CPY(0x7a3);
                            CAT(0x847);
                            CAT(stringId);
                            CAT(0x83f);
                        }
                        break;
                    case 4:
                        break;
                    default:
                        return buffer;
                    }
                    if (deity != 4) {
                        CPY(0x7a7);
                        CAT(0x849);
                        CAT(stringId);
                        CAT(0x83f);
                    }
                    else {
                        goto L_c4;
                    }
                    break;
                case CLASS_ENCHANTER - 1:
                    stringId = 0x84b;
                    switch (startCity) {
                    case 1:
                        switch (deity) {
                        case 1:
                            CPY(0x7a3);
                            CAT(0x84a);
                            CAT(0x7f1);
                            CAT(stringId);
                            CAT(0x83d);
                            break;
                        default:
                            CPY(0x7a3);
                            CAT(0x84c);
                            CAT(stringId);
                            CAT(0x84f);
                        }
                        break;
                    case 4:
                        break;
                    default:
                        return buffer;
                    }
                    if (deity != 4) {
                        CPY(0x7a7);
                        CAT(0x84e);
                        CAT(stringId);
                        CAT(0x84f);
                    }
                    else {
                        goto L_d4;
                    }
                }
                break;
            case RACE_DARK_ELF:
                {
                int classId = classIndex + 1;
                switch (classId) {
                case CLASS_WARRIOR:
                    CPY(0x82e);
                    CAT(0x82f);
                    return buffer;
                case CLASS_CLERIC:
                    CPY(0x82e);
                    CAT(0x833);
                    return buffer;
                case CLASS_SHADOWKNIGHT:
                    CPY(0x82e);
                    CAT(0x830);
                    CAT(0x831);
                    return buffer;
                case CLASS_ROGUE:
                    CPY(0x82e);
                    CAT(0x832);
                    return buffer;
                case CLASS_NECROMANCER:
                    CPY(0x82e);
                    CAT(0x834);
                    CAT(0x831);
                    return buffer;
                case CLASS_WIZARD:
                case CLASS_MAGICIAN:
                case CLASS_ENCHANTER:
                    CPY(0x82e);
                    CAT(0x835);
                    return buffer;
                }
                }
                break;
            case RACE_DWARF:
                switch (classIndex + 1) {
                case CLASS_WARRIOR:
                    CPY(0x829);
                    CAT(0x82d);
                    return buffer;
                case CLASS_CLERIC:
                    CPY(0x829);
                    CAT(0x82a);
                    return buffer;
                case CLASS_PALADIN:
                    CPY(0x829);
                    CAT(0x82b);
                    return buffer;
                case CLASS_ROGUE:
                    CPY(0x829);
                    CAT(0x82c);
                    return buffer;
                default:
                    return buffer;
                }
                break;
            case RACE_ERUDITE:
                switch (classIndex + 1) {
                case CLASS_CLERIC:
                    if (deity != 3) {
                        if (deity != 9) {
                            CPY(0x816);
                            CAT(0x81c);
                            CAT(0x819);
                            return buffer;
                        }
                        CPY(0x816);
                        stringId = 0x817;
                        CAT(stringId);
                        CAT(0x81e);
                        CAT(0x81a);
                        return buffer;
                    }
                    CPY(0x81b);
                    return buffer;
                case CLASS_PALADIN:
                    if (deity != 9) {
                        CPY(0x816);
                        CAT(0x81f);
                        CAT(0x819);
                        CAT(0x83f);
                    }
                    else {
                        CPY(0x816);
                        CAT(0x81d);
                        CAT(0x81e);
                        CAT(0x81a);
                    }
                    break;
                case CLASS_SHADOWKNIGHT:
                    CPY(0x814);
                    CAT(0x815);
                    return buffer;
                case CLASS_NECROMANCER:
                    CPY(0x821);
                    CAT(0x815);
                    return buffer;
                case CLASS_WIZARD:
                    goto L_c12;
                case CLASS_MAGICIAN:
                    goto L_c13;
                case CLASS_ENCHANTER:
                    goto L_c14;
                default:
                    return buffer;
                }
                break;
            case RACE_GNOME:
                switch (classIndex + 1) {
                case CLASS_WARRIOR:
                    switch (deity) {
                    case 1:
                        CPY(0x7ff);
                        CAT(0x806);
                        CAT(0x803);
                        CAT(0x807);
                        CAT(0x805);
                        return buffer;
                    }
                    CPY(0x7ff);
                    CAT(0x808);
                    CAT(0x801);
                    return buffer;
                case CLASS_CLERIC:
                    switch (deity) {
                    case 1:
                        CPY(0x7ff);
                        CAT(0x806);
                        CAT(0x803);
                        CAT(0x809);
                        CAT(0x805);
                        return buffer;
                    }
                    CPY(0x7ff);
                    CAT(0x80a);
                    CAT(0x801);
                    return buffer;
                case CLASS_PALADIN:
                    CPY(0x7ff);
                    CAT(0x800);
                    CAT(0x801);
                    return buffer;
                case CLASS_SHADOWKNIGHT:
                    CPY(0x7ff);
                    CAT(0x802);
                    CAT(0x803);
                    CAT(0x804);
                    CAT(0x805);
                    return buffer;
                case CLASS_ROGUE:
                    switch (deity) {
                    case 1:
                        CPY(0x7ff);
                        CAT(0x806);
                        CAT(0x803);
                        CAT(0x80b);
                        CAT(0x805);
                        return buffer;
                    }
                    CPY(0x7ff);
                    CAT(0x80c);
                    return buffer;
                case CLASS_NECROMANCER:
                    CPY(0x7ff);
                    CAT(0x802);
                    CAT(0x803);
                    CAT(0x811);
                    CAT(0x805);
                    return buffer;
                case CLASS_WIZARD:
                    switch (deity) {
                    case 1:
                        CPY(0x7ff);
                        CAT(0x802);
                        CAT(0x803);
                        CAT(0x812);
                        CAT(0x805);
                        return buffer;
                    }
                    CPY(0x7ff);
                    CAT(0x80e);
                    CAT(0x812);
                    CAT(0x810);
                    return buffer;
                case CLASS_MAGICIAN:
                    switch (deity) {
                    case 1:
                        CPY(0x7ff);
                        CAT(0x802);
                        CAT(0x803);
                        CAT(0x813);
                        CAT(0x7f5);
                        return buffer;
                    }
                    CPY(0x7ff);
                    CAT(0x80e);
                    CAT(0x813);
                    CAT(0x810);
                    return buffer;
                case CLASS_ENCHANTER:
                    switch (deity) {
                    case 1:
                        CPY(0x7ff);
                        CAT(0x802);
                        CAT(0x803);
                        CAT(0x80f);
                        CAT(0x805);
                        return buffer;
                    }
                    CPY(0x7ff);
                    CAT(0x80e);
                    CAT(0x80f);
                    CAT(0x810);
                    return buffer;
                }
                break;
            case RACE_HALF_ELF:
                switch (classIndex + 1) {
                case CLASS_WARRIOR:
                    switch (startCity) {
                    case 1:
                        if (deity == 1) {
                            CPY(0x7a3);
                            CAT(0x7a4);
                            goto LAB_0044ae35;
                        }
                        CPY(0x7a3);
                        CAT(0x7a5);
                        CAT(0x7a6);
                    case 4:
                        if (deity == 4) {
                            CPY(0x7a7);
                            CAT(0x7fe);
                            break;
                        }
LAB_0044ae35:
                        CPY(0x7a7);
                        CAT(0x7a5);
                        break;
                    }
LAB_0044ae65:
                    CPY(0x7de);
                    CAT(0x7dd);
                    return buffer;
                case CLASS_PALADIN:
                    switch (deity) {
                    case 5:
                        CPY(0x7a3);
                        CAT(0x7b1);
                        return buffer;
                    case 6:
                        CPY(0x7a7);
                        CAT(0x7b0);
                        return buffer;
                    case 7:
                        CPY(0x7a7);
                        CAT(0x7af);
                        return buffer;
                    case 8:
                        CPY(0x7a3);
                        CAT(0x7b2);
                        return buffer;
                    case 0xe:
                        CPY(0x7f3);
                        CAT(0x7fc);
                        CAT(0x7fd);
                        return buffer;
                    }
                    return buffer;
                case CLASS_RANGER:
                    if (startCity == 1) {
                        CPY(0x7b3);
                        CAT(0x7b4);
                        return buffer;
                    }
LAB_0044ad58:
                    CPY(0x7de);
                    CAT(0x7e0);
                    return buffer;
                case CLASS_DRUID:
                    if (startCity == 1) {
                        if (deity != 0xe) {
LAB_0044acf5:
                            CPY(0x7b3);
                            CAT(0x7b8);
                            CAT(0x7b7);
                            CAT(0x7ba);
                            return buffer;
                        }
                        CPY(0x7b3);
                        CAT(0x7b8);
                        CAT(0x7b9);
                        CAT(0x7ba);
                        return buffer;
                    }
LAB_0044ad28:
                    CPY(0x7de);
                    CAT(0x7e1);
                    return buffer;
                case CLASS_BARD:
                    switch (startCity) {
                    case 1:
                        CPY(0x7a3);
                        CAT(0x7be);
                        CAT(0x7bf);
                        return buffer;
                    case 4:
                        CPY(0x7a7);
                        CAT(0x7be);
                        CAT(0x7bf);
                        return buffer;
                    }
LAB_0044acaa:
                    CPY(0x7de);
                    CAT(0x7df);
                    return buffer;
                case CLASS_ROGUE:
                    switch (startCity) {
                    case 1:
                        if (deity == 1) {
                            CPY(0x7a3);
                            CAT(0x7c0);
                            CAT(0x7c1);
                            return buffer;
                        }
                        CPY(0x7a3);
                        CAT(0x7c0);
                        CAT(0x7c2);
                        return buffer;
                    case 4:
                        CPY(0x7a7);
                        CAT(0x7c3);
                        CAT(0x7c5);
                        return buffer;
                    }
LAB_0044ac5d:
                    CPY(0x7de);
                    CAT(0x7e2);
                    return buffer;
                }
                break;
            case RACE_HIGH_ELF:
                switch (classIndex + 1) {
                case CLASS_CLERIC:
                    CPY(0x7f3);
                    CAT(0x7fa);
                    CAT(0x7fd);
                    return buffer;
                case CLASS_PALADIN:
LAB_0044ada6:
                    CPY(0x7f3);
                    CAT(0x7fc);
                    CAT(0x7fd);
                    return buffer;
                case CLASS_WIZARD:
                    CPY(0x7f3);
                    CAT(0x7f7);
                    CAT(0x7f8);
                    CAT(0x7f9);
                    return buffer;
                case CLASS_MAGICIAN:
                    CPY(0x7f3);
                    CAT(0x7f0);
                    CAT(0x7f8);
                    CAT(0x7f2);
                    return buffer;
                case CLASS_ENCHANTER:
                    CPY(0x7f3);
                    CAT(0x7f4);
                    CAT(0x7f8);
                    CAT(0x7f6);
                    return buffer;
                default:
                    return buffer;
                }
                break;
            case RACE_BARBARIAN:
                switch (classIndex + 1) {
                case CLASS_WARRIOR:
                    CPY(0x7ec);
                    CAT(0x7eb);
                    return buffer;
                case CLASS_ROGUE:
                    CPY(0x7ec);
                    CAT(0x7ee);
                    return buffer;
                case CLASS_SHAMAN:
                    CPY(0x7ec);
                    CAT(0x7ed);
                    return buffer;
                case CLASS_BEASTLORD:
                    CPY(0x7ef);
                    return buffer;
                default:
                    return buffer;
                }
                break;
            case RACE_HALFLING:
                switch (classIndex + 1) {
                case CLASS_WARRIOR:
                    CPY(0x7e4);
                    CAT(0x7e3);
                    return buffer;
                case CLASS_CLERIC:
                    CPY(0x7e4);
                    CAT(0x7e7);
                    return buffer;
                case CLASS_PALADIN:
                    CPY(0x7e4);
                    CAT(0x7e9);
                    CAT(0x7ea);
                    return buffer;
                case CLASS_RANGER:
                    CPY(0x7e4);
                    CAT(0x7e9);
                    CAT(0x7e8);
                    return buffer;
                case CLASS_DRUID:
                    CPY(0x7e4);
                    CAT(0x7e6);
                    return buffer;
                case CLASS_ROGUE:
                    CPY(0x7e4);
                    CAT(0x7e5);
                    return buffer;
                default:
                    return buffer;
                }
                break;
            case RACE_WOOD_ELF:
                switch (classIndex + 1) {
                case CLASS_WARRIOR:
                    CPY(0x7de);
                    CAT(0x7dd);
                    return buffer;
                case CLASS_RANGER:
                    CPY(0x7de);
                    CAT(0x7e0);
                    return buffer;
                case CLASS_DRUID:
                    CPY(0x7de);
                    CAT(0x7e1);
                    return buffer;
                case CLASS_BARD:
                    CPY(0x7de);
                    CAT(0x7df);
                    return buffer;
                case CLASS_ROGUE:
                    CPY(0x7de);
                    CAT(0x7e2);
                    return buffer;
                }
                break;
            case RACE_OGRE:
                switch (classIndex + 1) {
                case CLASS_WARRIOR:
                    CPY(0x7d9);
                    CAT(0x7d8);
                    return buffer;
                case CLASS_SHADOWKNIGHT:
                    CPY(0x7d9);
                    CAT(0x7db);
                    return buffer;
                case CLASS_SHAMAN:
                    CPY(0x7d9);
                    CAT(0x7da);
                    return buffer;
                case CLASS_BEASTLORD:
                    CPY(0x7d9);
                    CAT(0x7dc);
                    return buffer;
                default:
                    return buffer;
                }
                break;
            case RACE_TROLL:
                switch (classIndex + 1) {
                case CLASS_WARRIOR:
                    CPY(0x7d4);
                    CAT(0x7d3);
                    return buffer;
                case CLASS_SHADOWKNIGHT:
                    CPY(0x7d4);
                    CAT(0x7d6);
                    return buffer;
                case CLASS_SHAMAN:
                    CPY(0x7d4);
                    CAT(0x7d5);
                    return buffer;
                case CLASS_BEASTLORD:
                    CPY(0x7d4);
                    CAT(0x7d7);
                    return buffer;
                default:
                    return buffer;
                }
                break;
            case RACE_IKSAR:
                switch (classIndex + 1) {
            case CLASS_WARRIOR:
                CPY(0x7cc);
                CAT(0x7cb);
                return buffer;
            case CLASS_SHADOWKNIGHT:
                CPY(0x7cc);
                CAT(0x7cd);
                return buffer;
            case CLASS_MONK:
                CPY(0x7ce);
                CAT(0x7d1);
                return buffer;
            case CLASS_SHAMAN:
                CPY(0x7ce);
                CAT(0x7cf);
                return buffer;
            case CLASS_NECROMANCER:
                CPY(0x7ce);
                CAT(0x7d0);
                return buffer;
            case CLASS_BEASTLORD:
                CPY(0x7ce);
                CAT(0x7d2);
                return buffer;
            default:
                return buffer;
                }
            case RACE_VAH_SHIR:
                switch (classIndex + 1) {
                case CLASS_WARRIOR:
                    CPY(0x7c6);
                    break;
                case CLASS_BARD:
                    CPY(0x7c9);
                    break;
                case CLASS_ROGUE:
                    CPY(0x7c8);
                    break;
                case CLASS_SHAMAN:
                    CPY(0x7c7);
                    break;
                case CLASS_BEASTLORD:
                    CPY(0x7ca);
                    break;
                default:
                    return buffer;
                }
                break;
            default:
                goto caseD_c;
            }
caseD_c:
    return buffer;
L_end:
    return buffer;
}
