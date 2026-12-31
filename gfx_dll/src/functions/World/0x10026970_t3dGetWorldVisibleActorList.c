/* 0x10026970 t3dGetWorldVisibleActorList: the actors that can be seen from a location with a view of that angle (512 to the circle,
   from 256 on all around) and width / height (ratio), in the regions whose centers are not farther away than distance; each actor once.
   definition: only actors of it, 0: all. least: only actors whose userData is not below it. Returns how many; *actorList: the list, in new
   memory. For a region number that the world doesn't have it only makes the text of an error, which goes nowhere, and gives 0.
   The DLL's own mistakes: like t3dGetWorldVisibleRegionList 0x100270f0 it takes a list of runs in 1 or 3 bytes (listFormat 2) for region
   numbers. And it takes an actor's radius without his scale, which s3dGetWorldVisibleActorList 0x10028780 counts, so an enlarged one at the
   edge of the view can be missing. Neither the DLL nor eqgame calls it. */
#include <stdio.h>
#include "Mfloat.h"
#include "Zoneapi.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                           /* 0x100813a0 */
float __cdecl t3dAngleArcTangentFloat(float y, float x, int* exact);                /* 0x1007be70 */
float __cdecl t3dFloatSine(float angle);                                            /* 0x1007c0a0 */
float __cdecl t3dFloatCosine(float angle);                                          /* 0x1007c130 */
float __cdecl t3dFloatSqrt(float x);                                                /* 0x1007c220 */
void* __cdecl t3dReallocateMemory(void* old, unsigned int size);                    /* 0x10081280 */

/* Not in the DLL, and left out of the link: something came before the function in its file. The two notFirst lines of other files do the
   same for this function, but with them here the link makes .text 0x10 bytes shorter than the DLL's. */
__inline void function_before(void) { }
__declspec(selectany) void (*keep_function_before)(void) = function_before;

