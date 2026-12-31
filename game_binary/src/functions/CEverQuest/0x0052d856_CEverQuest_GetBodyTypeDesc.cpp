
// 0x0052d856 CEverQuest_GetBodyTypeDesc


#include "StringTable.h"
#include "EQ_Character.h"   // the constants this file now names

#include "CEverQuest.h"
char* CEverQuest::GetBodyTypeDesc(short bodyType)   // 0x0052d856
{
    switch ((int)bodyType) {
    case BODYTYPE_HUMANOID: return g_pStringTable->getString(STR_HUMANOID, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_LYCANTHROPE: return g_pStringTable->getString(STR_LYCANTHROPE_BODYTYPE, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_UNDEAD: return g_pStringTable->getString(STR_UNDEAD, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_GIANT: return g_pStringTable->getString(STR_GIANT, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_CONSTRUCT: return g_pStringTable->getString(STR_CONSTRUCT, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_EXTRAPLANAR: return g_pStringTable->getString(STR_EXTRAPLANAR, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_MAGICAL: return g_pStringTable->getString(STR_MAGICAL, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_VAMPYRE: return g_pStringTable->getString(STR_VAMPYRE_BODYTYPE, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_ATENHA_RA: return g_pStringTable->getString(STR_ATENHA_RA, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_GREATER_AKHEVA: return g_pStringTable->getString(STR_GREATER_AKHEVA, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_KHATI_SHA: return g_pStringTable->getString(STR_KHATI_SHA, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_ZEK: return g_pStringTable->getString(STR_ZEK, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_ANIMAL: return g_pStringTable->getString(STR_ANIMAL, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_INSECT: return g_pStringTable->getString(STR_INSECT, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_MONSTER: return g_pStringTable->getString(STR_MONSTER_BODYTYPE, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_ELEMENTAL: return g_pStringTable->getString(STR_ELEMENTAL_BODYTYPE, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_PLANT: return g_pStringTable->getString(STR_PLANT, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_DRAGON: return g_pStringTable->getString(STR_DRAGON_BODYTYPE, 0); // 0x007f9490; 0x00550efe
    case BODYTYPE_SUMMONED_CREATURE: return g_pStringTable->getString(STR_SUMMONED_CREATURE, 0); // 0x007f9490; 0x00550efe
    default: return g_pStringTable->getString(STR_UNKNOWN_BODYTYPE, 0); // 0x007f9490; 0x00550efe
    }
}
