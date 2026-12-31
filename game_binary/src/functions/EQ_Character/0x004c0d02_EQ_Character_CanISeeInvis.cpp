#include "EQPlayer.h"
// 0x004c0d02 EQ_Character_CanISeeInvis - real C++


#include "EQ_Character.h"
// 0x004c0d02

// It returns unsigned char, as MMOBUGS declares it (ours returned char).
unsigned char EQ_Character::CanISeeInvis() {
    int zero = 0;
    char canSeeInvis = TotalSpellAffects(0xd, 1, (short*)(zero)) > 0;
    if (TotalSpellAffects(0x42, 1, (short*)(zero)) > 0) {
        Innates[13] = (short)zero;
    } else {
        EQPlayer* spawn = SpawnInfo;
        if ((char*)spawn != (char *)zero) {
            short race = (short)spawn->Race;
            if (race != RACE_DARK_ELF && race != RACE_VAH_SHIR)
                Innates[13] = 0xff;
        }
    }
    if (TotalSpellAffects(0x41, 1, (short*)(zero)) > 0) {
        Innates[6] = (short)zero;
    } else {
        EQPlayer* spawn = SpawnInfo;
        if ((char*)spawn != (char *)zero) {
            short race = (short)spawn->Race;
            if (race == RACE_DARK_ELF || race == RACE_HUMAN || race == RACE_ERUDITE || race == RACE_BARBARIAN)
                Innates[6] = 0xff;
        }
    }
    return canSeeInvis;
}
