/* 0x1002fc90 _t3dParseBinaryMaterialDef: fragment type 0x30, a material. Gives the material; one of that name that is there
   already is given back as it is. */
#include "WorldFile.h"
#include "Materapi.h"

typedef struct BinaryMaterialDef {
    int tag;
    unsigned int flags;                 /* 0x04: 1: two-sided, 2: uvShift is there */
    int renderMethod;                   /* 0x08 */
    unsigned int color;                 /* 0x0C: only whether its top byte, the alpha, is 0 is looked at (pen, Materapi.h) */
    float constantIntensity;            /* 0x10 */
    float ambientScalar;                /* 0x14 */
    int simpleSprite;                   /* 0x18 */
    float uvShift[2];                   /* 0x1C: in a millisecond */
} BinaryMaterialDef;

int __cdecl s3dIsMaterialDefinitionValid(MaterialDefinition* material);   /* 0x1001cc60 */
unsigned int __cdecl s3dCalcMaterialDefAllocSize(const char* tag);   /* 0x1001cc80 */
void* __cdecl s3dAllocateMemoryFromPool(T3D_WORLD* world, unsigned int size, int kind);   /* 0x1001fcf0 */
MaterialDefinition* __cdecl s3dDefineMaterial(T3D_WORLD* world, void* memory, const char* tag);   /* 0x1001cca0 */
int __cdecl s3dSetMaterialDefSimpleSprite(T3D_WORLD* world, MaterialDefinition* material, void* sprite);   /* 0x1001ce70 */
int __cdecl s3dSetMaterialDefAmbientScalar(T3D_WORLD* world, MaterialDefinition* material, float scalar);   /* 0x1001ceb0 */
int __cdecl s3dSetMaterialDefConstantIntensity(T3D_WORLD* world, MaterialDefinition* material, float intensity);   /* 0x1001cec0 */
int __cdecl s3dSetMaterialDefTwoSided(T3D_WORLD* world, MaterialDefinition* material, int twoSided);   /* 0x1001ced0 */
int __cdecl s3dSetMaterialDefUVShiftPerMs(T3D_WORLD* world, MaterialDefinition* material, float u, float v);   /* 0x1001cee0 */

MaterialDefinition* __cdecl _t3dParseBinaryMaterialDef(void* context)   /* 0x1002fc90 */
{
    int twoSided = 0;
    T3D_BINARYLOADCONTEXT* file = (T3D_BINARYLOADCONTEXT*)context;
    BinaryMaterialDef* fragment = (BinaryMaterialDef*)file->fragment;
    float* data = fragment->uvShift;
    void* sprite = getReference(file, fragment->simpleSprite);
    float* shift = 0;
    MaterialDefinition* definition;
    void* memory;
    int flag;

    if (fragment->flags & 1)
        twoSided = 1;
    if (fragment->flags & 2)
        shift = data;
    definition = (MaterialDefinition*)t3dGetPointerFromDictionary(file->world, getFragmentTag(file, fragment->tag));
    if (!definition || s3dIsMaterialDefinitionValid(definition)) {
        memory = s3dAllocateMemoryFromPool(file->world, s3dCalcMaterialDefAllocSize(getFragmentTag(file, fragment->tag)),
                                           file->loadFlags);
        if (memory) {
            definition = s3dDefineMaterial(file->world, memory, getFragmentTag(file, fragment->tag));
            if (definition) {
                if (file->loadFlags)
                    definition->flags |= 0x10;
                definition->renderMethod = fragment->renderMethod;
                s3dSetMaterialDefSimpleSprite(file->world, definition, sprite);
                s3dSetMaterialDefAmbientScalar(file->world, definition, fragment->ambientScalar);
                s3dSetMaterialDefConstantIntensity(file->world, definition, fragment->constantIntensity);
                s3dSetMaterialDefTwoSided(file->world, definition, twoSided);
                if (fragment->color & 0xff000000)
                    flag = 1;
                else
                    flag = 0;
                definition->pen = flag;
                if (shift)
                    s3dSetMaterialDefUVShiftPerMs(file->world, definition, shift[0], shift[1]);
            }
        }
    }
    return definition;
}
