/* 0x10008760 _t3dDeleteObjectFromList: takes an actor out of the list of actors that touch a region. Gives 1, also when the actor was not
   in it, or -10048 when the list is empty. world is not used. Named as in the Mac and PPC clients, removeObjectFromRegion here before. */
#include "Sphrupdt.h"

int __cdecl _t3dDeleteObjectFromList(T3D_WORLD* world, T3D_REGION* region, T3D_ACTORINSTANCE* actor)   /* 0x10008760 */
{
    return removeActorFromRegion(region, actor);
}
