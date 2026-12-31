/* 0x1000a0a0 t3dGetSphereListTag: copies a sphere list's tag to tag, or an empty string when it has none. How much room tag has is not
   asked: it takes t3dGetSphereListTagLength 0x100229c0 + 1 bytes. Gives 0. t3dGet3DSpriteDefinitionTag has the same code; the linker kept
   one copy. */
#include "Sphrlist.h"

#include <string.h>

int __cdecl t3dGetSphereListTag(T3D_SPHERELISTINSTANCE* list, char* tag)   /* 0x1000a0a0 */
{
    if (!list->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, list->tag);
    return 0;
}
