/* 0x10027ac0 t3dWorldRemoveTemporaryTags: takes the objects whose entry there or whose tag is temporary out of the dictionary, and
   frees the temporary tags. Gives 0. The DLL's own mistake: tracks and their definitions (0x16, 0x15) are missing in the switch, though
   t3dSetObjectTagTemporary 0x1001d620 takes them; they keep their tags and stay in the dictionary. */
#include "Object.h"

int __cdecl t3dWorldRemoveTemporaryTags(T3D_WORLD* world)   /* 0x10027ac0 */
{
    T3D_OBJECT** objects;
    T3D_OBJECT** end;
    T3D_OBJECT* object;
    char** tag;
    unsigned int* flags;

    objects = (T3D_OBJECT**)world->temporaryTagObjects;
    if (objects) {
        for (end = objects + world->numTemporaryTagObjects; objects < end; objects++) {
            object = *objects;
            /* at least two groups: with all types in one the compiler keeps no variable for the tag */
            switch (object->type) {
            case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07: case 0x08: case 0x09:
            case 0x0a: case 0x0b: case 0x0c: case 0x11: case 0x12: case 0x13: case 0x14: case 0x17: case 0x18:
            case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d: case 0x1e: case 0x1f: case 0x23: case 0x24:
                flags = &object->flags;
                tag = &object->tag;
                break;
            case 0x44: case 0x45: case 0x46: case 0x47: case 0x48: case 0x49: case 0x4a: case 0x4c: case 0x4d:
            case 0x4e: case 0x4f: case 0x50: case 0x51: case 0x53:
                flags = &object->flags;
                tag = &object->tag;
                break;
            default:
                flags = 0;
                break;
            }
            if (flags) {
                if ((*flags & 1) && (*flags & 6))       /* in the dictionary, and its entry or its tag is temporary */
                    t3dRemoveEntryFromDictionary(world, *tag);
                if (*flags & 4) {                       /* its tag is temporary */
                    t3dFreeMemory(*tag);
                    *tag = 0;
                }
                *flags &= ~6;
            }
        }
        t3dFreeMemory(world->temporaryTagObjects);
        world->temporaryTagObjects = 0;
    }
    world->maxTemporaryTagObjects = 0;
    world->numTemporaryTagObjects = 0;
    return 0;
}
