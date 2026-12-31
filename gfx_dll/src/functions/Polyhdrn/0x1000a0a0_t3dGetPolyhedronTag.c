/* 0x1000a0a0 t3dGetPolyhedronTag: copies a polyhedron's tag to tag, or an empty string when it has none. How much room tag has is not
   asked: it takes t3dGetPolyhedronTagLength 0x100229c0 + 1 bytes. Gives 0. t3dGet3DSpriteDefinitionTag has the same code; the linker kept
   one copy. */
#include "Polyhdrn.h"

#include <string.h>

int __cdecl t3dGetPolyhedronTag(T3D_POLYHEDRONINSTANCE* polyhedron, char* tag)   /* 0x1000a0a0 */
{
    if (!polyhedron->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, polyhedron->tag);
    return 0;
}
