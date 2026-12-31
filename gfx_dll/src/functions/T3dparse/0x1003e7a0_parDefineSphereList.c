/* 0x1003e7a0 parDefineSphereList: defines a sphere list with what the parser has read; returns 1 when something else has the tag. Named
   as in the PPC client, parseSphereListDefinition here before. */
#include "T3dparse.h"
#include "Sphrlist.h"

SphereListDefinition* __cdecl t3dDefineSphereList(T3D_WORLD* world, const char* tag, float boundingRadius,
    unsigned int count, T3D_XYZ* centerList, float* radiusList, float scale);   /* 0x100217b0 */

int __cdecl parDefineSphereList(T3D_PARSECONTEXT* parser, const char* tag, float boundingRadius, float scale, unsigned int count,
    T3D_XYZ* centerList, float* radiusList)   /* 0x1003e7a0 */
{
    T3D_WORLD* world = parser->world;

    if (!t3dDefineSphereList(world, tag, boundingRadius, count, centerList, radiusList, scale)) {
        _t3dParseError(parser, "cannot define sphere list: %s", tag);
        return 1;
    }
    return 0;
}
