/* Zoneapi.h -- zones (named sets of the world's regions), the regions themselves with what is in them and what is seen from them, a place
   in the world (T3D_LOCATION), and the actors and their definitions. "Zoneapi" is a hint from the Mac client's file list
   (SRC/database/Zoneapi.c); nothing in this DLL names the file. What the fields mean comes from the exported functions that use them. */
#ifndef ZONEAPI_H
#define ZONEAPI_H

#include "World.h"
#include "Volume.h"

typedef struct Zone {                       /* our name (t3dCreateZone 0x10028a50) */
    int type;                               /* 0x00 always 0x44 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    ReferenceList regions;                  /* 0x10 the regions in it, in the order of their addresses */
    char* userData;                         /* 0x20 a text */
    ActiveAI* activeAI;                     /* 0x24 its place among the active AIs (_t3dAppendItemToActiveAIList 0x1000b060) */
} Zone;

typedef struct T3D_REGIONCOLLISIONINFO {    /* the name is the PPC client's (_T3D_REGIONCOLLISIONINFO) */
    int type;                               /* 0x00 always 0x26 */
} T3D_REGIONCOLLISIONINFO;

typedef struct _T3D_REGIONDYNAMICINFO {     /* what is in a region; the name is the PPC client's */
    int type;                               /* 0x00 0x27, or 0x29 (the text parser's ACTIVEGEOMETRYREGION, a binary file's fragment
                                               0x23); nothing treats the two differently. A sky region has the empty object, type 0 */
    unsigned int numActors;                 /* 0x04 */
    unsigned int maxActors;                 /* 0x08 room in actorNumbers */
    unsigned int* actorNumbers;             /* 0x0C the actors that touch it, by number */
    unsigned int numLights;                 /* 0x10 */
    unsigned int maxLights;                 /* 0x14 room in lights */
    struct WorldLight** lights;             /* 0x18 the lights that shine in it, directional ones first */
    unsigned int field_1C;                  /* 0x1C by its place how many are in a third list; set to 0, nothing reads it, in the clients either */
    unsigned int field_20;                  /* 0x20 by its place the room in the third list; set to 3, as maxLights is; nothing reads it, as before */
    void* field_24;                         /* 0x24 by its place the third list's memory; set to 0, and nothing allocates, reads or frees it */
    ReferenceList zones;                    /* 0x28 the zones it belongs to, in the order of their addresses */
    float reverbVolume;                     /* 0x38 the parser's words are REVERBVOLUME and REVERBOFFSET; nothing reads the two */
    int reverbOffset;                       /* 0x3C */
} T3D_REGIONDYNAMICINFO;

typedef struct VisibleList {                /* what is visible from a region or from one part of it; our name */
    unsigned int length;                    /* 0x00 */
    void* regions;                          /* 0x04 region numbers, packed as RegionRenderInfo's listFormat says */
} VisibleList;

typedef struct RegionRenderInfo {           /* named after the PPC client's newRegionRenderInfo */
    int type;                               /* 0x00 always 0x25 */
    struct T3D_tagLIGHTINSTANCE* ambientLight; /* 0x04 */
    VisibleList* visibleLists;              /* 0x08 */
    WorldNode* nodes;                       /* 0x0C the region's parts; the last node's regionNumber is the part's VisibleList */
    int field_10;                           /* 0x10 neither loader sets it, nor does the PPC client's newRegionRenderInfo; no use of it found */
    int foggy;                              /* 0x14 not 0: foggy (t3dIsRegionFoggy) */
    int listFormat;                         /* 0x18 how the lists are packed: 1 runs in 2 bytes, 2 runs in 1 or 3 bytes, else region numbers */
    T3D_OBJECT* sprite;                     /* 0x1C what is drawn of the region: a DM sprite or a definition of one (t3dRenderPartialScene) */
} RegionRenderInfo;

typedef struct T3D_REGION {                 /* the name is the Mac and PPC clients' */
    int type;                               /* 0x00 always 0x19 */
    unsigned int number;                    /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x10: as in Object.h, 0x20: tag, renderInfo, collisionInfo and
                                               dynamicInfo lie in one piece of memory (_t3dParseBinaryRegion 0x1002ea60), 0x80000000 water,
                                               0x40000000 lava, 0x20000000 slime (t3dTranslateZonesToRegionEnvironmentFlags 0x10029e30) */
    T3D_XYZSPHERE boundingSphere;           /* 0x10 t3dGetRegionBoundingSphere */
    RegionRenderInfo* renderInfo;           /* 0x24 what is visible from it and what is drawn of it, its ambient light and its fog */
    T3D_REGIONCOLLISIONINFO* collisionInfo; /* 0x28 or type 0 for a sky region */
    T3D_REGIONDYNAMICINFO* dynamicInfo;     /* 0x2C */
    void* userData;                         /* 0x30 */
    ActiveAI* activeAI;                     /* 0x34 its place among the active AIs */
} T3D_REGION;

