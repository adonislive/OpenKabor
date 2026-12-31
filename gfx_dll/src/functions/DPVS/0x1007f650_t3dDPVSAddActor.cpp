// 0x1007f650 t3dDPVSAddActor: gives an actor an entry in the visibility library's list (s_aDPVSObjects), with its object and its place. The
// entry's address goes into the actor's tag. Nothing happens if the list is full or the actor's sprite can have no object. The name is as in
// the Mac symbols.
// The DLL's own mistakes: before t3dDPVSRenderRegions 0x1007eaf0 has run once, s_pCurrCamera is 0, and an actor with more than one level of
// detail crashes here. When all 30000 entries count as used, the given-up ones at the end are counted off first, which goes on in front of
// the list if all were given up; then it looks for one between the others. If the sprite can have no object then, s_iNumDPVSObjects goes
// down by one all the same, and the next actor gets the last entry, though another actor still has it.
#include "T3ddev.h"
#include "DPVS.h"

/* The number of a free entry, or -1. The name is ours. */
static __inline int takeEntry(void)
{
    int i;

    if (s_iNumDPVSObjects >= 30000) {
        while (!s_aDPVSObjects[s_iNumDPVSObjects - 1].object)
            s_iNumDPVSObjects--;
        if (s_iNumDPVSObjects >= 30000) {
            for (i = 0; i < 30000; i++) {
                if (!s_aDPVSObjects[i].object)
                    return i;
            }
            return -1;
        }
    }
    return s_iNumDPVSObjects++;
}

extern "C" void __cdecl t3dDPVSAddActor(T3D_WORLD* world, T3D_ACTORINSTANCE* actor)
{
    int index;
    unsigned int level;
    void* sprite;

    if (!g_bUseUmbra || !actor)
        return;
    index = takeEntry();
    if (index >= 30000 || index == -1)
        return;
    level = _t3dGetSpriteIndexForActor(s_pCurrWorld, actor, &s_pCurrCamera->position.x);
    sprite = actor->sprites[level];
    if (t3dDPVSAddSprite(world, sprite, index, actor->boundingRadius) < 0) {
        s_iNumDPVSObjects--;
        return;
    }
    if (s_aDPVSObjects[index].object) {
        s_aDPVSObjects[index].owner = actor;
        s_aDPVSObjects[index].ownerType = 2;
        s_aDPVSObjects[index].object->setUserPointer(&s_aDPVSObjects[index]);
        s_aDPVSObjects[index].object->autoRelease();
        *(DPVSEntry**)&actor->tag = &s_aDPVSObjects[index];
        t3dDPVSUpdateActor(actor);
    }
}
