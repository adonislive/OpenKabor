/* 0x100270f0 t3dGetWorldVisibleRegionList: the regions that can be seen from a location with a view of that angle (512 to the circle,
   from 256 on all around) and width / height (ratio), the region of the location first. Returns how many; *regionList: the list, in new
   memory, or 0 for none. The DLL's own mistake: it unpacks only the lists of runs in 2 bytes (RegionRenderInfo's listFormat 1). One of
   runs in 1 or 3 bytes (listFormat 2) it takes for region numbers and reads past its end. Neither the DLL nor eqgame calls it. */
#include "Mfloat.h"
#include "Zoneapi.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                           /* 0x100813a0 */
float __cdecl t3dAngleArcTangentFloat(float y, float x, int* exact);                /* 0x1007be70 */
float __cdecl t3dFloatSine(float angle);                                            /* 0x1007c0a0 */
float __cdecl t3dFloatCosine(float angle);                                          /* 0x1007c130 */
float __cdecl t3dFloatSqrt(float x);                                                /* 0x1007c220 */
void* __cdecl t3dReallocateMemory(void* old, unsigned int size);                    /* 0x10081280 */

unsigned int __cdecl t3dGetWorldVisibleRegionList(T3D_WORLD* world, T3D_LOCATION* location, float angle, float ratio,
    T3D_REGION*** regionList)   /* 0x100270f0 */
{
    T3D_REGION** list = 0;
    unsigned int found = 0;
    unsigned int room = 0;
    T3D_REGION** regions = (T3D_REGION**)world->regionList;
    unsigned short* memory = 0;
    T3D_REGION *region, *own;
    T3D_REGION** larger;
    RegionRenderInfo* renderInfo;
    WorldNode* node;
    VisibleList* visible;
    unsigned short* words;
    unsigned short* out;
    float *cosines, *sines;
    float cosHeading, cosRoll, cosPitch, sinHeading, sinRoll, sinPitch;
    float s, c;
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
    float px, py, pz, x, y, z, a, b, depth, cosine, sine, tangent;
    int count, i, view, half, exact, seen;

    px = -location->position.x;
    py = -location->position.y;
    pz = -location->position.z;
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
        if (found >= room) {
            if (!list) {
                list = (T3D_REGION**)t3dAllocateMemory(256 * sizeof(T3D_REGION*));
                if (!list)
                    goto done;
                room = 256;
            } else {
                room *= 2;
                larger = (T3D_REGION**)t3dReallocateMemory(list, room * sizeof(T3D_REGION*));
                if (!larger) {
                    t3dFreeMemory(list);
                    list = 0;
                    found = 0;
                    goto done;
                }
                list = larger;
            }
        }
        list[found++] = region;
    }
done:
    if (renderInfo && renderInfo->listFormat == 1 && memory)
        t3dFreeMemory(memory);
end:
    *regionList = list;
    return found;
}
