/* 0x10022c70 t3dSetRegionTag: gives a region a copy of tag for its tag, or none for 0. If the old tag was in the world's dictionary, the
   new one goes in, unless it is there already for something else. Always gives 0: the errors it looks for would come from a world without
   a dictionary, and then no tag is in one, or from no memory, and then t3dAllocateMemory 0x10081140 ends the program. In a region from a
   binary world file (flag 0x20) the tag lies in the same memory as the region's other parts, and here it is freed as if it had memory of
   its own: the DLL's own mistake. t3dSetSimpleSpriteTag has the same code; the linker kept one copy. */
#include "Region.h"

#include <string.h>

int __cdecl t3dSetRegionTag(T3D_WORLD* world, T3D_REGION* region, const char* tag)   /* 0x10022c70 */
{
    int result = 0;
    int listed = region->flags & 1;

    if (listed) {
        result = t3dRemoveEntryFromDictionary(world, region->tag);
        if (result)
            goto done;
    }
    if (region->tag)
        t3dFreeMemory(region->tag);
    if (tag) {
        region->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!region->tag) {
            result = -1;
            goto done;
        }
        strcpy(region->tag, tag);
        if (listed && !t3dGetPointerFromDictionary(world, tag)) {
            result = t3dAddEntryToDictionary(world, region);
            if (result < 0)
                goto done;
        }
    } else {
        region->tag = 0;
    }
done:
    return result;
}
