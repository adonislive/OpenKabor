/* 0x10050b50 s3dPickDominantLightSources (named as in the PPC client, processPhysicsEffects here before): of the render context's lights that
   shine on what the flags ask for, keeps the strongest, at most max of them, in pvoidDominantLightSources 0x103a3e20, strongest first, with
   their strengths in fDominantLightPowers 0x103cb020; unNumDominantLightSources 0x103cb820 is how many. A point light's strength is its
   radius squared * 0.05 over 1 + the distance squared from the center, a directional light's 100. The DLL's own mistake: a light of another
   type would take the strength of the light before it. flags: 0x10000000 the lights that shine on what moves, 0x20000000 those that shine on what stands
   still (Lightapi.h), 0x30000000 both. max is 3 for the sprite of an actor or of a part, 0x40 for a region's: ObjLights 0x103cb120 has room
   for as many. */
/* The kept count is read into a local before the inner loop (count = unNumDominantLightSources 0x103cb820) and the loop starts from it: c2 then
   starts the loop's offset from the count's register (lea edx, [edi*4 - 4]) as in the DLL. With i = unNumDominantLightSources 0x103cb820 it starts
   from i's (1 byte); a local count kept across the light loop and stepped with count++ is stepped by c2 in a register of
   its own (312 / 300). Also kept: the center copied member by member into a local T3D_XYZ (the DLL copies y and z through
   its frame), and end computed before light (the DLL's mov esi, eax). */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Lightapi.h"
}

extern "C" {
extern unsigned int unNumDominantLightSources;               /* 0x103cb820: how many lights are kept */
extern float fDominantLightPowers[];                    /* 0x103cb020: their strengths */
extern WorldLight* pvoidDominantLightSources[];              /* 0x103a3e20: the lights */
}

extern "C" void s3dPickDominantLightSources(T3D_RENDERCONTEXT* context, T3D_XYZ* center, unsigned int flags, unsigned int max)
{
    WorldLight** light;
    WorldLight** end;
    T3D_POINTLIGHT* point;
    float strength;
    float x, y, z;
    T3D_XYZ c;
    unsigned int i;
    unsigned int count;

    unNumDominantLightSources = 0;   /* 0x103cb820 */
    end = context->lights + context->lightCount;
    for (light = context->lights; light < end; light++) {
        point = (T3D_POINTLIGHT*)*light;
        if (point->type == 0x1e) {
            if (!(flags & point->flags))
                continue;
            c.x = center->x;
            c.y = center->y;
            c.z = center->z;
            x = c.x - point->position.x;
            y = c.y - point->position.y;
            z = c.z - point->position.z;
            strength = point->radiusOfInfluence * point->radiusOfInfluence * 0.05f / (x * x + y * y + z * z + 1.0f);
        } else if (point->type == 0x1f) {
            if (!(flags & point->flags))
                continue;
            strength = 100.0f;
        }
        count = unNumDominantLightSources;   /* 0x103cb820 */
        for (i = count; i > 0; i--) {
            if (strength < fDominantLightPowers[i - 1])   /* 0x103cb020 */
                break;
            if (i != max) {
                fDominantLightPowers[i] = fDominantLightPowers[i - 1];   /* 0x103cb020 */
                pvoidDominantLightSources[i] = pvoidDominantLightSources[i - 1];   /* 0x103a3e20 */
            }
        }
        if (i < max) {
            fDominantLightPowers[i] = strength;   /* 0x103cb020 */
            pvoidDominantLightSources[i] = *light;   /* 0x103a3e20 */
            if (i == count)
                unNumDominantLightSources++;   /* 0x103cb820 */
        }
    }
}
