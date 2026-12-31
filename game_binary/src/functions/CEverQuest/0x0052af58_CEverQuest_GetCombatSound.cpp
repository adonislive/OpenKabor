
// 0x0052af58 CEverQuest::GetCombatSound
// PPC GetCombatSound__10CEverQuestFP8EQPlayerP8EQPlayer (in this function's slot); Mac has no such name. Ours was
// GetSoundEffectForRiposte, which misled: ReportSuccessfulHit 0x005297d2 plays it for a block, a parry and a riposte alike.
#include "EQMisc.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "CEverQuest.h"


int CEverQuest::GetCombatSound(EQPlayer* attacker, EQPlayer* defender) {   // 0x0052af58
    int sound = 0x84;
    EQPMInfo* attackerActor = attacker->ActorInfo;
    if (attackerActor->PrimaryItemType == 2) {
        EQPMInfo* defenderActor = defender->ActorInfo;
        if (defenderActor->PrimaryItemType == 2)
            sound = 0x78;
    }
    EQPMInfo* defActor2 = defender->ActorInfo;
    if (defActor2->SecondaryItemType == 3) {
        if (RandNbr() % 2 + 1 == 1)
            sound = 0x7d;
    }
    return sound;
}
