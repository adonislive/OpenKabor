
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
#include "EQMisc.h"   // EqGetTime 0x004f35e0

#include "CDisplay.h"

#include "StringTable.h"

#include "CEverQuest.h"

#include "EQ_Character.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
extern "C" char strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND[];   // 0x0060679c

void EQ_Character::StunMe(unsigned int stunDurationMs)
{
    if (SpawnInfo != 0 &&
        (int)SpawnInfo->ActorInfo != 0 &&
        this->TotalSpellAffects(0x28, 1, 0) <= 0)
    {
        if (stunDurationMs < 0x3e8) {
            EQTRACE((int)strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND);   // 0x00402314; 0x0060679c
            if (SpawnInfo == 0)
                return;
            if ((char)SpawnInfo->Type != 0)
                return;
            stunDurationMs = 0x3e8;
        }
        if ((int)SpawnInfo->ActorInfo->StunEndTime == 0) {
            unsigned int newEnd = EqGetTime() + stunDurationMs;
            unsigned int* p = &SpawnInfo->ActorInfo->StunEndTime;
            if (*p < newEnd)
                *p = newEnd;
            StunnedState = 1;
            g_pDisplay->SetSpecialEnvironment(0x17); // 0x004aa8cd
            SpawnInfo->MovementSpeed = 0.0f;
            EQPlayer* sub = SpawnInfo->ActorInfo->Mount;
            if (sub != 0)
                sub->MovementSpeed = 0.0f;
            g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
                (int)g_pStringTable->getString((unsigned long)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(STR_YOU_ARE_STUNNED)))))))))))), 0)), 0x111, 1); // 0x007f9490; 0x00550efe
        }
    }
}
