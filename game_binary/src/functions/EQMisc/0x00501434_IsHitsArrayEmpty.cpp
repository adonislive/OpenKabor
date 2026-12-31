
// 0x00501434 IsHitsArrayEmpty
// PPC IsHitsArrayEmpty__FP5_ahitiii (in this function's slot, between HandleOtherMissesOtherMode 0x00501395 and DrawHits
// 0x00501483; PPC's DrawHits calls it); Mac has no such name. Ours was HitsAreEmpty, and the file label DrawHits2.
// Ring scan: whether the entryCount entries before currentIndex are all empty (Damage -42 or -43)
#include "EQMisc.h"   // ahit

char __cdecl IsHitsArrayEmpty(ahit* hits, int currentIndex, int entryCount, int maxEntries)   // 0x00501434
{
    int index = currentIndex - 1;
    if (index < 0)
        index += maxEntries;

    for (int i = 0; i < entryCount; i++) {
        if (hits[index].Damage > -0x29)
            return 0;
        index--;
        if (index < 0) {
            index += maxEntries;
        }
    }
    return 1;
}
