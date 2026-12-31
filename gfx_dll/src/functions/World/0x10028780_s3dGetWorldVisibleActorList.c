/* 0x10028780 s3dGetWorldVisibleActorList: puts the actors that a camera sees, or (without a camera) that are within a distance of a
   location, into list: only those whose userData is above "above", each once (lastRenderNumber). Gives how many are in the list: 0 when
   the world's list of visible regions can't grow because memory is short, and those it has so far when it is list
   that can't. Without camera and location, or when t3dComputeCameraWorldToEyeCoefficients 0x10041aa0 fails (a picture without a size, or
   a halfViewAngle below 1 or from 128 on), list stays as it was and its old count comes back. */
#include "Zoneapi.h"
#include "Geom.h"
#include "T3dglob.h"
#include "Camera.h"

int __cdecl s3dDecodePVSForRegion(T3D_WORLD* world, unsigned int number);      /* 0x100283b0 */
int __cdecl t3dComputeCameraWorldToEyeCoefficients(T3D_CAMERA* camera);                         /* 0x10041aa0 */
void __cdecl t3dSetCameraFrustum(T3D_CAMERA* camera, Frustum* frustum);                      /* 0x10041df0 */
int __cdecl _t3dClipWorldSpaceSpherical(Frustum* frustum, T3D_XYZ* center, float radius);  /* 0x10043480 */

int __cdecl s3dGetWorldVisibleActorList(T3D_WORLD* world, T3D_CAMERA* camera, T3D_LOCATION* location, float distance,
    unsigned int above, ReferenceList* list)   /* 0x10028780 */
{
    Frustum frustum;
    T3D_REGION** regions;
    T3D_REGION* region;
    T3D_REGIONDYNAMICINFO* contents;
    T3D_ACTORINSTANCE** actors;
    T3D_ACTORINSTANCE* actor;
    unsigned int* numbers;
    unsigned int* end;
    unsigned int* actorNumbers;
    unsigned int* actorEnd;
    unsigned int number;
    float radius, x, y, z;
    int search;

    if (!camera && !location)
        goto done;
    if (camera) {
        if (t3dComputeCameraWorldToEyeCoefficients(camera) < 0)
            goto done;
        t3dSetCameraFrustum(camera, &frustum);
        number = camera->regionNumber;
    } else
        number = location->regionNumber;
    search = ++_t3dgGlobals.device.renderNumber;
    t3dClearReferenceList(list);
    if (s3dDecodePVSForRegion(world, number))
        return 0;
    numbers = world->visibleRegionNumbers;
    end = numbers + world->numVisibleRegions;
    regions = (T3D_REGION**)world->regionList;
    actors = (T3D_ACTORINSTANCE**)world->actorInstanceList;
    if (camera) {
        for (; numbers < end; numbers++) {
            region = regions[*numbers];
            if (_t3dClipWorldSpaceSpherical(&frustum, &region->boundingSphere.center, region->boundingSphere.radius) != -1) {
                contents = region->dynamicInfo;
                for (actorNumbers = contents->actorNumbers, actorEnd = actorNumbers + contents->numActors; actorNumbers < actorEnd; actorNumbers++) {
                    actor = actors[*actorNumbers];
                    if (actor->lastRenderNumber != search) {
                        actor->lastRenderNumber = search;
                        if (actor->userData > above) {
                            radius = actor->boundingRadius * actor->scaleFactor;
                            if (_t3dClipWorldSpaceSpherical(&frustum, &actor->location.position, radius) != -1) {
                                if (t3dAddReferenceToList(actor, list) < 0)
                                    goto done;
                            }
                        }
                    }
                }
            }
        }
    } else {
        for (; numbers < end; numbers++) {
            region = regions[*numbers];
            x = region->boundingSphere.center.x - location->position.x;
            y = region->boundingSphere.center.y - location->position.y;
            z = region->boundingSphere.center.z - location->position.z;
            radius = distance + region->boundingSphere.radius;
            if (z * z + (x * x + y * y) < radius * radius) {
                contents = region->dynamicInfo;
                for (actorNumbers = contents->actorNumbers, actorEnd = actorNumbers + contents->numActors; actorNumbers < actorEnd; actorNumbers++) {
                    actor = actors[*actorNumbers];
                    if (actor->lastRenderNumber != search) {
                        actor->lastRenderNumber = search;
                        if (actor->userData > above) {
                            x = actor->location.position.x - location->position.x;
                            y = actor->location.position.y - location->position.y;
                            z = actor->location.position.z - location->position.z;
                            radius = actor->boundingRadius * actor->scaleFactor + distance;
                            if (z * z + (x * x + y * y) < radius * radius) {
                                if (t3dAddReferenceToList(actor, list) < 0)
                                    goto done;
                            }
                        }
                    }
                }
            }
        }
    }
done:
    return list->numReferences;
}
