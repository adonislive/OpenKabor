/* 0x1001f210 _t3dDestroyRegion: gives up what a region holds, when the world's regions are flushed (_t3dDestroyList 0x1001c220
   and _t3dFlushList 0x10022da0 call it): takes it from the active AIs and its tag from the dictionary, counts one user less for
   its ambient light and frees its lists of actors, lights and zones. renderInfo is freed only without flag 0x20: with it, as in a region
   from a binary world file, renderInfo lies in the same memory as the region's other parts. For a region from a text world file the rest
   of what the parser allocated (tag, collisionInfo, dynamicInfo, the lists of visible regions) stays allocated, and a sky region's
   ambient light keeps its user: the DLL's own mistake. Always 0. */
#include "Region.h"

int __cdecl _t3dRemoveActiveAI(T3D_WORLD* world, void* object);                /* 0x1000b520 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);   /* 0x10012860 */
void __cdecl t3dFreeMemory(void* memory);                                      /* 0x100813a0 */

int __cdecl _t3dDestroyRegion(T3D_WORLD* world, T3D_REGION* region)   /* 0x1001f210 */
{
    T3D_REGIONDYNAMICINFO* contents;

    if (region->activeAI)
        _t3dRemoveActiveAI(world, region);
    if (region->flags & 1)
        t3dRemoveEntryFromDictionary(world, region->tag);
    if (region->renderInfo && region->renderInfo->type == 0x25) {
        if (region->renderInfo->ambientLight)
            region->renderInfo->ambientLight->shareCount--;
    }
    contents = region->dynamicInfo;
    if (contents) {
        switch (contents->type) {
        case 0x27:
        case 0x29:
            if (contents->actorNumbers)
                t3dFreeMemory(contents->actorNumbers);
            if (contents->lights)
                t3dFreeMemory(contents->lights);
            t3dFreeReferenceList(&contents->zones);
            break;
        }
    }
    if (!(region->flags & 0x20))
        t3dFreeMemory(region->renderInfo);
    return 0;
}
