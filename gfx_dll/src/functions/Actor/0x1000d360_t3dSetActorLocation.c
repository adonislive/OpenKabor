/* 0x1000d360 t3dSetActorLocation: moves and turns an actor. Another place finds its region again, tells the visibility library, works out again
   which regions it touches and takes its light along; other angles alone only have its matrices made again. The region number in location is
   not used. Gives 0; -49858 when the new place is in no region (the actor stays where it was then) or there was no memory for the lists
   that finding the touched regions needs (t3dUpdateTouchedRegions 0x10001000); or what t3dSetPointLightXYZ gave, when that was not 0.
   The DLL's own mistake: for other angles alone it tells the visibility library too, but before it stores them. t3dDPVSUpdateActor 0x1007fe40
   finds nothing changed then, and the library keeps the old turn until the next call. That matters only for an actor not tested as a ball. */
#include "Actor.h"

int __cdecl t3dSetActorLocation(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, T3D_LOCATION* location)   /* 0x1000d360 */
{
    T3D_LOCATION* here = &actor->location;
    unsigned int region;
    unsigned int number;
    int result = 0;

    if (here->position.x == location->position.x && here->position.y == location->position.y
        && here->position.z == location->position.z) {
        if (location->heading != here->heading || location->pitch != here->pitch || location->roll != here->roll) {
            actor->flags |= 0x20000000;
            t3dDPVSUpdateActor(actor);
        }
        here->heading = location->heading;
        here->pitch = location->pitch;
        here->roll = location->roll;
    } else {
        region = here->regionNumber;
        if (location->heading != here->heading || location->pitch != here->pitch || location->roll != here->roll)
            actor->flags |= 0x20000000;
        actor->flags |= 0x08000000;
        number = t3dGetRegionNumberFromWorldAndXYZ(world, &location->position);
        if (number == (unsigned int)-1) {
            here->regionNumber = region;
            result = -49858;
        } else {
            *here = *location;
            here->regionNumber = number;
            t3dDPVSUpdateActor(actor);
            if (t3dUpdateTouchedRegions(world, actor, region) < 0)
                result = -49858;
            else if (actor->pointLight) {
                int r = t3dSetPointLightXYZ(world, actor->pointLight, &here->position);

                if (r)
                    result = r;
            }
        }
    }
    return result;
}