unsigned int __cdecl t3dGetWorldVisibleActorList(T3D_WORLD* world, T3D_LOCATION* location, float angle, float ratio, float distance,
    T3D_ACTORDEFINITION* definition, T3D_ACTORINSTANCE*** actorList, unsigned int least)   /* 0x10026970 */
{
    T3D_ACTORINSTANCE** list = 0;
    unsigned int found = 0;
    unsigned int room = 0;
    T3D_REGION** regions = (T3D_REGION**)world->regionList;
    T3D_ACTORINSTANCE** actors = (T3D_ACTORINSTANCE**)world->actorInstanceList;
    unsigned short* memory = 0;
    T3D_REGION *region, *own;
    T3D_ACTORINSTANCE** larger;
    T3D_ACTORINSTANCE* actor;
    T3D_ACTORINSTANCE **other, **last;
    T3D_REGIONDYNAMICINFO* contents;
    RegionRenderInfo* renderInfo;
    WorldNode* node;
    VisibleList* visible;
    unsigned short* words;
    unsigned short* out;
    unsigned int *number, *end;
    unsigned int before;
    float *cosines, *sines;
    float cosHeading, cosRoll, cosPitch, sinHeading, sinRoll, sinPitch;
    float s, c;
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
    float px, py, pz, x, y, z, a, b, depth, cosine, sine, tangent, limit;
    int count, i, view, half, exact, seen;
    char text[256];

    limit = distance * distance;
    px = -location->position.x;
    py = -location->position.y;
    pz = -location->position.z;
    if (location->regionNumber >= world->numRegions) {
        sprintf(text, "Bad unRegion number in pLocation! unRegion = %d, but unNumRegions = %d (t3dGetWorldVisibleActorList())\n",
            location->regionNumber, world->numRegions);
        goto end;
    }
    own = regions[location->regionNumber];
    renderInfo = own->renderInfo;
    if (renderInfo->type != 0x25)
        goto end;
    node = renderInfo->nodes;
    while (!node->regionNumber) {
        if (px * node->normal[0] + py * node->normal[1] + pz * node->normal[2] < node->distance)
            node = node->front;
        else
            node = node->back;
    }
    visible = (VisibleList*)node->regionNumber;
    count = visible->length;
    words = (unsigned short*)visible->regions;
    if (renderInfo->listFormat == 1) {
        memory = (unsigned short*)t3dAllocateMemory(world->numRegions * sizeof(unsigned short));
        if (!memory)
            goto done;
        out = unpackVisibleRegions(words, words + count, location, memory);
        words = memory;
        count = out - memory;
    }
    if (angle < 256.0f) {
        if (angle <= 0.0f)
            goto done;
        view = 1;
        cosines = t3dg_pMathVars->cosine;
        sines = t3dg_pMathVars->sine;
        cosHeading = t3dFloatCosine(location->heading);
        cosRoll = t3dFloatCosine(location->roll);
        cosPitch = t3dFloatCosine(location->pitch);
        sinHeading = t3dFloatSine(location->heading);
        sinRoll = t3dFloatSine(location->roll);
        sinPitch = t3dFloatSine(location->pitch);
        /* the view's directions in the world, as the columns of Camera.h's worldToEye: m0. the way it looks, m1. to the right, m2. up */
        s = sinPitch * sinRoll;
        c = sinPitch * cosRoll;
        m10 = s * cosHeading + sinHeading * cosRoll;
        m20 = sinRoll * sinHeading - c * cosHeading;
        m00 = cosPitch * cosHeading;
        m11 = s * sinHeading - cosRoll * cosHeading;
        m21 = -sinRoll * cosHeading - c * sinHeading;
        m01 = cosPitch * sinHeading;
        m12 = -sinRoll * cosPitch;
        m22 = cosPitch * cosRoll;
        m02 = sinPitch;
        /* a cone that holds the whole view, up to its corners */
        tangent = t3dFloatSqrt(1.0f / (ratio * ratio) + 1.0f) * t3dg_pMathVars->arcTanTree[-(int)(angle * -0.5f)].tangent;
        half = (int)t3dAngleArcTangentFloat(tangent, 1.0f, &exact);
        if (!exact)
            half++;
        cosine = cosines[half];
        sine = sines[half];
    } else {
        view = 0;
    }
    for (i = count; i >= 0; i--) {
        if (i != count) {
            seen = words[i];
            if (seen < 0) {                                 /* never: the words have no sign */
                i--;
                seen = words[i];
            }
            region = regions[seen];
        } else {
            region = own;
        }
        x = location->position.x - region->boundingSphere.center.x;
        y = location->position.y - region->boundingSphere.center.y;
        z = location->position.z - region->boundingSphere.center.z;
        if (z * z + (x * x + y * y) > limit)
            continue;
        contents = region->dynamicInfo;
        if (contents->type != 0x27 && contents->type != 0x29)
            continue;
        if (view) {
            x = px + region->boundingSphere.center.x;
            y = py + region->boundingSphere.center.y;
            z = pz + region->boundingSphere.center.z;
            depth = x * m00 + y * m01 + z * m02;
            if (depth < -region->boundingSphere.radius)
                continue;
            a = x * m10 + y * m11 + z * m12;
            b = x * m20 + y * m21 + z * m22;
            if (t3dFloatSqrt(a * a + b * b) * cosine - depth * sine > region->boundingSphere.radius)
                continue;
        }
        before = found;
        end = contents->actorNumbers + contents->numActors;
        for (number = contents->actorNumbers; number < end; number++) {
            actor = actors[*number];
            if (actor->userData < least)
                continue;
            if (definition && actor->definition != definition)
                continue;
            if (view) {
                x = px + actor->location.position.x;
                y = py + actor->location.position.y;
                z = pz + actor->location.position.z;
                depth = x * m00 + y * m01 + z * m02;
                if (depth < -actor->boundingRadius)
                    continue;
                a = x * m10 + y * m11 + z * m12;
                b = x * m20 + y * m21 + z * m22;
                if (t3dFloatSqrt(a * a + b * b) * cosine - depth * sine > actor->boundingRadius)
                    continue;
            }
            last = list + before;
            other = list;
            while (other < last) {
                if (*other++ == actor)
                    goto next;
            }
            if (found >= room) {
                if (!list) {
                    list = (T3D_ACTORINSTANCE**)t3dAllocateMemory(256 * sizeof(T3D_ACTORINSTANCE*));
                    if (!list)
                        goto done;
                    room = 256;
                } else {
                    room *= 2;
                    larger = (T3D_ACTORINSTANCE**)t3dReallocateMemory(list, room * sizeof(T3D_ACTORINSTANCE*));
                    if (!larger) {
                        t3dFreeMemory(list);
                        list = 0;
                        found = 0;
                        goto done;
                    }
                    list = larger;
                }
            }
            list[found++] = actor;
next:
            ;
        }
    }
done:
    if (renderInfo && renderInfo->listFormat == 1 && memory)
        t3dFreeMemory(memory);
end:
    *actorList = list;
    return found;
}
