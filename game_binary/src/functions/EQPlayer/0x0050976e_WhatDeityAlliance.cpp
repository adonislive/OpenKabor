#include "EQ_Character.h"   // the constants this file now names

// 0x0050976e WhatDeityAlliance
int WhatDeityAlliance(int deityId)   // 0x0050976e
{
    int result;
    switch (deityId) {
    case DEITY_EROLLISI_MARR:
    case DEITY_MITHANIEL_MARR:
    case DEITY_QUELLIOUS:
    case DEITY_RODCET_NIFE:
    case DEITY_TUNARE:
        result = 1;
        break;
    case DEITY_BRELL_SERILIS:
    case DEITY_BRISTLEBANE:
    case DEITY_KARANA:
    case DEITY_PREXUS:
    case DEITY_SOLUSEK_RO:
    case DEITY_THE_TRIBUNAL:
    case DEITY_VEESHAN:
        result = 2;
        break;
    case DEITY_BERTOXXULOUS:
    case DEITY_CAZIC_THULE:
    case DEITY_INNORUUK:
    case DEITY_RALLOS_ZEK:
        result = 3;
        break;
    default:
        return 0;
    }
    return result;
}
