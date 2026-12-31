#include "EQMissile.h"
#include "EQPMInfo.h"

// 0x00503039 EQMissile::is_missile_actor

// The missile whose actor instance this is, or 0 (our code once had it as a __stdcall C function named by its address; its one caller loads the list
// head into ECX, as a member call on it does).
// Left on purpose (measured): it returns EQMissile* though MMOBUGS gives bool (Mac's and PPC's symbols don't spell
// a return type); returning bool makes this function 11 bytes longer (the link was 0 of 4).
EQMissile* EQMissile::is_missile_actor(T3D_tagACTORINSTANCE* actorInstance)
{
    EQMissile* missile = g_pMissileList;
    while (missile != 0) {
        if (missile->ActorInfo->ActorInstance == actorInstance)
            return missile;
        missile = missile->Next;
    }
    return 0;
}
