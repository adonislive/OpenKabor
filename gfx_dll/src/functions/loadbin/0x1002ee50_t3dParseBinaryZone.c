/* 0x1002ee50 _t3dParseBinaryZone: fragment type 0x29, a zone: its regions and its user data. Gives the zone from t3dCreateZone 0x10028a50, 0 when
   that gives none. */
#include "WorldFile.h"

typedef struct BinaryZone {
    int tag;
    unsigned int flags;                 /* 0x04: by its place, as in the other fragments; not used here, and 0 in all of the game's files */
    unsigned int numRegions;            /* 0x08 */
    unsigned int data[1];               /* 0x0C: the regions' numbers, the size of the zone's data, and the data */
} BinaryZone;

T3D_OBJECT* __cdecl t3dCreateZone(T3D_WORLD* world);   /* 0x10028a50 */
int __cdecl t3dDestroyZone(T3D_WORLD* world, T3D_OBJECT* zone);   /* 0x10028ac0 */
void* __cdecl t3dGetRegionFromRegionNumber(T3D_WORLD* world, unsigned int number);   /* 0x1001f430 */
int __cdecl t3dAddRegionToZone(T3D_WORLD* world, void* region, T3D_OBJECT* zone);   /* 0x10028b80 */
int __cdecl t3dSetZoneUserData(T3D_OBJECT* zone, void* data);   /* 0x10019df0 */
void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl _t3dParseBinaryCopyAndDecode(void* to, const void* from, unsigned int size);            /* 0x1002b440 */

T3D_OBJECT* __cdecl _t3dParseBinaryZone(T3D_BINARYLOADCONTEXT* file)   /* 0x1002ee50 */
{
    BinaryZone* fragment = (BinaryZone*)file->fragment;
    unsigned int* data = fragment->data;
    T3D_OBJECT* zone = t3dCreateZone(file->world);
    unsigned int i, size;
    void* copy;

    if (zone) {
        setFragmentTag(file, zone, fragment->tag);
        if (file->loadFlags)
            zone->flags |= 0x10;
        for (i = 0; i < fragment->numRegions; i++) {
            void* region = t3dGetRegionFromRegionNumber(file->world, *data++);
            t3dAddRegionToZone(file->world, region, zone);
        }
        size = *data++;
        if (size > 0) {
            copy = t3dAllocateMemory(size);
            if (!copy) {
                t3dDestroyZone(file->world, zone);
                zone = 0;
            } else {
                _t3dParseBinaryCopyAndDecode(copy, data, size);
                t3dSetZoneUserData(zone, copy);
            }
        }
    }
    return zone;
}
