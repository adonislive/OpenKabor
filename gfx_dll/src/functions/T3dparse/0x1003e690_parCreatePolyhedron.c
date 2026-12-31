/* 0x1003e690 parCreatePolyhedron: a polyhedron of the definition with this tag, with a tag and a size of its own when it
   gets them; returns 1 when nothing has that tag; that it is a polyhedron's definition is not tested. Named as in the PPC client,
   createPolyhedronFromDefinition here before. */
#include "T3dparse.h"
#include "Polyhdrn.h"

T3D_POLYHEDRONINSTANCE* __cdecl t3dCreatePolyhedron(T3D_WORLD* world, PolyhedronDefinition* definition);     /* 0x1001ed80 */
int __cdecl t3dSetPolyhedronTag(T3D_WORLD* world, T3D_POLYHEDRONINSTANCE* polyhedron, const char* tag);               /* 0x10021ca0 */
int __cdecl t3dSetPolyhedronScaleFactor(T3D_POLYHEDRONINSTANCE* polyhedron, float scale);                                  /* 0x10021af0 */

int __cdecl parCreatePolyhedron(T3D_PARSECONTEXT* parser, T3D_POLYHEDRONINSTANCE** to, const char* definitionTag,
    const char* tag, float scale)   /* 0x1003e690 */
{
    T3D_WORLD* world = parser->world;
    PolyhedronDefinition* definition = (PolyhedronDefinition*)t3dGetPointerFromDictionary(world, definitionTag);

    if (!definition) {
        _t3dParseError(parser, "no definition for polyhedron: %s", definitionTag);
        return 1;
    }
    *to = t3dCreatePolyhedron(world, definition);
    if (!*to) {
        _t3dParseError(parser, "could not create polyhedron");
        return 1;
    }
    if (tag && t3dSetPolyhedronTag(world, *to, tag)) {
        _t3dParseError(parser, "cannot set polyhedron tag");
        return 1;
    }
    if (0.0f != scale && t3dSetPolyhedronScaleFactor(*to, scale)) {
        _t3dParseError(parser, "cannot set polyhedron scale factor");
        return 1;
    }
    return 0;
}
