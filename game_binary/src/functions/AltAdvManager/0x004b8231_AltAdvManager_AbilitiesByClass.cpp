// v68 = v57 + case8-high/case10-high demoted; case e low = sole return 0 owner
// 0x004b8231 AltAdvManager_AbilitiesByClass
// MMOBUGS's list, Mac (__ZN13AltAdvManager16AbilitiesByClassEii) and PPC name it, the same signature; ours was
// Add_MGB_for_Beastlords_fix. It says whether a class may have an ability: general ids first, then a switch by class.

#include "AltAdvManager.h"
#include "EQ_Character.h"   // the constants this file now names
int AltAdvManager::AbilitiesByClass(int characterClass, int abilityId)   // 0x004b8231
{
    if (abilityId <= 0) goto sw;
    if (abilityId <= 0xd) goto yes;
    if (abilityId <= 0xe) goto sw;
    if (abilityId <= 0x11) goto yes;
    if (abilityId <= 0x80) goto sw;
    if (abilityId <= 0x8e) goto yes;
    if (abilityId == 0xe1) goto yes;
sw:
    switch (characterClass - 1) {
    case CLASS_WARRIOR - 1:
    case CLASS_MONK - 1:
    case CLASS_ROGUE - 1:
        if (abilityId >= 0x1c) {
            if (abilityId <= 0x22) goto yes;
            if (abilityId == 0x69) goto yes;
            if (abilityId > 0x93) {
                if (abilityId <= 0x95) goto yes;
                if (abilityId <= 0x96) break;
                if (abilityId > 0x98) break;
                goto yes;
            }
        }
        break;
    case CLASS_PALADIN - 1:
    case CLASS_RANGER - 1:
    case CLASS_BEASTLORD - 1:
        if (abilityId <= 0x22) {
            if (abilityId >= 0x1c) goto yes;
            if (abilityId >= 0x12) {
                if (abilityId <= 0x13) goto yes;
                if (abilityId == 0x15) goto yes;
                if (abilityId > 0x16) {
                    if (abilityId <= 0x18) goto yes;
                }
            }
        } else {
            if (abilityId >= 0x92) {
                if (abilityId <= 0x95) goto yes;
                if (abilityId > 0x96) {
                    if (abilityId <= 0x98) goto yes;
                    if (abilityId == 0xe0) goto yes;
                }
            }
        }
        break;
    case CLASS_CLERIC - 1:
    case CLASS_DRUID - 1:
    case CLASS_SHAMAN - 1:
        if (abilityId <= 0x22) {
            if (abilityId >= 0x21) goto yes;
            if (abilityId >= 0x12) {
                if (abilityId <= 0x15) goto yes;
                if (abilityId > 0x16) {
                    if (abilityId <= 0x18) goto yes;
                    if (abilityId == 0x1c) goto yes;
                }
            }
        } else {
            if (abilityId >= 0x90) {
                if (abilityId <= 0x93) goto yes;
                if (abilityId > 0x96) {
                    if (abilityId <= 0x99) goto yes;
                    if (abilityId == 0xe0) goto yes;
                }
            }
        }
        break;
    case CLASS_SHADOWKNIGHT - 1:
        if (abilityId >= 0x17) {
            if (abilityId <= 0x22) goto yes;
            if (abilityId > 0x93) {
                if (abilityId <= 0x98) goto yes;
                if (abilityId == 0xe0) goto yes;
            }
        }
        break;
    case CLASS_BARD - 1:
        break;
    case CLASS_NECROMANCER - 1:
    case CLASS_WIZARD - 1:
    case CLASS_MAGICIAN - 1:
    case CLASS_ENCHANTER - 1:
        if (abilityId <= 0x91) {
            if (abilityId >= 0x90) goto yes;
            if (abilityId == 0x14) goto yes;
            if (abilityId > 0x16) {
                if (abilityId <= 0x1c) goto yes;
                if (abilityId > 0x20) {
                    if (abilityId <= 0x22) goto yes;
                }
            }
        } else {
            if (abilityId >= 0x96) {
                if (abilityId <= 0x98) goto yes;
                if (abilityId == 0xe0) goto yes;
            }
        }
        break;
    }

    switch (characterClass - 1) {
    case CLASS_WARRIOR - 1:
        if (abilityId <= 0xb5) {
            if (abilityId == 0xb5) goto yes;
            if (abilityId <= 0x78) {
                if (abilityId == 0x78) goto yes;
                if (abilityId == 0x51) goto yes;
                if (abilityId == 0x68) goto yes;
                if (abilityId <= 0x6b) return 0;
                if (abilityId <= 0x70) goto yes;
                goto no;
            } else {
                if (abilityId == 0x8f) goto yes;
                if (abilityId <= 0xa2) return 0;
                if (abilityId <= 0xa4) goto yes;
                if (abilityId == 0xa8) goto yes;
                return 0;
            }
        } else {
            switch (abilityId) {
            case 0xb7:
            case 0xbd:
            case 0xc5:
            case 0xca:
            case 0xd2:
            case 0xd5:
            case 0xde:
                goto yes;
            }
            goto no;
        }
    case CLASS_PALADIN - 1:
        if (abilityId <= 0xa8) {
            if (abilityId == 0xa8) goto yes;
            if (abilityId == 0x23) goto yes;
            if (abilityId <= 0x48) return 0;
            if (abilityId <= 0x4f) goto yes;
            if (abilityId == 0x68) goto yes;
            if (abilityId <= 0x76) return 0;
            if (abilityId <= 0x78) goto yes;
            if (abilityId == 0x8f) goto yes;
            return 0;
        } else {
            switch (abilityId) {
            case 0xb4:
            case 0xbc:
            case 0xc4:
            case 0xc8:
            case 0xcb:
                goto yes;
            }
            goto no;
        }
    case CLASS_RANGER - 1:
        if (abilityId <= 0xa8) {
            if (abilityId == 0xa8) goto yes;
            if (abilityId == 0x23) goto yes;
            if (abilityId <= 0x4f) return 0;
            if (abilityId <= 0x54) goto yes;
            if (abilityId == 0x68) goto yes;
            if (abilityId <= 0x76) return 0;
            if (abilityId <= 0x78) goto yes;
            goto no;
        } else {
            if (abilityId == 0xb8) goto yes;
            if (abilityId == 0xbd) goto yes;
            if (abilityId == 0xca) goto yes;
            if (abilityId <= 0xd9) return 0;
            if (abilityId > 0xdb) goto no;
            goto yes;
        }
    case CLASS_SHADOWKNIGHT - 1:
        if (abilityId <= 0xa8) {
        if (abilityId == 0xa8) goto yes;
        if (abilityId <= 0x78) {
            if (abilityId >= 0x77) goto yes;
            if (abilityId < 0x4e) return 0;
            if (abilityId <= 0x4f) goto yes;
            if (abilityId <= 0x54) return 0;
            if (abilityId <= 0x59) goto yes;
            if (abilityId == 0x68) goto yes;
            return 0;
        }
        switch (abilityId) {
        case 0x7d:
        case 0x8f:
            goto yes;
        }
    default:
        return 0;
        }
        switch (abilityId) {
        case 0xbc:
        case 0xc6:
        case 0xc9:
        case 0xcb:
        case 0xd6:
        case 0xdc:
            goto yes;
        }
        goto no;
    case CLASS_ROGUE - 1:
        if (abilityId <= 0x7c) {
            if (abilityId == 0x7c) goto yes;
            if (abilityId == 0x51) goto yes;
            if (abilityId <= 0x65) return 0;
            if (abilityId <= 0x68) goto yes;
            if (abilityId == 0x6b) goto yes;
            if (abilityId <= 0x77) return 0;
            if (abilityId <= 0x7a) goto yes;
            goto no;
        } else {
            if (abilityId < 0xa6) return 0;
            if (abilityId <= 0xa8) goto yes;
            if (abilityId == 0xbd) goto yes;
            if (abilityId <= 0xcb) return 0;
            if (abilityId <= 0xcd) goto yes;
            if (abilityId <= 0xd0) return 0;
            if (abilityId > 0xd2) goto no;
            goto yes;
        }
    case CLASS_BARD - 1:
        if (abilityId <= 0x7b) {
            if (abilityId >= 0x76) goto yes;
            if (abilityId <= 0x5a) {
                if (abilityId == 0x5a) goto yes;
                if (abilityId < 0x17) return 0;
                if (abilityId <= 0x1a) goto yes;
                if (abilityId <= 0x1b) return 0;
                if (abilityId <= 0x22) goto yes;
                if (abilityId == 0x51) goto yes;
                return 0;
            } else {
                if (abilityId == 0x5e) goto yes;
                if (abilityId == 0x73) goto yes;
                return 0;
            }
        } else {
            if (abilityId <= 0xc7) {
                if (abilityId == 0xc7) goto yes;
                if (abilityId < 0x94) return 0;
                if (abilityId <= 0x98) goto yes;
                if (abilityId == 0xbb) goto yes;
                if (abilityId <= 0xbe) return 0;
                if (abilityId <= 0xc0) goto yes;
                goto no;
            } else {
                if (abilityId < 0xd3) return 0;
                if (abilityId <= 0xd4) goto yes;
                if (abilityId == 0xe0) goto yes;
                goto no;
            }
        }
    case CLASS_MONK - 1:
        if (abilityId <= 0xa5) {
            if (abilityId == 0xa5) goto yes;
            if (abilityId == 0x51) goto yes;
            if (abilityId <= 0x60) return 0;
            if (abilityId <= 0x65) goto yes;
            if (abilityId == 0x68) goto yes;
            if (abilityId == 0x74) goto yes;
            if (abilityId == 0x78) goto yes;
            if (abilityId == 0x7a) goto yes;
            return 0;
        } else {
            switch (abilityId) {
            case 0xa8:
            case 0xb6:
            case 0xbd:
            case 0xca:
            case 0xce:
            case 0xd2:
                return 1;
            }
            return 0;
        }
    case CLASS_CLERIC - 1:
        if (abilityId <= 0xa9) {
            if (abilityId == 0xa9) goto yes;
            if (abilityId < 0x23) return 0;
            if (abilityId <= 0x29) goto yes;
            if (abilityId == 0x71) goto yes;
            if (abilityId <= 0x99) return 0;
            if (abilityId <= 0x9c) goto yes;
            goto no;
        } else {
            switch (abilityId) {
            case 0xb2:
            case 0xc2:
            case 0xd7:
                goto yes;
            }
            goto no;
        }
    case CLASS_DRUID - 1:
        if (abilityId <= 0x9f) {
            if (abilityId == 0x9f) goto yes;
            if (abilityId == 0x23) goto yes;
            if (abilityId <= 0x29) return 0;
            if (abilityId <= 0x2e) goto yes;
            if (abilityId == 0x50) goto yes;
            if (abilityId == 0x71) goto yes;
            return 0;
        } else {
            switch (abilityId) {
            case 0xaa:
            case 0xb9:
            case 0xbe:
            case 0xd7:
                goto yes;
            }
            goto no;
        }
    case CLASS_SHAMAN - 1:
        if (abilityId <= 0x9e) {
            if (abilityId == 0x9e) goto yes;
            if (abilityId == 0x23) goto yes;
            if (abilityId <= 0x2e) return 0;
            if (abilityId <= 0x32) goto yes;
            if (abilityId == 0x71) goto yes;
            if (abilityId == 0x7d) goto yes;
            return 0;
        } else {
            if (abilityId == 0xab) goto yes;
            if (abilityId <= 0xaf) return 0;
            if (abilityId <= 0xb1) goto yes;
            if (abilityId == 0xd7) goto yes;
            goto no;
        }
    case CLASS_NECROMANCER - 1:
        if (abilityId <= 0x7d) {
            if (abilityId == 0x7d) goto yes;
            if (abilityId == 0x23) goto yes;
            if (abilityId == 0x25) goto yes;
            if (abilityId == 0x2e) goto yes;
            if (abilityId == 0x3a) goto yes;
            if (abilityId <= 0x43) return 0;
            if (abilityId <= 0x48) goto yes;
            goto no;
        } else {
            if (abilityId == 0xa1) goto yes;
            if (abilityId <= 0xae) return 0;
            if (abilityId <= 0xb0) goto yes;
            if (abilityId == 0xc1) goto yes;
            if (abilityId <= 0xd5) return 0;
            if (abilityId > 0xd7) goto no;
            goto yes;
        }
    case CLASS_WIZARD - 1:
        if (abilityId <= 0xac) {
            if (abilityId == 0xac) goto yes;
            if (abilityId <= 0x72) {
                if (abilityId == 0x72) goto yes;
                if (abilityId < 0x2a) return 0;
                if (abilityId <= 0x2c) goto yes;
                if (abilityId <= 0x33) return 0;
                if (abilityId <= 0x35) goto yes;
                goto no;
            } else {
                if (abilityId == 0x75) goto yes;
                if (abilityId <= 0x9e) return 0;
                if (abilityId <= 0xa0) goto yes;
                goto no;
            }
        } else {
            switch (abilityId) {
            case 0xb3:
            case 0xd0:
            case 0xd8:
            case 0xe2:
                goto yes;
            }
            goto no;
        }
    case CLASS_MAGICIAN - 1:
        if (abilityId <= 0xae) {
            if (abilityId == 0xae) goto yes;
            if (abilityId == 0x23) goto yes;
            if (abilityId == 0x3a) goto yes;
            if (abilityId <= 0x3b) return 0;
            if (abilityId <= 0x43) goto yes;
            if (abilityId == 0x7d) goto yes;
            if (abilityId <= 0xa0) return 0;
            if (abilityId <= 0xa2) goto yes;
            goto no;
        } else {
            switch (abilityId) {
            case 0xb0:
            case 0xcf:
            case 0xd7:
            case 0xdf:
                goto yes;
            }
            goto no;
        }
    case CLASS_ENCHANTER - 1:
        if (abilityId <= 0x9d) {
            if (abilityId == 0x9d) goto yes;
            if (abilityId == 0x15) goto yes;
            if (abilityId == 0x23) goto yes;
            if (abilityId == 0x2e) goto yes;
            if (abilityId == 0x30) goto yes;
            if (abilityId <= 0x36) return 0;
            if (abilityId <= 0x39) goto yes;
            if (abilityId == 0x71) goto yes;
            return 0;
        } else {
            switch (abilityId) {
            case 0xad:
            case 0xb0:
            case 0xc3:
            case 0xd7:
            case 0xd9:
            case 0xdd:
                goto yes;
            }
            goto no;
        }
    case CLASS_BEASTLORD - 1:
        if (abilityId <= 0x80) {
            if (abilityId >= 0x7d) goto yes;
            if (abilityId == 0x3a) goto yes;
            if (abilityId == 0x51) goto yes;
            if (abilityId == 0x68) goto yes;
            if (abilityId <= 0x76) return 0;
            if (abilityId <= 0x78) goto yes;
            return 0;
        } else {
            switch (abilityId) {
            case 0xa1:
            case 0xa8:
            case 0xb0:
            case 0xba:
                goto yes;
            }
            goto no;
        }
    }
no:
    return 0;
yes:
    return 1;
}
