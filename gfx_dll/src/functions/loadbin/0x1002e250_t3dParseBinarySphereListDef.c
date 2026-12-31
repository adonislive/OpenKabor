/* 0x1002e250 _t3dParseBinarySphereListDef: fragment type 0x19, a sphere list's definition. Gives the definition from t3dDefineSphereList 0x100217b0,
   0 when that gives none. */
#include "WorldFile.h"
#include "Sphrlist.h"

typedef struct BinarySphereListDef {
    int tag;
    unsigned int flags;                 /* 0x04: 1: the scale comes first */
    unsigned int numSpheres;            /* 0x08 */
    float boundingRadius;               /* 0x0C */
    float data[1];                      /* 0x10: 4 values each: center and radius */
} BinarySphereListDef;

SphereListDefinition* __cdecl t3dDefineSphereList(T3D_WORLD* world, const char* tag, float boundingRadius, unsigned int count,
                                                    T3D_XYZ* centerList, float* radiusList, float scale);   /* 0x100217b0 */

static __inline SphereListDefinition* readSpheres(T3D_BINARYLOADCONTEXT* file, BinarySphereListDef* fragment, float* data, float scale)
{
    T3D_XYZ* centers;
    T3D_XYZ* center;
    T3D_XYZ* end;
    float* radii;
    float* to;
    SphereListDefinition* definition;

    centers = (T3D_XYZ*)t3dAllocateMemory(fragment->numSpheres * sizeof(T3D_XYZ));
    if (!centers)
        return 0;
    radii = (float*)t3dAllocateMemory(fragment->numSpheres * sizeof(float));
    if (!radii) {
        t3dFreeMemory(centers);
        return 0;
    }
    for (center = centers, to = radii, end = centers + fragment->numSpheres; center < end;) {
        *center++ = *(T3D_XYZ*)data;
        data += 3;
        *to++ = *data++;
    }
    definition = t3dDefineSphereList(file->world, getFragmentTag(file, fragment->tag), fragment->boundingRadius, fragment->numSpheres,
                                     centers, radii, scale);
    t3dFreeMemory(radii);
    t3dFreeMemory(centers);
    if (definition && file->loadFlags) {
        definition->flags |= 0x10;
        definition->defaultInstance->flags |= 0x10;
    }
    return definition;
}

SphereListDefinition* __cdecl _t3dParseBinarySphereListDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002e250 */
{
    BinarySphereListDef* fragment = (BinarySphereListDef*)file->fragment;
    float* data = fragment->data;
    float scale;

    if (fragment->flags & 1)
        scale = *data++;
    else
        scale = 1.0f;
    return readSpheres(file, fragment, data, scale);
}
