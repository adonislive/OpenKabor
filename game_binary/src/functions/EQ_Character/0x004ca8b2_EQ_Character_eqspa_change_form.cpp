#include "EQ_Spell.h"
// 0x004ca8b2 EQ_Character_eqspa_change_form
// MMOBUGS's list (EQClasses.cpp:4297), Mac (__ZN12EQ_Character17eqspa_change_formEP8EQ_SpellssP9EQ_Affect) and PPC
// (eqspa_change_form__12EQ_CharacterFP8EQ_SpellssP9EQ_Affect) name it as our code does; the label was the address name
// EQ_Character::g_0x004ca8b2, with a draft note.
// Remove /Oa to prevent CSE creating virtual entity that beats this for ESI

#include <string.h>  // strcat, memset (the real C runtime header)
extern "C" {
}

#include "EQPlayer.h"


#include "EQ_Character.h"

struct LocalSpawnInfo {
    unsigned short spawnId;
    short newRaceId;
    char  genderType;
    char  textureType;
    unsigned char unused2;
    unsigned char _pad1;
    unsigned short unused1;
    unsigned char colorRed;
    unsigned char colorBlue;
    unsigned char colorGreen;
    unsigned char colorAlpha;
    unsigned char _pad2[2];
    unsigned int  colorValue;
};
#include "CDisplay.h"
#include "EQPMInfo.h"
// 0x004ca8b2

int EQ_Character::eqspa_change_form(EQ_Spell* spellData,
                                      short spellId, short raceId, _GAMEBUFFINFO* buffSlot)
{
    void* actorTagType = 0;
    char actorTagBuffer[128];
    LocalSpawnInfo li;

    memset(&li, 0, 0x14);  // 0x005c6810

    if (Unknown0D14 == 1) return 0;

    EQPlayer* entity = SpawnInfo;
    if (entity == 0) return 0;

    li.spawnId = entity->SpawnId;
    li.colorGreen = 0xff;
    li.colorAlpha = 0xff;
    li.colorRed   = 0xff;
    li.colorBlue  = 0xff;
    li.colorValue = 0xffffffff;

    if (raceId < 0xd || raceId == RACE_ZOMBIE || raceId == RACE_IKSAR || raceId == RACE_VAH_SHIR) {
        unsigned int charClass = (unsigned int)spellData->AoeDuration;
        if (charClass > 0) {
            if (charClass == 4) {
                if (Gender == GENDER_MALE)
                    li.genderType = 1;
                else if (Gender == GENDER_FEMALE)
                    li.genderType = 0;
            } else {
                li.genderType = (char)spellData->AoeDuration - 1;
            }
        } else {
            li.genderType = Gender;
        }
    } else {
        li.genderType = 2;
    }

    li.newRaceId = raceId;
    li.textureType = (char)(int)spellData->AERange;

    if (spellId == 0x597 || spellId == 0x32) {
        short tv = Race;
        li.textureType = 0;
        if (tv == RACE_TROLL || tv == RACE_IKSAR) {
            li.textureType = 1;
        } else if (tv == RACE_BARBARIAN) {
            li.textureType = (char)tv;
        }
    }

    li.unused2 = 0xff;
    *(short*)&li.unused1 = -1;

    if (raceId == 0x8f) {
        actorTagType = (void*)0x8;
    } else if (raceId == 0x8e) {
        actorTagType = (void*)0x7;
    }

    if (li.textureType == 0) {
        if (entity->LegalPlayerRace(raceId) != 0) { // 0x0050bd9d
            li.textureType = -1;
        }
    }

    if (actorTagType != 0) {
        if (g_pDisplay->GetNearestActorTag(actorTagBuffer, actorTagType, SpawnInfo) != 1) { // 0x004aa727
            buffSlot->BuffType = 0;
            buffSlot->SpellId = -1;
            buffSlot->CasterLevel = 0;
            buffSlot->Modifier = 0;
            buffSlot->Ticks = 0;
            buffSlot->Counters = 0;
            return 0;
        }
    }

    if (SpawnInfo->ActorInfo != 0 && SpawnInfo->SpawnId == 0) {
        SpawnInfo->Gender = li.genderType;
        SpawnInfo->Race = li.newRaceId;
        SpawnInfo->Texture = li.textureType;
        SpawnInfo->GetActorTag(SpawnInfo->ActorInfo->ActorDef); // 0x0050845d
        strcat(SpawnInfo->ActorInfo->ActorDef, "_ACTORDEF");  // 0x005c63d0; 0x005fc574
        SpawnInfo->SetHeights(); // 0x0051f79b
    }

    return 1;
}
