/* 0x1001e860 t3dDefinePolyhedron: a new definition of a polyhedron with this tag, and its default instance with this scale. The vertices,
   the polygons and their edges are copied; the copied edges point to the copied vertices, so the caller's edges have to point into
   vertexList. If there is a definition with this tag already, that one is given back as it is; 0 when the tag belongs to an object of
   another type. */
#include "Polyhdrn.h"

#include <string.h>

void* __cdecl t3dGetPointerFromDictionary(T3D_WORLD* world, const char* tag);  /* 0x10012980 */
int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object);           /* 0x10011f70 */

PolyhedronDefinition* __cdecl t3dDefinePolyhedron(T3D_WORLD* world, const char* tag, float radius, unsigned int polygonCount,
    T3D_EDGEPOLYGON* polygonList, unsigned int vertexCount, T3D_XYZ* vertexList, float scale)   /* 0x1001e860 */
{
    PolyhedronDefinition* definition;
    T3D_POLYHEDRONINSTANCE* polyhedron;
    T3D_XYZ* vertices;
    T3D_EDGEPOLYGON *polygons, *polygon, *other, *end;
    T3D_EDGE *edges, *edge;
    unsigned int size;

    definition = (PolyhedronDefinition*)t3dGetPointerFromDictionary(world, tag);
    if (definition) {
        if (definition->type != 1)
            definition = 0;
        goto done;
    }
    definition = (PolyhedronDefinition*)t3dAllocateMemory(sizeof(PolyhedronDefinition));
    if (definition) {
        definition->type = 1;
        definition->flags = 0;
        definition->shareCount = 1;
        definition->boundingRadius = radius;
        definition->numVertices = vertexCount;
        definition->numEdgePolygons = polygonCount;
        definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!definition->tag) {
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        strcpy(definition->tag, tag);
        if (_t3dAddItemToList(world, definition)) {
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        if (t3dAddEntryToDictionary(world, definition) < 0) {
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        vertices = (T3D_XYZ*)t3dAllocateMemory(vertexCount * sizeof(T3D_XYZ));
        if (!vertices) {
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        definition->vertices = vertices;
        memcpy(vertices, vertexList, vertexCount * sizeof(T3D_XYZ));
        polyhedron = (T3D_POLYHEDRONINSTANCE*)t3dAllocateMemory(sizeof(T3D_POLYHEDRONINSTANCE));
        if (!polyhedron) {
            t3dFreeMemory(vertices);
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        definition->defaultInstance = polyhedron;
        polyhedron->type = 2;
        polyhedron->tag = 0;
        polyhedron->flags = 0;
        polyhedron->shareCount = 0;
        polyhedron->scaleFactor = scale;
        polyhedron->definition = definition;
        if (_t3dAddItemToList(world, polyhedron) < 0) {
            t3dFreeMemory(polyhedron);
            t3dFreeMemory(vertices);
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        polygons = (T3D_EDGEPOLYGON*)t3dAllocateMemory(polygonCount * sizeof(T3D_EDGEPOLYGON));
        if (!polygons) {
            _t3dRemoveItemFromList(world, polyhedron);
            t3dFreeMemory(polyhedron);
            t3dFreeMemory(vertices);
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        definition->edgePolygons = polygons;
        memcpy(polygons, polygonList, polygonCount * sizeof(T3D_EDGEPOLYGON));
        end = polygons + polygonCount;
        polygon = end;
        while (polygon-- > polygons) {
            size = polygon->numEdges * sizeof(T3D_EDGE);
            edges = (T3D_EDGE*)t3dAllocateMemory(size);
            if (!edges) {
                for (other = &polygons[polygonCount - 1]; other > polygon; other--)
                    t3dFreeMemory(other->edges);
                t3dFreeMemory(polygons);
                _t3dRemoveItemFromList(world, polyhedron);
                t3dFreeMemory(polyhedron);
                t3dFreeMemory(vertices);
                t3dRemoveEntryFromDictionary(world, tag);
                _t3dRemoveItemFromList(world, definition);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            memcpy(edges, polygon->edges, size);
            polygon->edges = edges;
            edge = (T3D_EDGE*)((char*)edges + size);
            while (edge-- > edges) {
                edge->vertex1 = vertices + (edge->vertex1 - vertexList);
                edge->vertex2 = vertices + (edge->vertex2 - vertexList);
            }
        }
    }
done:
    return definition;
}
