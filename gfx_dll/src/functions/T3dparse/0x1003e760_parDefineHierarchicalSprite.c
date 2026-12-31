/* 0x1003e760 parDefineHierarchicalSprite: hands what the parser has read to _t3dDefineHierarchicalSprite. It always returns 0, so
   the parser sees no error of it: the DLL's own mistake. Named as in the PPC client, createHierarchicalSprite here before. */
#include "T3dparse.h"
#include "Hsprite.h"

HierarchicalSpriteDefinition* __cdecl _t3dDefineHierarchicalSprite(T3D_WORLD* world, const char* tag, unsigned int dagCount,
    T3D_DAG* dags, const T3D_XYZ* center, Volume* volume, float radius, unsigned int skinCount, T3D_OBJECT** skins,
    int* links);   /* 0x10017440 */

int __cdecl parDefineHierarchicalSprite(T3D_PARSECONTEXT* parser, const char* tag, unsigned int dagCount, T3D_DAG* dags,
    const T3D_XYZ* center, Volume* volume, float radius, unsigned int skinCount, T3D_OBJECT** skins, int* links)   /* 0x1003e760 */
{
    _t3dDefineHierarchicalSprite(parser->world, tag, dagCount, dags, center, volume, radius, skinCount, skins, links);
    return 0;
}
