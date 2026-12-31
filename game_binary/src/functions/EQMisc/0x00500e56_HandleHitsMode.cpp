// 0x00500e56 HandleHitsMode
// Mac and PPC _HandleHitsMode(_ahit*, int*, int, char*, char*, char*, char*, int), spelled without their _. __cdecl, 8 stack params:
// stores one hit in a ring of maxHitEntries; damage -43 (rate-limited) is dropped within 12 seconds of a real hit, and within 2
// seconds of another low value
#include <string.h>  // strncpy (the real C runtime header)
#include "EQMisc.h"   // EqGetTime 0x004f35e0, ahit

void __cdecl HandleHitsMode(ahit* hits, int* currentHitIndex, int maxHitEntries,   // 0x00500e56
                            char* message, char* attackType, char* target,
                            char* source, int damage)
{
    int prevDamage;
    unsigned int currentTime;
    int previousIndex;
    int timeSinceLastHit;
    unsigned int previousHitTime;

    currentTime = ((unsigned int)EqGetTime());
    if (damage == -0x2b) {
        previousIndex = *currentHitIndex + -1;
        if (previousIndex < 0) {
            previousIndex = previousIndex + maxHitEntries;
        }
        previousHitTime = hits[previousIndex].Time;
        if (currentTime < previousHitTime) {
            timeSinceLastHit = (currentTime - previousHitTime) + -1;
        }
        else {
            timeSinceLastHit = currentTime - previousHitTime;
        }
        prevDamage = hits[previousIndex].Damage;
        if (-0x29 < prevDamage) {
            if (timeSinceLastHit < 12000) {
                return;
            }
            if (prevDamage > -0x29) goto LAB_00500eb3;
        }
        if (timeSinceLastHit < 2000) {
            return;
        }
    }
LAB_00500eb3:
    hits[*currentHitIndex].Damage = damage;
    hits[*currentHitIndex].Time = currentTime;
    strncpy(hits[*currentHitIndex].Message, message, 0xfe);  // 0x005c6f90
    hits[*currentHitIndex].Message[0xff] = 0;
    strncpy(hits[*currentHitIndex].AttackType, attackType, 0x7e);  // 0x005c6f90
    hits[*currentHitIndex].AttackType[0x7f] = 0;
    strncpy(hits[*currentHitIndex].Target, target, 0x7e);  // 0x005c6f90
    hits[*currentHitIndex].Target[0x7f] = 0;
    strncpy(hits[*currentHitIndex].Source, source, 0x7e);  // 0x005c6f90
    hits[*currentHitIndex].Target[0x7f] = 0;   // Target's last byte again: the binary never clears Source's
    *currentHitIndex = *currentHitIndex + 1;
    if (*currentHitIndex >= maxHitEntries) {
        *currentHitIndex = 0;
    }
    return;
}
