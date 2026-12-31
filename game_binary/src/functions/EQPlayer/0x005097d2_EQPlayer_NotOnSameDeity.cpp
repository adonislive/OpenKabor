// 0x005097d2 EQPlayer_NotOnSameDeity
#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
int EQPlayer::NotOnSameDeity(EQPlayer* targetEntity, EQ_Spell* spell)   // 0x005097d2
{
    int myDeity;
    int targetDeity;

    if (this != 0) {
        if (targetEntity != 0) {
            if (targetEntity->IsGameMaster != 0) {
                if (spell == 0)
                    return 0;
            }
        }
        myDeity = (int)(short)Deity;   // signed load (movsx)
    } else {
        myDeity = 0;
    }

    if (targetEntity != 0)
        targetDeity = (int)(short)targetEntity->Deity;
    else
        targetDeity = 0;

    switch (myDeity) {
    case DEITY_EROLLISI_MARR:
    case DEITY_MITHANIEL_MARR:
    case DEITY_QUELLIOUS:
    case DEITY_RODCET_NIFE:
    case DEITY_TUNARE:
        if (targetDeity == DEITY_EROLLISI_MARR) return 0;
        if (targetDeity == DEITY_MITHANIEL_MARR) return 0;
        if (targetDeity == DEITY_RODCET_NIFE) return 0;
        if (targetDeity == DEITY_QUELLIOUS) return 0;
        if (targetDeity == DEITY_TUNARE) break;
        return 1;
    case DEITY_BRELL_SERILIS:
    case DEITY_BRISTLEBANE:
    case DEITY_KARANA:
    case DEITY_PREXUS:
    case DEITY_SOLUSEK_RO:
    case DEITY_THE_TRIBUNAL:
    case DEITY_VEESHAN:
        if (targetDeity == DEITY_BRELL_SERILIS) return 0;
        if (targetDeity == DEITY_BRISTLEBANE) return 0;
        if (targetDeity == DEITY_KARANA) return 0;
        if (targetDeity == DEITY_PREXUS) return 0;
        if (targetDeity == DEITY_SOLUSEK_RO) return 0;
        if (targetDeity == DEITY_THE_TRIBUNAL) return 0;
        if (targetDeity == DEITY_VEESHAN) break;
        return 1;
    case DEITY_BERTOXXULOUS:
    case DEITY_CAZIC_THULE:
    case DEITY_INNORUUK:
    case DEITY_RALLOS_ZEK:
        if (targetDeity == DEITY_BERTOXXULOUS) return 0;
        if (targetDeity == DEITY_CAZIC_THULE) return 0;
        if (targetDeity == DEITY_INNORUUK) return 0;
        if (targetDeity == DEITY_RALLOS_ZEK) break;
        return 1;
    default:
        return 0;
    }
    return 0;
}
