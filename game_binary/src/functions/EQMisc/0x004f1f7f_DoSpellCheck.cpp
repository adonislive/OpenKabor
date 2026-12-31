#include "EQ_Spell.h"
#include "SpellManager.h"
#include <string.h>  // memset (the real C runtime header)
extern "C" bool IsValidSpellIndex(int);               // 0x004d79ea; IsValidSpellIndex

int DoSpellCheck(int spellId, int* spellDataBuffer, int)   // 0x004f1f7f
   // 1 unused trailing parameter(s): every caller passes 3 (cdecl, caller cleans up) -
{
    EQ_Spell* spellPtr;
    unsigned char* srcBytePtr;
    short* destWordPtr;
    int copyCounter;
    int index;
    unsigned char* destBytePtr;

    memset(spellDataBuffer, 0, 0xb0);  // 0x005c6810
    if (!IsValidSpellIndex(spellId))   // 0x004d79ea
        return 0;
    if (spellId < 0 || spellId >= 4000)
        spellPtr = g_pSpellManager->DefaultSpell;
    else
        spellPtr = g_pSpellManager->Spells[spellId];
    if (spellPtr == 0)
        return 0;

    // Left on purpose (checked): a 0xB0-byte copy of the spell's fields at these offsets. No record in our code has this
    // layout; Zeal and MMOBUGS do not mention this function; Mac's member tables have no spell record of 0xB0. The only caller,
    // EQ_Character::HitBySpell, passes a scratch buffer (12 ints and 128 chars) and reads none of it back.
    *spellDataBuffer = spellId;
    ((float*)spellDataBuffer)[1] = spellPtr->Range;
    ((float*)spellDataBuffer)[2] = spellPtr->PushBack;
    ((float*)spellDataBuffer)[3] = spellPtr->PushUp;
    spellDataBuffer[4] = spellPtr->CastTime;
    spellDataBuffer[5] = spellPtr->FizzleTime;
    spellDataBuffer[6] = spellPtr->RecastTime;
    spellDataBuffer[7] = spellPtr->DurationType;
    spellDataBuffer[8] = spellPtr->DurationValue1;
    spellDataBuffer[9] = spellPtr->AoeDuration;
    *(unsigned short*)((char*)spellDataBuffer + 0x28) = (unsigned short)spellPtr->Mana;

    for (index = 0; index < 0xc; index++) {
        *(short*)((char*)spellDataBuffer + 0x2a + index * 2) = spellPtr->Base[index];
        *(short*)((char*)spellDataBuffer + 0x42 + index * 2) = spellPtr->Max[index];
        *((char*)spellDataBuffer + 0x72 + index) = (char)spellPtr->Calc[index];
        *((char*)spellDataBuffer + 0x7e + index) = (char)spellPtr->Attrib[index];
    }

    for (copyCounter = 0; copyCounter < 4; copyCounter++) {
        *(short*)((char*)spellDataBuffer + 0x5a + copyCounter * 2) = spellPtr->ReagentId[copyCounter];
        *(short*)((char*)spellDataBuffer + 0x62 + copyCounter * 2) = spellPtr->ReagentCount[copyCounter];
    }

    for (index = 0; index < 4; index++) {
        *(short*)((char*)spellDataBuffer + 0x6a + index * 2) = spellPtr->NoExpendReagent[index];
    }

    *((char*)spellDataBuffer + 0x8a) = (char)spellPtr->TargetType;
    *((char*)spellDataBuffer + 0x8b) = (char)spellPtr->FizzleAdj;
    *((char*)spellDataBuffer + 0x8c) = (char)spellPtr->Skill;

    index = 0;
    do {
        *((char*)spellDataBuffer + index + 0x8d) = (char)spellPtr->ClassLevel[index];
        index++;
    } while (index < 0x20);

    return 1;
}
