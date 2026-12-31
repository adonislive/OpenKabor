/* 0x1002f690 _t3dParseBinaryPCloudDef: fragment type 0x34, a particle cloud's definition. Of the reference to its picture, the
   definition of a blit sprite (fragment type 0x26), only the first byte is read, so one above 255 names another object of the file: the
   DLL's own mistake. It doesn't show in the game. In the game's own files 180 of the 642 definitions have such a reference, but 178 of
   them repeat a tag that their file has defined before with one that fits, and then the first definition stays (_t3dDefineParticleCloud
   0x1005a4a0). The other two, FSWORD3_PCD and FSWORD4_PCD in gequip.wld, are named by nothing that would make a cloud of them. Gives the definition
   from _t3dDefineParticleCloud 0x1005a4a0, 0 when that gives none. */
#include "WorldFile.h"
#include "T3drgb.h"

typedef struct BinaryPCloudDef {
    int tag;
    unsigned int flags;                 /* 0x04: what follows */
    int particleType;                   /* 0x08 */
    int spawnType;                      /* 0x0C */
    int cloudFlags;                     /* 0x10 */
    int numParticles;                   /* 0x14 */
    float pullStrength;                 /* 0x18 */
    T3D_XYZ pull;                       /* 0x1C */
    int duration;                       /* 0x28 */
    float spawnRadius;                  /* 0x2C */
    float spawnAngle;                   /* 0x30 */
    int lifespan;                       /* 0x34 */
    float velocityScale;                /* 0x38 */
    T3D_XYZ spawnNormal;                /* 0x3C */
    int spawnRate;                      /* 0x48 */
    float spawnScale;                   /* 0x4C */
    T3D_RGB color;                      /* 0x50 */
    unsigned char data[1];              /* 0x54: 1: spawnMin and spawnMax, 2: min and max, 4: the blit sprite */
} BinaryPCloudDef;

T3D_OBJECT* __cdecl _t3dDefineParticleCloud(T3D_WORLD* world, const char* tag, int particleType, int flags, unsigned int count, float gravityStrength,
    T3D_XYZ* gravity, T3D_XYZ* min, T3D_XYZ* max, int spawnType, int duration, T3D_XYZ* spawnMin, T3D_XYZ* spawnMax, T3D_XYZ* spawnNormal,
    float spawnRadius, float spawnAngle, int lifespan, float velocityScale, unsigned int spawnRate, float spawnScale, T3D_RGB* color,
    void* blit);   /* 0x1005a4a0 */

T3D_OBJECT* __cdecl _t3dParseBinaryPCloudDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002f690 */
{
    BinaryPCloudDef* fragment = (BinaryPCloudDef*)file->fragment;
    unsigned char* data = fragment->data;
    T3D_XYZ* spawnMin = 0;
    T3D_XYZ* spawnMax = 0;
    T3D_XYZ* min = 0;
    T3D_XYZ* max = 0;
    void* sprite = 0;
    T3D_OBJECT* cloud;

    if (fragment->flags & 1) {
        spawnMin = (T3D_XYZ*)data;
        spawnMax = (T3D_XYZ*)(data + 12);
        data += 24;
    }
    if (fragment->flags & 2) {
        min = (T3D_XYZ*)data;
        max = (T3D_XYZ*)(data + 12);
        data += 24;
    }
    if (fragment->flags & 4)
        sprite = getReference(file, *data);
    cloud = _t3dDefineParticleCloud(file->world, getFragmentTag(file, fragment->tag), fragment->particleType, fragment->cloudFlags,
        fragment->numParticles, fragment->pullStrength, &fragment->pull, min, max, fragment->spawnType, fragment->duration, spawnMin, spawnMax,
        &fragment->spawnNormal, fragment->spawnRadius, fragment->spawnAngle, fragment->lifespan, fragment->velocityScale, fragment->spawnRate,
        fragment->spawnScale, &fragment->color, sprite);
    if (cloud && file->loadFlags)
        cloud->flags |= 0x10;
    return cloud;
}
