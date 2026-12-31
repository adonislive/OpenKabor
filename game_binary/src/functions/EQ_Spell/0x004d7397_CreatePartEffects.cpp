#include "CDisplay.h"
extern int g_0x00608ce0[]; // DAT_00608ce0
// 0x004d7397 CreatePartEffects  __cdecl, snowflake particle cloud init
// Modeled on twin 0x004b166d CDisplay_SpurtBloodOnDag (same callees, same idiom)

extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

#include "EQGfx_Dx8.h"   // t3dGetPointerFromDictionary, t3dDefineParticleCloud
extern char strings_UnknownSpell[];   // 0x00608d8c (the block; uses below at offsets into it)
extern "C" int g_0x005e85a4;   // float 0.05
// g_0x005e5368: read as 0.2f (data placement: the literal sits at 0x005e5368)
extern "C" int g_0x00795300[0x40]; // cloud handle array

#pragma optimize("aw", on)
int __cdecl CreatePartEffects()   // 0x004d7397
{
    float vec[3];

    vec[0] = 0.0f;
    memset(g_0x00795300, 0, 0x100);
    vec[1] = 0.0f;
    vec[2] = -1.0f;

    int p = t3dGetPointerFromDictionary(g_pDisplay->World, strings_UnknownSpell + 80);   // 0x007f9a24; 0x00608ddc
    if (p == 0) return 0;
    g_0x00795300[0] = t3dDefineParticleCloud(   // 0x007f97e0
        g_pDisplay->World, strings_UnknownSpell + 72, 3, 0x701, 500,   // 0x00608dd4
        0.0f, (float*)g_0x00608ce0, 0, 0, 3, 0x640, 0, 0, vec, 0.0f, 20.0f, 1000, 3.0f, 0x14, *(float*)&g_0x005e85a4,   // 0x005e3840, 0x005e8594
        (unsigned char*)0, p);

    p = t3dGetPointerFromDictionary(g_pDisplay->World, strings_UnknownSpell + 80);   // 0x007f9a24; 0x00608ddc
    if (p == 0) return 0;
    g_0x00795300[1] = t3dDefineParticleCloud(   // 0x007f97e0
        g_pDisplay->World, strings_UnknownSpell + 64, 3, 0x701, 1000,   // 0x00608dcc
        0.0f, (float*)g_0x00608ce0, 0, 0, 1, 0x640, 0, 0, (float*)0, 5.0f, 0.0f, 1000, 3.0f, 2, *(float*)&g_0x005e85a4,   // 0x005e84d8, 0x005e8594
        (unsigned char*)0, p);

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 1.0f;

    p = t3dGetPointerFromDictionary(g_pDisplay->World, strings_UnknownSpell + 80);   // 0x007f9a24; 0x00608ddc
    if (p == 0) return 0;
    g_0x00795300[2] = t3dDefineParticleCloud(   // 0x007f97e0
        g_pDisplay->World, strings_UnknownSpell + 56, 3, 0x701, 500,   // 0x00608dc4
        5.0f, (float*)g_0x00608ce0, 0, 0, 3, 0x640, 0, 0, vec, 0.0f, 20.0f, 1000, 7.0f, 0x14, *(float*)&g_0x005e85a4,   // 0x005e3840, 0x005e44bc, 0x005e84d8
        (unsigned char*)0, p);

    vec[0] = 0.0f;
    vec[2] = -1.0f;
    vec[1] = 0.0f;

    p = t3dGetPointerFromDictionary(g_pDisplay->World, strings_UnknownSpell + 80);   // 0x007f9a24; 0x00608ddc
    if (p == 0) return 0;
    g_0x00795300[3] = t3dDefineParticleCloud(   // 0x007f97e0
        g_pDisplay->World, strings_UnknownSpell + 48, 3, 0x701, 1000,   // 0x00608dbc
        0.0f, (float*)g_0x00608ce0, 0, 0, 4, 5000, 0, 0, vec, 20.0f, 0.0f, 1000, 7.0f, 2, (0.2f),   // 0x005e3840, 0x005e44bc
        (unsigned char*)0, p);

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 1.0f;

    p = t3dGetPointerFromDictionary(g_pDisplay->World, strings_UnknownSpell + 80);   // 0x007f9a24; 0x00608ddc
    if (p == 0) return 0;
    g_0x00795300[4] = t3dDefineParticleCloud(   // 0x007f97e0
        g_pDisplay->World, strings_UnknownSpell + 40, 3, 0x701, 1000,   // 0x00608db4
        5.0f, (float*)g_0x00608ce0, 0, 0, 4, 5000, 0, 0, vec, 4.0f, 0.0f, 1000, 7.0f, 2, (0.2f),   // 0x005e44bc, 0x005e44d8, 0x005e84d8
        (unsigned char*)0, p);

    vec[1] = 0.0f;
    vec[0] = -1.0f;
    vec[2] = 0.0f;

    p = t3dGetPointerFromDictionary(g_pDisplay->World, strings_UnknownSpell + 80);   // 0x007f9a24; 0x00608ddc
    if (p == 0) return 0;
    g_0x00795300[5] = t3dDefineParticleCloud(   // 0x007f97e0
        g_pDisplay->World, strings_UnknownSpell + 32, 3, 0x701, 2000,   // 0x00608dac
        0.0f, (float*)g_0x00608ce0, 0, 0, 3, 5000, 0, 0, vec, 0.0f, 20.0f, 2000, 20.0f, 1, (0.2f),   // 0x005e3840
        (unsigned char*)0, p);

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 1.0f;

    p = t3dGetPointerFromDictionary(g_pDisplay->World, strings_UnknownSpell + 80);   // 0x007f9a24; 0x00608ddc
    if (p == 0) return 0;
    g_0x00795300[6] = t3dDefineParticleCloud(   // 0x007f97e0
        g_pDisplay->World, strings_UnknownSpell + 24, 3, 0x701, 1000,   // 0x00608da4
        5.0f, (float*)g_0x00608ce0, 0, 0, 2, 5000, 0, 0, vec, 5.0f, 0.0f, 1000, 7.0f, 2, (0.2f),   // 0x005e44bc, 0x005e84d8
        (unsigned char*)0, p);
    return 1;
}
