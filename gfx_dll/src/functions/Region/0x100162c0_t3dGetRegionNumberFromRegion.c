/* 0x100162c0 t3dGetRegionNumberFromRegion: a region's number, its place in the world's list. t3dGetEdgePolygonNumEdges has the same code;
   the linker kept one copy. */
#include "Region.h"

unsigned int __cdecl t3dGetRegionNumberFromRegion(T3D_REGION* region)   /* 0x100162c0 */
{
    return region->number;
}
