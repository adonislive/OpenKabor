/* Object.h -- what every object of the world starts with, whatever its type. "Object" is a hint from the Mac client's file
   list (SRC/database/Object.c); nothing in this DLL names the file. What the fields mean comes from the exported functions
   that use them. */
#ifndef OBJECT_H
#define OBJECT_H

#include <string.h>
#include "World.h"

/* The type of an object, or of another record that starts with a type. Each number is the one that the function which makes the record puts
   there; they are not the numbers that the pieces of a binary world file have (t3dReadBinaryWorldObject 0x1002b4e0). "Definition" and the
   thing itself: many things may share one definition. The world has a list for each type with a * (ItemList.h).
     0            nothing: no sprite, no volume (t3dgnNullDataType 0x10a47ed0)
     0x01* 0x02*  polyhedron definition, polyhedron
     0x03* 0x04*  sphere list definition, sphere list
     0x05* 0x06*  simple sprite definition, simple sprite
     0x07* 0x08*  blit sprite definition, blit sprite
     0x09* 0x0a*  2D sprite definition, 2D sprite
     0x0b* 0x0c*  3D sprite definition, 3D sprite
     0x11* 0x12*  composite sprite definition, composite sprite
     0x13* 0x14*  hierarchical sprite definition, hierarchical sprite
     0x15* 0x16*  track definition, track
     0x17* 0x18*  actor definition, actor
     0x19*        region
     0x1a*        AI
     0x1b*        texture (T3D_tagBMINFO)
     0x1c* 0x1d*  light definition, light
     0x1e* 0x1f*  point light, directional light
     0x23*        palette
     0x24*        no name: nothing in this DLL makes one, nor do the Mac and PPC clients
     0x25 0x28    how a region is drawn; how a sky region is drawn
     0x26         a region's collision info; this number is all it holds
     0x27 0x29    what changes in a region (0x29: the world file calls it active; no function treats the two differently)
     0x2a 0x2b    sphere, sphere with a place of its own
     0x2c 0x2d    sphylinder (Volume.h), sphylinder with a place of its own
     0x2e         in a volume's place: the volume of the sprite that the actor shows (t3dgnSpriteVolumeOnlyDataType 0x100f9314)
     0x2f         plane
     0x32 0x33    edge, polygon with edges
     0x34         polygon
     0x37         render info (Renderinfo.h), and the render context too
     0x39         camera
     0x3a         world
     0x3b         dag: a part of a hierarchical sprite
     0x3c         reference list
     0x3d - 0x43  no objects: the messages that an actor's callback gets (Actor_data.c; 0x3f World_data.c; 0x42, 0x43
                  saveActorInstanceToEnvironment 0x1003fb20)
     0x44*        zone
     0x45* 0x46*  material definition, material palette
     0x47* 0x48*  DM sprite definition, DM sprite
     0x49* 0x4a*  DM track definition, DM track
     0x4b         face of a DM sprite
     0x4c* 0x4d*  particle cloud definition, particle cloud
     0x4e* 0x4f*  DM RGB track definition, DM RGB track
     0x50*        font texture
     0x51*        string sprite
     0x52         in a volume's place: the mesh of that sprite (t3dgnSpriteDefPolyhedronDataType 0x100f9318)
     0x53*        allocation pool
     0x54         in a volume's place: the parts of that hierarchical sprite (t3dgnDAGCollisionsDataType 0x100f931c)
   Never seen in this DLL: 0x0d to 0x10, 0x20 to 0x22, 0x30, 0x31, 0x35, 0x36, 0x38. */
struct _T3D_OBJECT {                    /* T3D_OBJECT, World.h; the name is the Mac and PPC clients'. 0x1001d380 */
    T3D_DATATYPE type;                  /* 0x00 see above */
    char* numberOrTag;                  /* 0x04 the object's number in the world's list of its type; a dag (type 0x3b) keeps its tag here */
    char* tag;                          /* 0x08 */
    unsigned int flags;                 /* 0x0C 1: in the dictionary, 2: its entry there is temporary, 4: its tag is temporary, 0x10: from a world
                                           file that was loaded with flags; _t3dFlushList 0x10022da0 leaves it alone. 0x20: its memory, or a part
                                           of it, is not its own to free; the headers of the types that have it say which */
    int shareCount;                     /* 0x10 how many use it (t3dShareObject) */
};

/* One case for each type that has a tag, all with the same code. The bytes only come out with the code written once per type (the
   compiler then keeps one copy); each type must have had its own record in the original. */
#define EACH_TAGGED(code) /* 0x1001d380 */ \
    case 0x01: code case 0x02: code case 0x03: code case 0x04: code case 0x05: code case 0x06: code \
    case 0x07: code case 0x08: code case 0x09: code case 0x0a: code case 0x0b: code case 0x0c: code \
    case 0x11: code case 0x12: code case 0x13: code case 0x14: code case 0x15: code case 0x16: code \
    case 0x17: code case 0x18: code case 0x19: code case 0x1a: code case 0x1b: code case 0x1c: code \
    case 0x1d: code case 0x1e: code case 0x1f: code case 0x23: code case 0x24: code case 0x44: code \
    case 0x45: code case 0x46: code case 0x47: code case 0x48: code case 0x49: code case 0x4a: code \
    case 0x4c: code case 0x4d: code case 0x4e: code case 0x4f: code case 0x50: code case 0x51: code \
    case 0x53: code

/* the same for the types that count how many use them */
#define EACH_SHARED(code) /* 0x1001da10 */ \
    case 0x01: code case 0x03: code case 0x05: code case 0x06: code case 0x07: code case 0x08: code \
    case 0x09: code case 0x0a: code case 0x0b: code case 0x0c: code case 0x11: code case 0x12: code \
    case 0x13: code case 0x14: code case 0x15: code case 0x16: code case 0x17: code case 0x1b: code \
    case 0x1c: code case 0x1d: code case 0x45: code case 0x46: code case 0x47: code case 0x48: code \
    case 0x49: code case 0x4a: code case 0x4c: code case 0x4d: code case 0x4e: code case 0x4f: code \
    case 0x50: code case 0x51: code case 0x53: code

void* __cdecl t3dAllocateMemory(unsigned int size);                                     /* 0x10081140 */
void* __cdecl t3dReallocateMemory(void* old, unsigned int size);                        /* 0x10081280 */
void __cdecl t3dFreeMemory(void* memory);                                               /* 0x100813a0 */
int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object);                    /* 0x10011f70 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);            /* 0x10012860 */
void* __cdecl t3dGetPointerFromDictionary(T3D_WORLD* world, const char* tag);           /* 0x10012980 */
int __cdecl t3dShareObject(void* object);                                               /* 0x1001da90: one user more; callers pass objects of every type */
int __cdecl t3dUnshareObject(void* object);                                             /* 0x1001db20: one user less */

#endif
