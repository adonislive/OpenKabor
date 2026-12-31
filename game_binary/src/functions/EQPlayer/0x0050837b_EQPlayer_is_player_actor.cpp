#include "EQPlayer.h"
// 0x0050837b EQPlayer_is_player_actor
// Mac's argument (T3D_tagACTORINSTANCE*) and MMOBUGS's return (EQPlayer*; EQClasses.h:5644 names it IsPlayerActor, the same
// words: ours kept). A member called through g_pEntityList: as MMOBUGS's static the callers drop that ECX load and the build
// read 0 of 4 (EQMissile::HitActor 0x00503057 came out 5 bytes shorter).

#include "EQPMInfo.h"
EQPlayer* EQPlayer::is_player_actor(T3D_tagACTORINSTANCE* actorInstance)   // 0x0050837b
{
    EQPlayer *entity = g_pEntityList;   // the spawn list
    while (entity) {
        if (entity->ActorInfo->ActorInstance == actorInstance)   // the actor's first dword: its instance
            return entity;
        entity = entity->Next;
    }
    return 0;
}
