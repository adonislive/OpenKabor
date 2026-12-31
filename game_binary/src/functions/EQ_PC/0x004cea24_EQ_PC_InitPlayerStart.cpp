// 0x004cea24 EQ_PC_InitPlayerStart  -- monster, member fn (ECX=this), RET 0xc (3 stack params)
// float fields b54/b58/b5c/b60 + ed8/eec/f00/f14 ; int d70/ec4 ; short 0x134c
// pure decision tree, zero calls. Constants are whole-number floats.
// classId dispatch = switch (subtraction chain) for equality races; if/else for range races (0xc, 6).

#include "EQ_PC.h"


// 0x004cea24
void EQ_PC::InitPlayerStart(short raceId, unsigned char classId, int cityId)
{
    unsigned int zoneId;
    short deity;

    ZoneEnterHeading = 0.0f;
    ZoneEnterY = 0.0f;
    ZoneEnterZ = 9.0f;
    ZoneEnterX = 0.0f;
    ZoneId = 1;
    if (raceId == 0x14a) {
        ZoneId = 2;
        goto LAB_004cfb7e;
    }
    else if (raceId == RACE_VAH_SHIR) {
        ZoneId = 0x9b;
        switch (classId) {
        case CLASS_WARRIOR:
            ZoneEnterY = -143.0f;
            ZoneEnterX = -535.0f;
            ZoneEnterZ = -260.0f;
LAB_004cf4c7:
            ZoneEnterHeading = 128.0f;
            break;
        case CLASS_BARD:
            ZoneEnterX = 550.0f;
            ZoneEnterZ = -104.0f;
            ZoneEnterY = 0.0f;
            ZoneEnterHeading = 385.0f;
            break;
        case CLASS_ROGUE:
            ZoneEnterY = 190.0f;
            ZoneEnterX = -300.0f;
            ZoneEnterZ = -248.0f;
            goto LAB_004cf4c7;
        case CLASS_SHAMAN:
            ZoneEnterY = 55.0f;
            ZoneEnterX = 100.0f;
            ZoneEnterZ = -260.0f;
            ZoneEnterHeading = 256.0f;
            break;
        case CLASS_BEASTLORD:
            ZoneEnterY = 275.0f;
            ZoneEnterX = 90.0f;
            ZoneEnterHeading = 0.0f;
            ZoneEnterZ = -260.0f;
            break;
        }
    }
    else if (raceId == RACE_HALFLING) {
        ZoneId = 0x13;
        switch (classId) {
        case CLASS_WARRIOR:
            ZoneEnterY = 125.0f;
            ZoneEnterX = -157.0f;
            ZoneEnterZ = 28.0f;
            break;
        case CLASS_CLERIC:
            ZoneEnterY = -227.0f;
            ZoneEnterX = -381.0f;
            ZoneEnterZ = -18.0f;
            break;
        case CLASS_PALADIN:
            ZoneEnterY = -228.0f;
            ZoneEnterX = -309.0f;
            ZoneEnterZ = -9.0f;
            ZoneEnterHeading = 384.0f;
            break;
        case CLASS_RANGER:
            ZoneEnterY = -125.0f;
            ZoneEnterX = -320.0f;
            ZoneEnterZ = -5.0f;
            ZoneEnterHeading = 430.0f;
            break;
        case CLASS_DRUID:
            ZoneEnterY = -104.0f;
            ZoneEnterX = -347.0f;
            ZoneEnterZ = -10.0f;
            break;
        case CLASS_ROGUE:
            ZoneEnterY = -34.0f;
            ZoneEnterX = -192.0f;
            goto LAB_004ceefe;
        }
    }
    else if (raceId == RACE_GNOME) {
        ZoneId = 0x37;
        switch (classId) {
        case CLASS_WARRIOR:
            ZoneEnterY = 900.0f;
            ZoneEnterX = -461.0f;
            ZoneEnterZ = -30.0f;
            break;
        case CLASS_CLERIC:
            ZoneEnterY = 1190.0f;
            ZoneEnterX = -550.0f;
            ZoneEnterZ = -39.0f;
            break;
        case CLASS_PALADIN:
            ZoneEnterY = 1281.0f;
            ZoneEnterX = -559.0f;
            ZoneEnterZ = -40.0f;
            ZoneEnterHeading = 292.0f;
            break;
        case CLASS_ROGUE:
            ZoneEnterY = 1203.0f;
            ZoneEnterX = -599.0f;
            ZoneEnterZ = -53.0f;
            break;
        case CLASS_WIZARD:
        case CLASS_MAGICIAN:
        case CLASS_ENCHANTER:
            ZoneEnterY = 1124.0f;
            ZoneEnterX = -1008.0f;
            ZoneEnterZ = 32.0f;
            break;
        }
        if (Deity == DEITY_BERTOXXULOUS) {
            ZoneEnterY = 2060.0f;
            ZoneEnterX = -588.0f;
            ZoneEnterZ = -181.0f;
        }
    }
    else if (raceId == RACE_WOOD_ELF) {
        ZoneId = 0x36;
        switch (classId) {
        case CLASS_WARRIOR:
            ZoneEnterY = 370.0f;
            ZoneEnterX = 304.0f;
            ZoneEnterZ = 76.0f;
            break;
        case CLASS_RANGER:
            ZoneEnterY = -437.0f;
            ZoneEnterX = 501.0f;
            ZoneEnterZ = 117.0f;
            goto LAB_004cfb7e;
        case CLASS_DRUID:
            ZoneEnterY = -698.0f;
            ZoneEnterX = 224.0f;
            ZoneEnterZ = 76.0f;
            break;
        case CLASS_BARD:
            ZoneEnterY = -231.0f;
            ZoneEnterX = 244.0f;
            ZoneEnterZ = 76.0f;
            break;
        case CLASS_ROGUE:
            ZoneEnterY = -501.0f;
            ZoneEnterX = -210.0f;
            ZoneEnterZ = 160.0f;
            goto LAB_004cfb7e;
        }
    }
    else if (raceId == RACE_DWARF) {
        ZoneId = 0x43;
        switch (classId) {
        case CLASS_WARRIOR:
            ZoneId = 0x3c;
            ZoneEnterY = 41.0f;
            ZoneEnterX = 304.0f;
            ZoneEnterZ = 14.0f;
            break;
        case CLASS_CLERIC:
            ZoneEnterY = 771.0f;
            ZoneEnterX = 132.0f;
LAB_004ceefe:
            ZoneEnterZ = 2.0f;
            break;
        case CLASS_PALADIN:
            ZoneEnterY = 1338.0f;
            ZoneEnterX = 113.0f;
            ZoneEnterZ = 48.0f;
            break;
        case CLASS_ROGUE:
            ZoneEnterY = 546.0f;
            ZoneEnterX = 218.0f;
            ZoneEnterZ = -33.0f;
            break;
        }
    }
    else if (raceId == RACE_OGRE) {
        ZoneId = 0x31;
        switch (classId) {
        case CLASS_WARRIOR:
            ZoneEnterY = -2.0f;
            ZoneEnterX = 71.0f;
            ZoneEnterZ = -27.0f;
            break;
        case CLASS_SHADOWKNIGHT:
            ZoneEnterY = 333.0f;
            ZoneEnterX = 9.0f;
            ZoneEnterZ = 5.0f;
            break;
        case CLASS_BEASTLORD:
            ZoneEnterY = 288.0f;
            ZoneEnterX = 1074.0f;
            goto LAB_004cef92;
        case CLASS_SHAMAN:
            ZoneEnterY = 656.0f;
            ZoneEnterX = 1006.0f;
LAB_004cef92:
            ZoneEnterZ = 80.0f;
            break;
        }
    }
    else if (raceId == RACE_TROLL) {
        ZoneId = 0x34;
        switch (classId) {
        case CLASS_WARRIOR:
            ZoneEnterY = 299.0f;
            ZoneEnterX = -94.0f;
            ZoneEnterZ = 4.0f;
            break;
        case CLASS_SHADOWKNIGHT:
            ZoneEnterY = 674.0f;
            ZoneEnterX = -436.0f;
            ZoneEnterZ = -6.0f;
            break;
        case CLASS_SHAMAN:
            ZoneEnterY = 57.0f;
            ZoneEnterX = -459.0f;
            ZoneEnterZ = 54.0f;
            break;
        case CLASS_BEASTLORD:
            ZoneEnterY = -49.0f;
            ZoneEnterX = -454.0f;
            ZoneEnterZ = 74.0f;
            break;
        }
    }
    else if (raceId == RACE_DARK_ELF) {
        ZoneId = 0x29;
        switch (classId) {
        case CLASS_WARRIOR:
            ZoneEnterY = -28.0f;
            ZoneEnterX = -1124.0f;
            ZoneEnterZ = -52.0f;
            break;
        case CLASS_CLERIC:
            ZoneId = 0x2a;
            ZoneEnterY = 539.0f;
            ZoneEnterX = -811.0f;
            ZoneEnterZ = -49.0f;
            break;
        case CLASS_SHADOWKNIGHT:
        case CLASS_NECROMANCER:
            ZoneId = 0x2a;
            ZoneEnterY = 1255.0f;
            ZoneEnterX = -1253.0f;
            ZoneEnterZ = -80.0f;
            break;
        case CLASS_ROGUE:
            ZoneId = 0x2a;
            ZoneEnterY = 667.0f;
            ZoneEnterX = -1358.0f;
            ZoneEnterZ = -108.0f;
            break;
        case CLASS_WIZARD:
            ZoneEnterY = 165.0f;
            ZoneEnterX = -885.0f;
            ZoneEnterZ = -38.0f;
            break;
        case CLASS_MAGICIAN:
            ZoneEnterY = 131.0f;
            ZoneEnterX = -915.0f;
            ZoneEnterZ = -38.0f;
            break;
        case CLASS_ENCHANTER:
            ZoneEnterY = 148.0f;
            ZoneEnterX = -951.0f;
            ZoneEnterZ = -38.0f;
            break;
        }
    }
    else if (raceId == RACE_BARBARIAN) {
        ZoneId = 0x1d;
        switch (classId) {
        case CLASS_BEASTLORD:
            ZoneEnterY = 585.0f;
            ZoneEnterX = 208.0f;
            ZoneEnterZ = 4.0f;
            break;
        case CLASS_WARRIOR:
            ZoneEnterY = 487.0f;
            ZoneEnterX = -448.0f;
            ZoneEnterZ = 4.0f;
            break;
        case CLASS_ROGUE:
            ZoneEnterY = 186.0f;
            ZoneEnterX = 171.0f;
            ZoneEnterZ = 29.0f;
            break;
        case CLASS_SHAMAN:
            ZoneEnterY = 334.0f;
            ZoneEnterX = 448.0f;
            ZoneEnterZ = -20.0f;
            break;
        }
    }
    else if (raceId == RACE_HIGH_ELF) {
        switch (classId) {
        case CLASS_CLERIC:
            ZoneId = 0x3d;
            ZoneEnterY = 14.0f;
            ZoneEnterX = -459.0f;
            ZoneEnterZ = -1.0f;
            break;
        case CLASS_PALADIN:
            ZoneId = 0x3d;
            ZoneEnterX = -284.0f;
            ZoneEnterY = 0.0f;
            ZoneEnterZ = 3.0f;
            break;
        case CLASS_WIZARD:
            ZoneId = 0x3e;
            ZoneEnterY = 425.0f;
            ZoneEnterX = -601.0f;
            ZoneEnterZ = 29.0f;
            break;
        case CLASS_MAGICIAN:
            ZoneId = 0x3e;
            ZoneEnterY = 425.0f;
            ZoneEnterX = -601.0f;
            ZoneEnterZ = 29.0f;
            break;
        case CLASS_ENCHANTER:
            ZoneId = 0x3e;
            ZoneEnterY = 425.0f;
            ZoneEnterX = -601.0f;
            ZoneEnterZ = 29.0f;
            break;
        }
    }
    else if (raceId == RACE_ERUDITE) {
        switch (classId) {
        case CLASS_CLERIC:
            {
                deity = Deity;
                if (deity == DEITY_CAZIC_THULE) {
                    ZoneId = 0x4b;
                    ZoneEnterY = 1147.0f;
                    ZoneEnterX = 504.0f;
                    ZoneEnterZ = -39.0f;
                }
                else {
                    if (deity == DEITY_PREXUS) {
                        ZoneId = 0x18;
                        ZoneEnterY = -1099.0f;
                        ZoneEnterX = -433.0f;
                        ZoneEnterZ = 66.0f;
                        goto LAB_004cf4c7;
                    }
                    if (deity == DEITY_QUELLIOUS) {
                        ZoneId = 0x18;
                        ZoneEnterY = -712.0f;
                        ZoneEnterX = -68.0f;
                        ZoneEnterZ = 66.0f;
                    }
                }
            }
            break;
        case CLASS_PALADIN:
            ZoneId = 0x18;
            ZoneEnterY = -654.0f;
            ZoneEnterX = -69.0f;
            ZoneEnterZ = 66.0f;
            break;
        case CLASS_SHADOWKNIGHT:
            ZoneId = 0x4b;
            ZoneEnterY = 880.0f;
            ZoneEnterX = 456.0f;
            ZoneEnterZ = -121.0f;
            break;
        case CLASS_NECROMANCER:
            ZoneId = 0x4b;
            ZoneEnterY = 739.0f;
            ZoneEnterX = 840.0f;
            ZoneEnterZ = -25.0f;
            break;
        case CLASS_ENCHANTER:
            ZoneId = 0x17;
            ZoneEnterY = 552.0f;
            ZoneEnterX = 745.0f;
            ZoneEnterZ = 51.0f;
            break;
        case CLASS_MAGICIAN:
            ZoneId = 0x17;
            ZoneEnterY = 716.0f;
            ZoneEnterX = 920.0f;
            ZoneEnterZ = 82.0f;
            break;
        case CLASS_WIZARD:
            ZoneId = 0x17;
            ZoneEnterY = 868.0f;
            ZoneEnterX = 744.0f;
            ZoneEnterZ = 51.0f;
            break;
        }
    }
    else if ((raceId == RACE_HUMAN) || (raceId == RACE_HALF_ELF)) {
        switch (classId) {
        case CLASS_CLERIC:
            if (Deity == DEITY_RODCET_NIFE) {
                ZoneId = 2;
                ZoneEnterY = -162.0f;
                ZoneEnterX = -259.0f;
            }
            else {
                ZoneId = 1;
                ZoneEnterY = -186.0f;
                ZoneEnterX = -441.0f;
            }
            ZoneEnterZ = 4.0f;
            if (cityId == 4) {
                ZoneId = 9;
                ZoneEnterY = -1.0f;
                ZoneEnterX = 349.0f;
                ZoneEnterZ = -9.0f;
            }
            break;
        case CLASS_DRUID:
            ZoneId = 3;
            ZoneEnterY = -207.0f;
            ZoneEnterX = -301.0f;
            ZoneEnterZ = 4.0f;
            if ((cityId == 9) && (raceId == RACE_HALF_ELF)) {
                ZoneId = 0x36;
                ZoneEnterY = -698.0f;
                ZoneEnterX = 224.0f;
                ZoneEnterZ = 76.0f;
            }
            break;
        case CLASS_RANGER:
            ZoneId = 3;
            ZoneEnterY = 146.0f;
            ZoneEnterX = -36.0f;
            ZoneEnterZ = 4.0f;
            if ((cityId == 9) && (raceId == RACE_HALF_ELF)) {
                ZoneId = 0x36;
                ZoneEnterY = -437.0f;
                ZoneEnterX = 501.0f;
                ZoneEnterZ = 117.0f;
            }
            break;
        case CLASS_PALADIN:
            if (Deity == DEITY_RODCET_NIFE) {
                ZoneId = 2;
                ZoneEnterY = -162.0f;
                ZoneEnterX = -259.0f;
LAB_004cf820:
                ZoneEnterZ = 4.0f;
            }
            else if (Deity == DEITY_KARANA) {
                ZoneId = 1;
                ZoneEnterY = -186.0f;
                ZoneEnterX = -441.0f;
                goto LAB_004cf820;
            }
            if (cityId == 4) {
                ZoneId = 8;
                ZoneEnterY = -1.0f;
                ZoneEnterX = 349.0f;
                ZoneEnterZ = -9.0f;
            }
            if (cityId == 10) {
                ZoneId = 0x3d;
                ZoneEnterX = -248.0f;
                ZoneEnterY = 0.0f;
                ZoneEnterZ = 3.0f;
            }
            break;
        case CLASS_WARRIOR:
            ZoneId = 1;
            ZoneEnterY = 58.0f;
            ZoneEnterX = -544.0f;
            ZoneEnterZ = 32.0f;
            if (cityId == 4) {
                ZoneId = 9;
                ZoneEnterY = -279.0f;
                ZoneEnterX = -42.0f;
                ZoneEnterZ = -10.0f;
            }
            if ((cityId == 9) && (raceId == RACE_HALF_ELF)) {
                ZoneId = 0x36;
                ZoneEnterY = 370.0f;
                ZoneEnterX = 304.0f;
                ZoneEnterZ = 76.0f;
            }
            break;
        case CLASS_ROGUE:
            ZoneId = 2;
            ZoneEnterY = 54.0f;
            ZoneEnterX = 358.0f;
            ZoneEnterZ = 4.0f;
            if (cityId == 4) {
                ZoneId = 10;
                ZoneEnterY = -318.0f;
                ZoneEnterX = -789.0f;
                ZoneEnterZ = -109.0f;
            }
            if ((cityId == 9) && (raceId == RACE_HALF_ELF)) {
                ZoneId = 0x36;
                ZoneEnterY = -501.0f;
                ZoneEnterX = -210.0f;
                ZoneEnterZ = 160.0f;
            }
            break;
        case CLASS_BARD:
            ZoneId = 1;
            ZoneEnterY = 537.0f;
            ZoneEnterX = -110.0f;
            ZoneEnterZ = 4.0f;
            if (cityId == 4) {
                ZoneId = 8;
                ZoneEnterY = -92.0f;
                ZoneEnterZ = 4.0f;
                ZoneEnterX = 507.0f;
            }
            if ((cityId == 9) && (raceId == RACE_HALF_ELF)) {
                ZoneId = 0x36;
                ZoneEnterY = -231.0f;
                ZoneEnterX = 244.0f;
                ZoneEnterZ = 76.0f;
            }
            break;
        case CLASS_WIZARD:
        case CLASS_MAGICIAN:
        case CLASS_ENCHANTER:
            ZoneId = 1;
            if (Deity == DEITY_BERTOXXULOUS) {
                ZoneEnterY = -22.0f;
                ZoneEnterX = -433.0f;
                ZoneEnterZ = -24.0f;
            }
            else {
                ZoneEnterY = 351.0f;
                ZoneEnterX = -587.0f;
                ZoneEnterZ = 4.0f;
            }
            if (cityId == 4) {
                ZoneId = 9;
                ZoneEnterY = 97.0f;
                ZoneEnterX = -631.0f;
                ZoneEnterZ = -38.0f;
            }
            break;
        case CLASS_SHADOWKNIGHT:
        case CLASS_NECROMANCER:
            ZoneId = 1;
            ZoneEnterY = -22.0f;
            ZoneEnterX = -433.0f;
            ZoneEnterZ = -24.0f;
            if (cityId == 4) {
                ZoneEnterY = -141.0f;
                ZoneId = 10;
                ZoneEnterX = -290.0f;
                ZoneEnterZ = -80.0f;
            }
            break;
        case CLASS_MONK:
            ZoneId = 2;
            ZoneEnterY = 342.0f;
            ZoneEnterX = 384.0f;
            ZoneEnterZ = 4.0f;
            if (cityId == 4) {
                ZoneId = 9;
                ZoneEnterY = -196.0f;
                ZoneEnterX = -790.0f;
                ZoneEnterZ = -24.0f;
            }
        }
        if (Deity == DEITY_INNORUUK) {
            ZoneEnterY = -141.0f;
            ZoneId = 10;
            ZoneEnterX = -290.0f;
            ZoneEnterZ = -80.0f;
        }
    }
    else if (raceId == RACE_IKSAR) {
        switch (classId) {
        case CLASS_WARRIOR:
            ZoneId = 0x6a;
            ZoneEnterY = -531.0f;
            ZoneEnterX = -125.0f;
            ZoneEnterZ = 3.0f;
            break;
        case CLASS_SHADOWKNIGHT:
            ZoneId = 0x6a;
            ZoneEnterY = 1029.0f;
            ZoneEnterX = -188.0f;
            ZoneEnterZ = 72.0f;
            break;
        case CLASS_MONK:
            ZoneId = 0x6a;
            ZoneEnterY = 426.0f;
            ZoneEnterX = -96.0f;
            ZoneEnterZ = 5.0f;
            break;
        case CLASS_SHAMAN:
            ZoneId = 0x6a;
            ZoneEnterY = 1017.0f;
            ZoneEnterX = -189.0f;
            ZoneEnterZ = 17.0f;
            break;
        case CLASS_NECROMANCER:
            ZoneId = 0x52;
            ZoneEnterY = 311.0f;
            ZoneEnterX = 767.0f;
            ZoneEnterZ = 46.0f;
            break;
        case CLASS_BEASTLORD:
            ZoneId = 0x6a;
            ZoneEnterY = 1032.0f;
            ZoneEnterX = -189.0f;
            ZoneEnterZ = 44.0f;
            break;
        default:
            ZoneId = 0x4e;
            ZoneEnterZ = -7.0f;
            ZoneEnterY = 0.0f;
            ZoneEnterX = 0.0f;
            break;
        }
    }
LAB_004cfb7e:
    switch (ZoneId) {
    case 1:
    case 2:
        BindY[0] = 646.0f;
        zoneId = 2;
        BindX[0] = -131.0f;
        BindZ[0] = 5.0f;
        break;
    case 8:
    case 9:
    case 10:
        BindY[0] = 247.0f;
        zoneId = 9;
        BindX[0] = 359.0f;
        BindZ[0] = -22.0f;
        break;
    case 0x13:
        BindY[0] = 271.0f;
        zoneId = 0x21;
        BindX[0] = -2126.0f;
        BindZ[0] = -3.0f;
        break;
    case 0x17:
    case 0x18:
        BindY[0] = 2230.0f;
        zoneId = 0x26;
        BindX[0] = 67.0f;
        BindZ[0] = -44.0f;
        break;
    case 0x1d:
        BindY[0] = 3139.0f;
        zoneId = 0x1e;
        BindX[0] = 629.0f;
        BindZ[0] = -57.0f;
        break;
    case 0x28:
    case 0x29:
    case 0x2a:
        BindY[0] = 2048.0f;
        zoneId = 0x19;
        BindX[0] = -775.0f;
        BindZ[0] = 44.0f;
        break;
    case 0x31:
        BindY[0] = 1103.0f;
        zoneId = 0x2f;
        BindX[0] = 948.0f;
        BindZ[0] = 31.0f;
        break;
    case 0x34:
        BindY[0] = -2408.0f;
        zoneId = 0x2e;
        BindX[0] = -339.0f;
        BindZ[0] = -14.0f;
        break;
    case 0x36:
        BindY[0] = 192.0f;
        zoneId = 0x36;
        BindX[0] = 64.0f;
        BindZ[0] = 35.0f;
        break;
    case 0x37:
        BindY[0] = -1668.0f;
        zoneId = 0x38;
        BindX[0] = 636.0f;
        BindZ[0] = -106.0f;
        break;
    case 0x3c:
    case 0x43:
        BindY[0] = 2610.0f;
        zoneId = 0x44;
        BindX[0] = -251.0f;
        BindZ[0] = 84.0f;
        break;
    case 0x3d:
    case 0x3e:
        BindY[0] = -2040.0f;
        zoneId = 0x36;
        BindX[0] = -2194.0f;
        BindZ[0] = 55.0f;
        break;
    default:
        BindY[0] = 4850.0f;
        zoneId = 4;
        BindX[0] = -46.0f;
        BindZ[0] = 4.0f;
        break;
    case 0x4b:
        BindY[0] = 800.0f;
        zoneId = 0x4b;
        BindX[0] = 200.0f;
        BindZ[0] = 0.0f;
        break;
    }
LAB_004cfe1b:
    if (raceId == RACE_IKSAR) {
        BindY[0] = -2394.0f;
        zoneId = 0x4e;
        BindX[0] = 3244.0f;
        BindZ[0] = 12.0f;
    }
    else if (raceId == RACE_VAH_SHIR) {
        zoneId = 0x9b;
        BindY[0] = -1132.0f;
        Unknown0F14[0] = 0.0f;
        BindX[0] = 86.0f;
        BindZ[0] = -187.0f;
    }
    BindZoneId[0] = zoneId;
    for (int i = 1; i < 5; i++) {
            BindZoneId[i] = BindZoneId[0];
            BindY[i] = BindY[0];
            BindX[i] = BindX[0];
            BindZ[i] = BindZ[0];
    }
}
