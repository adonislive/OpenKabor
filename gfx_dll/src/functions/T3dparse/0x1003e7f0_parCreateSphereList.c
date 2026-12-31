/* 0x1003e7f0 parCreateSphereList: a sphere list of the definition with this tag, with a tag and a size of its own when it
   gets them; returns 1 when nothing has that tag; that it is a sphere list's definition is not tested. Named as in the PPC client,
   createSphereListFromDefinition here before. */
#include "T3dparse.h"
#include "Sphrlist.h"

T3D_SPHERELISTINSTANCE* __cdecl t3dCreateSphereList(T3D_WORLD* world, SphereListDefinition* definition);     /* 0x10021b60 */
int __cdecl t3dSetSphereListTag(T3D_WORLD* world, T3D_SPHERELISTINSTANCE* list, const char* tag);                     /* 0x10021ca0 */
int __cdecl t3dSetSphereListScaleFactor(T3D_SPHERELISTINSTANCE* list, float scale);                                        /* 0x10021af0 */

int __cdecl parCreateSphereList(T3D_PARSECONTEXT* parser, T3D_SPHERELISTINSTANCE** to, const char* definitionTag,
    const char* tag, float scale)   /* 0x1003e7f0 */
{
    T3D_WORLD* world = parser->world;
    SphereListDefinition* definition = (SphereListDefinition*)t3dGetPointerFromDictionary(world, definitionTag);

    if (!definition) {
        _t3dParseError(parser, "no definition for sphere list: %s", definitionTag);
        return 1;
    }
    *to = t3dCreateSphereList(world, definition);
    if (!*to) {
        _t3dParseError(parser, "could not create sphere list");
        return 1;
    }
    if (tag && t3dSetSphereListTag(world, *to, tag)) {
        _t3dParseError(parser, "cannot set sphere list tag");
        return 1;
    }
    if (0.0f != scale && t3dSetSphereListScaleFactor(*to, scale)) {
        _t3dParseError(parser, "cannot set sphere list scale factor");
        return 1;
    }
    return 0;
}
