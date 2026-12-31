/* 0x100283b0 s3dDecodePVSForRegion: puts the numbers of all regions that are visible from one region into the world's
   visibleRegionNumbers, unless they are there already. PVS: the potentially visible set, kept in one of three ways. To the plain
   list its own number is added; the two packed ones are taken as they are. Gives 0, or -49858
   when that list can't grow because memory is short; the memory of the old one is lost then: the DLL's own mistake. */
#include "Zoneapi.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void* __cdecl t3dReallocateMemory(void* old, unsigned int size);                    /* 0x10081280 */

int __cdecl s3dDecodePVSForRegion(T3D_WORLD* world, unsigned int number)   /* 0x100283b0 */
{
    int result = 0;
    unsigned int total = 0;
    unsigned int next = 0;
    RegionRenderInfo* renderInfo;
    unsigned int* out;
    unsigned int left, count, seen, word;
    unsigned short* words;
    unsigned char* bytes;

    if (!world->visibleRegionNumbers) {
        world->visibleRegionNumbers = (unsigned int*)t3dAllocateMemory(world->numRegions * sizeof(unsigned int));
        if (!world->visibleRegionNumbers) {
            result = -49858;
            goto done;
        }
        world->maxVisibleRegions = world->numRegions;
    } else {
        if (world->visibleFromRegion == number)
            goto done;
        if (world->maxVisibleRegions < world->numRegions) {
            world->visibleRegionNumbers = (unsigned int*)t3dReallocateMemory(world->visibleRegionNumbers, world->numRegions * sizeof(unsigned int));
            if (!world->visibleRegionNumbers) {
                result = -49858;
                goto done;
            }
            world->maxVisibleRegions = world->numRegions;
        }
    }
    renderInfo = WORLD_REGION(world, number)->renderInfo;
    left = renderInfo->visibleLists->length;
    words = (unsigned short*)renderInfo->visibleLists->regions;
    out = world->visibleRegionNumbers;
    if (renderInfo->listFormat == 1) {
        for (; left; left--) {
            word = *words;
            count = word & 0x3fff;
            switch (word & 0xc000) {
            case 0x4000:                    /* some regions that aren't visible (7 bits), then some that are (7 bits) */
                next += count >> 7;
                count &= 0x7f;
                total += count;
                for (; count; count--) {
                    *out = next++;
                    out++;
                }
                break;
            case 0x8000:                    /* some that are, then some that aren't */
                seen = count >> 7;
                count &= 0x7f;
                total += seen;
                for (; seen; seen--) {
                    *out = next++;
                    out++;
                }
            case 0:                         /* only some that aren't */
                next += count;
                break;
            case 0xc000:                    /* only some that are */
                total += count;
                for (; count; count--) {
                    *out = next++;
                    out++;
                }
                break;
            }
            words++;
        }
    } else if (renderInfo->listFormat == 2) {
        bytes = (unsigned char*)words;
        while (left) {
            if (*bytes == 0x3f) {           /* more that aren't visible: the number is in the next two bytes */
                bytes++;
                count = *bytes++;
                count += *bytes++ << 8;
                left -= 3;
                next += count;
            } else if (*bytes == 0xff) {    /* the same for ones that are */
                bytes++;
                count = *bytes++;
                count += *bytes++ << 8;
                left -= 3;
                total += count;
                for (; count; count--) {
                    *out = next++;
                    out++;
                }
            } else {
                count = *bytes & 0x3f;
                switch (*bytes & 0xc0) {    /* as above, with 3 bits and 3 bits */
                case 0x40:
                    next += count >> 3;
                    count &= 7;
                    total += count;
                    for (; count; count--) {
                        *out = next++;
                        out++;
                    }
                    break;
                case 0x80:
                    seen = count >> 3;
                    count &= 7;
                    total += seen;
                    for (; seen; seen--) {
                        *out = next++;
                        out++;
                    }
                case 0:
                    next += count;
                    break;
                case 0xc0:
                    total += count;
                    for (; count; count--) {
                        *out = next++;
                        out++;
                    }
                    break;
                }
                bytes++;
                left--;
            }
        }
    } else {
        total = left + 1;
        while (left && *words < number) {
            *out = *words++;
            out++;
            left--;
        }
        *out++ = number;
        while (left) {
            *out = *words++;
            out++;
            left--;
        }
    }
    world->numVisibleRegions = total;
    world->visibleFromRegion = number;
done:
    return result;
}