typedef struct T3D_LOCATION {               /* where someone is and which way he looks; angles are 512 to the circle. The name is the
                                               Mac and PPC clients' (r3dCreateActorEx takes it) */
    T3D_XYZ position;                       /* 0x00 */
    float heading;                          /* 0x0C */
    float pitch;                            /* 0x10 */
    float roll;                             /* 0x14 */
    unsigned int regionNumber;              /* 0x18 the region he is in */
} T3D_LOCATION;

typedef struct LevelOfDetail {              /* one level of detail of an action (_t3dGetSpriteIndexForActor 0x1005eaa0); our name */
    float startDistance;                    /* 0x00 squared; an actor drawn at this level keeps it at or past here */
    float endDistance;                      /* 0x04 squared; up to here the level is used (t3dGetActorEndDistance) */
    unsigned int spriteIndex;               /* 0x08 into the actor's sprites */
} LevelOfDetail;

typedef struct ActorAction {                /* an action's levels of detail; our name, after currentAction's */
    unsigned int numLevelsOfDetail;         /* 0x00 */
    LevelOfDetail* levelsOfDetail;          /* 0x04 */
} ActorAction;

typedef struct T3D_tagACTORDEFINITION {     /* the name is the Mac and PPC clients' */
    int type;                               /* 0x00 always 0x17 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x04000000: each actor gets its own copy of a hierarchical sprite
                                               (t3dCreateActorEx) */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int numActions;                /* 0x14 */
    ActorAction* actions;                   /* 0x18 */
    unsigned int numSprites;                /* 0x1C all actions together */
    AICallback callback;                    /* 0x20 */
    void* userData;                         /* 0x24 */
    struct T3D_tagACTORINSTANCE* defaultInstance;   /* 0x28 the actor that stands for the definition; a new actor starts as a copy */
} T3D_ACTORDEFINITION;

