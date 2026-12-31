/* 0x1001ec60 t3dUndefinePolyhedron: takes a definition and its default instance out of the world and frees them. Gives 0, or -49858 while
   anything but the default instance uses it; nothing is changed then. */
#include "Polyhdrn.h"

int __cdecl t3dUndefinePolyhedron(T3D_WORLD* world, PolyhedronDefinition* definition)   /* 0x1001ec60 */
{
    T3D_POLYHEDRONINSTANCE* polyhedron;
    T3D_EDGEPOLYGON *polygons, *polygon;
    int result;

    if (definition->shareCount != 1)
        return -49858;
    polyhedron = definition->defaultInstance;
    if (polyhedron->flags & 1)
        t3dRemoveEntryFromDictionary(world, polyhedron->tag);
    _t3dRemoveItemFromList(world, polyhedron);
    if (polyhedron->tag)
        t3dFreeMemory(polyhedron->tag);
    t3dFreeMemory(polyhedron);
    polygons = definition->edgePolygons;
    polygon = polygons + definition->numEdgePolygons;
    while (polygon-- > polygons)
        t3dFreeMemory(polygon->edges);
    t3dFreeMemory(polygons);
    t3dFreeMemory(definition->vertices);
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    result = _t3dRemoveItemFromList(world, definition);
    if (definition->tag)
        t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    return result;
}
