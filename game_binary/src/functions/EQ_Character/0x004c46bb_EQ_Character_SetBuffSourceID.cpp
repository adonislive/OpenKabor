// 0x004c46bb EQ_Character_SetBuffSourceID
// Our code's name: the setter of GetBuffSourceID 0x004c469e. It sets BuffCasterId[slot], the id of whoever cast the buff in
// that slot. MMOBUGS's list has SetEffectId(unsigned char, unsigned int) here (EQClasses.cpp:4219), kept as a note: it reads
// as setting the effect's id, which it doesn't. Ours was UpdateBuffSlotIndicator.
#include "EQ_Character.h"
void EQ_Character::SetBuffSourceID(unsigned char buffSlot, unsigned short sourceId)
{
    if (buffSlot < 30) {
        BuffCasterId[buffSlot] = sourceId;
    }
}
