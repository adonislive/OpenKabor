/* 0x1003e5c0 CleanupPolyhedronDefinition: frees the parser's lists of a polyhedron's vertices and polygons, and the edges of each polygon.
   Named as in the PPC client, freeT3DMemoryBuffers here before. */
#include "T3dparse.h"
#include "Polyhdrn.h"

/* the code of deleteList 0x1003e150, which stands here twice; the name of the copy is ours */
static __inline void freeList(List* list)
{
    t3dFreeMemory(list->items);
    list->items = NULL;
    list->room = 0;
    list->itemSize = 0;
    list->length = 0;
}

void __cdecl CleanupPolyhedronDefinition(List* vertices, List* polygons)   /* 0x1003e5c0 */
{
    T3D_EDGEPOLYGON* items = (T3D_EDGEPOLYGON*)polygons->items;
    T3D_EDGEPOLYGON* item = items + polygons->length;

    while (item-- > items)
        t3dFreeMemory(item->edges);
    freeList(polygons);
    freeList(vertices);
}
