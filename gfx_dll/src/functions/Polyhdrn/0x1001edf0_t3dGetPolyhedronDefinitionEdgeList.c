/* 0x1001edf0 t3dGetPolyhedronDefinitionEdgeList: every edge of a definition once, also when two polygons share it. *edges gets a new list
   with the two ends of each edge, which the caller frees with t3dFreeMemory; *count is the number of edges. Gives 0. Two mistakes of the
   DLL's own: for a definition without edges it gives one, with both ends at 0, 0, 0; and after the second allocation it tests edges and
   not *edges, which does no harm: t3dAllocateMemory 0x10081140 never gives 0 for less than 100 MB. Neither the DLL nor eqgame calls it. */
#include "Polyhdrn.h"

#include <stdlib.h>

int __cdecl compareEdges(const void* first, const void* second);               /* 0x1001efb0 */

int __cdecl t3dGetPolyhedronDefinitionEdgeList(PolyhedronDefinition* definition, unsigned int* count, T3D_XYZ** edges)   /* 0x1001edf0 */
{
    T3D_EDGEPOLYGON *polygon, *end;
    T3D_EDGE *edge, *edgeEnd;
    T3D_XYZ **pairs, **pair, **last, **pairEnd;
    T3D_XYZ *first, *second;
    unsigned int total, different, n;
    int result = -49858;

    *edges = 0;
    *count = 0;
    end = definition->edgePolygons + definition->numEdgePolygons;
    total = 0;
    for (polygon = definition->edgePolygons; polygon < end; polygon++)
        total += polygon->numEdges;
    pairs = (T3D_XYZ**)t3dAllocateMemory(total * 2 * sizeof(T3D_XYZ*));
    if (pairs) {
        n = 0;
        for (polygon = definition->edgePolygons; polygon < end; polygon++) {
            edge = polygon->edges;
            edgeEnd = edge + polygon->numEdges;
            for (; edge < edgeEnd; edge++) {
                first = edge->vertex1;
                second = edge->vertex2;
                if (first < second) {
                    pairs[n++] = first;
                    pairs[n++] = second;
                } else {
                    pairs[n++] = second;
                    pairs[n++] = first;
                }
            }
        }
        qsort(pairs, total, 2 * sizeof(T3D_XYZ*), compareEdges);
        different = 1;
        last = pairs;
        for (pair = pairs + 2, pairEnd = pairs + n; pair < pairEnd; pair += 2) {
            if (pair[0] == last[0] && pair[1] == last[1])
                pair[0] = 0;
            else {
                different++;
                last = pair;
            }
        }
        *edges = (T3D_XYZ*)t3dAllocateMemory(different * 2 * sizeof(T3D_XYZ));
        if (edges) {
            n = 0;
            for (pair = pairs; pair < pairEnd; pair += 2) {
                if (pair[0]) {
                    (*edges)[n++] = *pair[0];
                    (*edges)[n++] = *pair[1];
                }
            }
            *count = different;
            result = 0;
        }
        t3dFreeMemory(pairs);
    }
    return result;
}
