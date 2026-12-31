/* 0x1003e250 newRegionRenderInfo: makes the record of how a region is drawn (type 0x25), with the ambient light it gets, which then has one
   user more. The memory is not tested. The first three parameters are not used; their names are what the parser gives for them. Named as in the PPC client,
   createT3dObject here before. */
#include "T3dparse.h"
#include "Zoneapi.h"

int __cdecl t3dShareObject(void* object);       /* 0x1001da90 */

RegionRenderInfo* __cdecl newRegionRenderInfo(int numWalls, List* walls, int numRenderVertices,
                                              struct T3D_tagLIGHTINSTANCE* ambientLight)   /* 0x1003e250 */
{
    RegionRenderInfo* renderInfo = (RegionRenderInfo*)t3dAllocateMemory(sizeof(RegionRenderInfo));

    renderInfo->type = 0x25;
    renderInfo->ambientLight = ambientLight;
    if (ambientLight)
        t3dShareObject(ambientLight);
    renderInfo->visibleLists = 0;
    renderInfo->nodes = 0;
    renderInfo->foggy = 0;
    renderInfo->listFormat = 0;
    renderInfo->sprite = 0;
    return renderInfo;
}