typedef struct T3D_tagACTORINSTANCE {       /* the name is the Mac and PPC clients' */
    int type;                               /* 0x00 always 0x18 */
    int number;                             /* 0x04 its place in the world's list, or -1; the regions it touches know it by this */
    char* tag;                              /* 0x08 with the visibility library in use, its entry there instead (t3dDPVSAddActor 0x1007f650) */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x08000000: it moved, so scaledAmbient is to be found again, 0x10000000: goes
                                               by its sprite's bounding box, where that has one, and not only by its sphere
                                               (t3dCreateActorEx's flag), 0x20000000: its matrices are to be made again, 0x40000000: not
                                               drawn, 0x80000000: it touches only the region it is in
                                               (_t3dUpdateTouchedRegionsForSphere 0x100087d0) */
    T3D_LOCATION location;                  /* 0x10 */
    Volume* collisionVolume;                /* 0x2C */
    Volume* renderVolume;                   /* 0x30 */
    float scaleFactor;                      /* 0x34 */
    float boundingRadius;                   /* 0x38 before scaleFactor */
    unsigned int currentAction;             /* 0x3C */
    ActorAction* action;                    /* 0x40 the current action's levels of detail */
    T3D_OBJECT** sprites;                   /* 0x44 one for each level of detail of each action */
    unsigned int numOtherRegions;           /* 0x48 how many other regions it touches */
    unsigned int maxOtherRegions;           /* 0x4C room in otherRegionNumbers */
    unsigned int* otherRegionNumbers;       /* 0x50 */
    struct T3D_POINTLIGHT* pointLight;      /* 0x54 */
    int field_58;                           /* 0x58 set to 0, never read; the same in the Mac and PPC clients, as field_D4, E4 and E8 */
    ActiveAI* activeAI;                     /* 0x5C its place among the active AIs */
    void* userData;                         /* 0x60 */
    T3D_ACTORDEFINITION* definition;        /* 0x64 */
    float axes[3][3];                       /* 0x68 set by _t3dComputeObjectToWorldCoefficients 0x10047820 */
    float objectToWorld[3][3];              /* 0x8C axes times the scale, set by the same */
    float worldToObject[3][3];              /* 0xB0 objectToWorld's inverse, set by the same */
    float field_D4[3];                      /* 0xD4 set to 1.0e30, never read */
    unsigned int drawnLevelOfDetail;        /* 0xE0 0x80000000 is a flag (_t3dGetSpriteIndexForActor) */
    unsigned int field_E4;                  /* 0xE4 set to -1, never read */
    float field_E8[3];                      /* 0xE8 set to 1.0e30, the first also when its axes are worked out; never read */
    int lastRenderNumber;                   /* 0xF4 the last rendering that drew it, or the last s3dGetWorldVisibleActorList 0x10028780 that came by;
                                               both count in renderNumber */
    int lastCollisionSearch;                /* 0xF8 the last collision search that came by (unCollisionKey counts them) */
    T3D_OBJECT* dmrgbTrack;                 /* 0xFC */
    unsigned int numRefObjects;             /* 0x100 how many objects are in its reference set (t3dAddObjectToActorRefSet) */
    unsigned int maxRefObjects;             /* 0x104 room in refObjects */
    void** refObjects;                      /* 0x108 */
    unsigned int surfacePitchType;          /* 0x10C 0 to 3 */
    float scaledAmbient;                    /* 0x110 its ambient light, 0 to 1 (s3dGetActorScaledAmbient 0x1004ac80) */
} T3D_ACTORINSTANCE;

typedef struct WorldLight {                 /* what a point light and a directional light have in the same place (Lightapi.h); our name */
    int type;                               /* 0x00 0x1e: a point light, 0x1f: a directional one */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C as in T3D_POINTLIGHT */
    struct T3D_tagLIGHTINSTANCE* light;     /* 0x10 a point light's; in a directional light this is how many use it */
    T3D_XYZ position;                       /* 0x14 a point light's; in a directional light its light and the first two parts of its normal */
    float radiusOfInfluence;                /* 0x20 a point light's; in a directional light the last part of its normal */
    unsigned int numRegions;                /* 0x24 */
    unsigned int maxRegions;                /* 0x28 room in regionNumbers */
    unsigned int* regionNumbers;            /* 0x2C the regions it shines in; the order: see T3D_POINTLIGHT */
} WorldLight;

/* Unpacks a list of visible regions that is packed as runs in 2 bytes (RegionRenderInfo's listFormat is 1): the numbers go to memory,
   without the region that location is in. Returns the end of the numbers. Three functions have this code in them (0x10026970,
   0x100270f0, 0x10027610); the name is ours. */
static __inline unsigned short* unpackVisibleRegions(unsigned short* packed, unsigned short* end, T3D_LOCATION* location, unsigned short* memory)
{
    unsigned short *out;
    unsigned short run, seen, next;

    next = 0;
    for (out = memory; packed < end; packed++) {
        run = *packed & 0x3fff;
        switch (*packed & 0xc000) {
        case 0x4000:                        /* some regions that aren't visible (7 bits), then some that are (7 bits) */
            next += run >> 7;
            run &= 0x7f;
            for (; run > 0; run--) {
                if (next != location->regionNumber)
                    *out++ = next;
                next++;
            }
            break;
        case 0x8000:                        /* some that are, then some that aren't */
            seen = run >> 7;
            run &= 0x7f;
            for (; seen > 0; seen--) {
                if (next != location->regionNumber)
                    *out++ = next;
                next++;
            }
        case 0:                             /* only some that aren't */
            next += run;
            break;
        case 0xc000:                        /* only some that are */
            for (; run > 0; run--) {
                if (next != location->regionNumber)
                    *out++ = next;
                next++;
            }
            break;
        }
    }
    return out;
}

#define WORLD_REGION(world, number) (((T3D_REGION**)(world)->regionList)[number])

int __cdecl t3dClearReferenceList(ReferenceList* list);                                        /* 0x1001f040 */
int __cdecl t3dAddReferenceToList(void* reference, ReferenceList* list);                       /* 0x1001f050 */
int __cdecl t3dFindReferenceInSortedList(void* reference, ReferenceList* list, int* position); /* 0x1001f0b0 */
int __cdecl t3dInsertReferenceIntoList(void* reference, ReferenceList* list, unsigned int position); /* 0x1001f100 */
int __cdecl t3dRemoveElementFromReferenceList(unsigned int position, ReferenceList* list);     /* 0x1001f1a0 */
int __cdecl t3dFreeReferenceList(ReferenceList* list);                                         /* 0x1001f1f0 */
T3D_REGION* __cdecl t3dGetRegionFromWorldAndXYZ(T3D_WORLD* world, T3D_XYZ* location);          /* 0x1001f3a0 */
int __cdecl t3dSendMessageToActor(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, T3D_DATATYPE* message);  /* 0x1000cf20 */

#endif
