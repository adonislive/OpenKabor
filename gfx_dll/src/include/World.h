/* World.h -- the world: what most of the t3d functions get as their first argument. The struct's name is the Mac and PPC clients'
   (T3D_tagWORLD); the counts' names are those of the exports that return them (t3dGetWorldNumRegions ...). */
#ifndef WORLD_H
#define WORLD_H

#include "T3dxyz.h"

typedef struct WorldNode {              /* a node of the world's BSP tree; our name, after the parser's word (NUMWORLDNODES). 0x1002e980 */
    float normal[3];                    /* 0x00 the plane that cuts the space in two */
    float distance;                     /* 0x0C minus the product of the normal and a point of the plane: a place is in front of it when
                                           normal * place + distance >= 0 */
    struct WorldNode* front;            /* 0x10 */
    struct WorldNode* back;             /* 0x14 */
    int regionNumber;                   /* 0x18 the region's number + 1; 0: not a leaf. In a region's own nodes (RegionRenderInfo in Zoneapi.h)
                                           a leaf has a VisibleList* here instead */
    int pad_1C;                         /* 0x1C nothing uses it; it makes a node 32 bytes long */
} WorldNode;

typedef struct ClipSegment {            /* a line that a node of the BSP tree cut in two: what is still to do; our name
                                           (s3dReallocateClipSegmentStack 0x10008440) */
    WorldNode* node;                    /* 0x00 */
    int side;                           /* 0x04 1: in front of the node first, 3: behind it first; 4 and 2: the same, now on the other side */
    T3D_XYZ end;                        /* 0x08 the far end of the line; with side 4 and 2 its near end, for the way back up */
    float endFraction;                  /* 0x14 how far along the ray that end is (s3dCollideRaySegmentWithWorldEx 0x10005460) */
} ClipSegment;

typedef struct T3D_tagWORLD T3D_WORLD;  /* 0x1002ac00 */

typedef int T3D_DATATYPE;               /* the number of a type of object, or of a message: Object.h has them all. The name is the Mac and PPC
                                           clients'; theirs is an enum, but their symbols don't give the names of its values */

/* message points to the message's number, 0x3d to 0x43; what else belongs to the message stands behind it. 0x1000e860 */
typedef int (__cdecl *AICallback)(T3D_DATATYPE* message, T3D_WORLD* world, void* object);

typedef struct _T3D_OBJECT T3D_OBJECT;  /* what every object starts with, Object.h; the name is the Mac and PPC clients' */

typedef struct ActiveAI {               /* an actor, a region, the world or a zone whose AI is called at intervals; our name
                                           (t3dCreateActiveAIList 0x1000afb0) */
    struct ActiveAI* previous;          /* 0x00 */
    struct ActiveAI* next;              /* 0x04 */
    T3D_OBJECT* object;                 /* 0x08 whose AI it is: type 0x18, 0x19, 0x3a or 0x44; only an actor's (0x18) and the world's (0x3a) is ever
                                           called (t3dExecuteWorldActiveAIs 0x10025c90) */
    unsigned int updateInterval;        /* 0x0C time between two calls, in milliseconds */
    unsigned int nextUpdateTime;        /* 0x10 when the next one is due */
} ActiveAI;

typedef struct ReferenceList {          /* our name (t3dInitReferenceList 0x1001eff0) */
    int type;                           /* 0x00 always 0x3c */
    unsigned int numReferences;         /* 0x04 */
    unsigned int maxReferences;         /* 0x08 room in references */
    void** references;                  /* 0x0C */
} ReferenceList;

/* The world has a list for each type of object it can hold (_t3dCreateList 0x1001ae50): how many objects, room in the list,
   the first free place and the list itself; a free place holds the number of the next free one. The lists of types 0x02, 0x04, 0x06,
   0x08, 0x0a, 0x0c, 0x12, 0x14, 0x16, 0x18 and 0x1d also hold the object that stands for each definition, its defaultInstance
   (t3dGetWorldObjectList 0x10026030 leaves these out). */
struct T3D_tagWORLD {
    int type;                               /* 0x000 always 0x3a */
    char* tag;                              /* 0x004 */
    unsigned int time;                      /* 0x008 the time now, in milliseconds (t3dSetWorldTime 0x10025d40) */
    WorldNode* nodes;                       /* 0x00C the BSP tree, on a 32-byte boundary */
    int nodesOffset;                        /* 0x010 how far nodes is from the start of its memory */
    void* userData;                         /* 0x014 the file's type 2 fragment, or what t3dSetWorldUserData got */
    unsigned int numRegions, maxRegions, firstFreeRegion; void** regionList;                /* 0x018 type 0x19 */
    AICallback callback;                    /* 0x028 */
    ActiveAI* activeAI;                     /* 0x02C its place among the active AIs */
    void* dictionary;                       /* 0x030 the dictionary of tags */
    int keepTexturePalettes;                /* 0x034 the game sets it to 1 (t3dSetWorldKeepTexturePalettes 0x10018d90); nothing in the DLL reads it */
    unsigned int maxNodeStack;              /* 0x038 room in nodeStack */
    WorldNode** nodeStack;                  /* 0x03C the BSP tree's nodes that are still to do on the way down (Sphrupdt.h), 0x20 bytes at first */
    void* owner;                            /* 0x040 what t3dCreateWorld got; nothing reads it */
    int unused_044;                         /* 0x044 only ever set to 0 */
    char* defaultPaletteFileName;           /* 0x048 the file's type 1 fragment */
    int unused_04C;                         /* 0x04C only ever set to 0 */
    unsigned int numSphereListDefinitions, maxSphereListDefinitions, firstFreeSphereListDefinition; void** sphereListDefinitionList;     /* 0x050 type 0x03 */
    unsigned int numPolyhedronDefinitions, maxPolyhedronDefinitions, firstFreePolyhedronDefinition; void** polyhedronDefinitionList;     /* 0x060 type 0x01 */
    unsigned int numSimpleSpriteDefinitions, maxSimpleSpriteDefinitions, firstFreeSimpleSpriteDefinition; /* 0x070 */
    void** simpleSpriteDefinitionList;      /* 0x070 type 0x05 */
    unsigned int numBlitSpriteDefinitions, maxBlitSpriteDefinitions, firstFreeBlitSpriteDefinition; void** blitSpriteDefinitionList;     /* 0x080 type 0x07 */
    unsigned int num2DSpriteDefinitions, max2DSpriteDefinitions, firstFree2DSpriteDefinition; void** sprite2DDefinitionList;             /* 0x090 type 0x09 */
    unsigned int num3DSpriteDefinitions, max3DSpriteDefinitions, firstFree3DSpriteDefinition; void** sprite3DDefinitionList;             /* 0x0A0 type 0x0b */
    unsigned int numCompositeSpriteDefinitions, maxCompositeSpriteDefinitions, firstFreeCompositeSpriteDefinition; /* 0x0B0 */
    void** compositeSpriteDefinitionList;   /* 0x0B0 type 0x11 */
    unsigned int numHierarchicalSpriteDefinitions, maxHierarchicalSpriteDefinitions, firstFreeHierarchicalSpriteDefinition; /* 0x0C0 */
    void** hierarchicalSpriteDefinitionList;/* 0x0C0 type 0x13 */
    unsigned int numActorDefinitions, maxActorDefinitions, firstFreeActorDefinition; void** actorDefinitionList;                         /* 0x0D0 type 0x17 */
    unsigned int numParticleCloudDefinitions, maxParticleCloudDefinitions, firstFreeParticleCloudDefinition; /* 0x0E0 */
    void** particleCloudDefinitionList;     /* 0x0E0 type 0x4c */
    unsigned int numSphereListInstances, maxSphereListInstances, firstFreeSphereListInstance; void** sphereListInstanceList;             /* 0x0F0 type 0x04 */
    unsigned int numPolyhedronInstances, maxPolyhedronInstances, firstFreePolyhedronInstance; void** polyhedronInstanceList;             /* 0x100 type 0x02 */
    unsigned int numSimpleSpriteInstances, maxSimpleSpriteInstances, firstFreeSimpleSpriteInstance; void** simpleSpriteInstanceList;     /* 0x110 type 0x06 */
    unsigned int numBlitSpriteInstances, maxBlitSpriteInstances, firstFreeBlitSpriteInstance; void** blitSpriteInstanceList;             /* 0x120 type 0x08 */
    unsigned int num2DSpriteInstances, max2DSpriteInstances, firstFree2DSpriteInstance; void** sprite2DInstanceList;                     /* 0x130 type 0x0a */
    unsigned int num3DSpriteInstances, max3DSpriteInstances, firstFree3DSpriteInstance; void** sprite3DInstanceList;                     /* 0x140 type 0x0c */
    unsigned int numCompositeSpriteInstances, maxCompositeSpriteInstances, firstFreeCompositeSpriteInstance; /* 0x150 */
    void** compositeSpriteInstanceList;     /* 0x150 type 0x12 */
    unsigned int numHierarchicalSpriteInstances, maxHierarchicalSpriteInstances, firstFreeHierarchicalSpriteInstance; /* 0x160 */
    void** hierarchicalSpriteInstanceList;  /* 0x160 type 0x14 */
    unsigned int numActorInstances, maxActorInstances, firstFreeActorInstance; void** actorInstanceList;     /* 0x170 type 0x18 */
    unsigned int numAIs, maxAIs, firstFreeAI; void** aiList;                                                 /* 0x180 type 0x1a */
    unsigned int numBMInfos, maxBMInfos, firstFreeBMInfo; void** bmInfoList;                                 /* 0x190 bitmaps, type 0x1b */
    unsigned int numLightDefinitions, maxLightDefinitions, firstFreeLightDefinition; void** lightDefinitionList;     /* 0x1A0 type 0x1c */
    unsigned int numLightInstances, maxLightInstances, firstFreeLightInstance; void** lightInstanceList;     /* 0x1B0 type 0x1d */
    unsigned int numPointLights, maxPointLights, firstFreePointLight; void** pointLightList;                 /* 0x1C0 type 0x1e */
    unsigned int numDirectionalLights, maxDirectionalLights, firstFreeDirectionalLight; void** directionalLightList; /* 0x1D0 type 0x1f */
    char pad_1E0[0x210 - 0x1E0];            /* 0x1E0 the room of three more lists; nothing uses it, nor does the Mac client */
    unsigned int numTrackDefinitions, maxTrackDefinitions, firstFreeTrackDefinition; void** trackDefinitionList;     /* 0x210 type 0x15 */
    unsigned int numTrackInstances, maxTrackInstances, firstFreeTrackInstance; void** trackInstanceList;     /* 0x220 type 0x16 */
    unsigned int numParticleCloudInstances, maxParticleCloudInstances, firstFreeParticleCloudInstance; void** particleCloudInstanceList; /* 0x230 type 0x4d */
    unsigned int numZones, maxZones, firstFreeZone; void** zoneList;                                         /* 0x240 type 0x44 */
    unsigned int numMaterials, maxMaterials, firstFreeMaterial; void** materialList;                         /* 0x250 type 0x45 */
    unsigned int numMaterialPalettes, maxMaterialPalettes, firstFreeMaterialPalette; void** materialPaletteList;     /* 0x260 type 0x46 */
    unsigned int numDMSpriteDefinitions, maxDMSpriteDefinitions, firstFreeDMSpriteDefinition; void** dmSpriteDefinitionList; /* 0x270 type 0x47 */
    unsigned int numDMSpriteInstances, maxDMSpriteInstances, firstFreeDMSpriteInstance; void** dmSpriteInstanceList; /* 0x280 type 0x48 */
    unsigned int numDMTrackDefinitions, maxDMTrackDefinitions, firstFreeDMTrackDefinition; void** dmTrackDefinitionList;     /* 0x290 type 0x49 */
    unsigned int numDMTrackInstances, maxDMTrackInstances, firstFreeDMTrackInstance; void** dmTrackInstanceList;     /* 0x2A0 type 0x4a */
    unsigned int numDMRGBTrackDefinitions, maxDMRGBTrackDefinitions, firstFreeDMRGBTrackDefinition; void** dmRGBTrackDefinitionList; /* 0x2B0 type 0x4e */
    unsigned int numDMRGBTrackInstances, maxDMRGBTrackInstances, firstFreeDMRGBTrackInstance; void** dmRGBTrackInstanceList; /* 0x2C0 type 0x4f */
    unsigned int numFontTextures, maxFontTextures, firstFreeFontTexture; void** fontTextureList;             /* 0x2D0 type 0x50 */
    unsigned int numStringSprites, maxStringSprites, firstFreeStringSprite; void** stringSpriteList;         /* 0x2E0 type 0x51 */
    unsigned int numPalettes, maxPalettes, firstFreePalette; void** paletteList;                             /* 0x2F0 type 0x23 */
    unsigned int numType24Objects, maxType24Objects, firstFreeType24Object; /* 0x300 */
    void** type24ObjectList;                /* 0x300 type 0x24; nothing makes one, nor do the clients */
    unsigned int numActiveAIs;              /* 0x310 */
    ActiveAI* firstActiveAI;                /* 0x314 */
    ActiveAI* lastActiveAI;                 /* 0x318 */
    ActiveAI* freeActiveAI;                 /* 0x31C the free ones */
    ActiveAI* nextActiveAI;                 /* 0x320 the next one to call, while they are called */
    ActiveAI* activeAIMemory;               /* 0x324 512 at a time */
    unsigned int numTemporaryTagObjects;    /* 0x328 how many objects with a temporary tag */
    unsigned int maxTemporaryTagObjects;    /* 0x32C room in temporaryTagObjects */
    void** temporaryTagObjects;             /* 0x330 */
    unsigned int maxVisibleRegions;         /* 0x334 room in visibleRegionNumbers */
    unsigned int numVisibleRegions;         /* 0x338 how many regions are visible from region visibleFromRegion */
    unsigned int* visibleRegionNumbers;     /* 0x33C (s3dDecodePVSForRegion 0x100283b0) */
    unsigned int visibleFromRegion;         /* 0x340 the region that visibleRegionNumbers is for, -1 at first */
    ReferenceList zoneReferenceList;        /* 0x344 what the zone functions gather, such as a zone's actors, each once */
    void* regionNumberMemory;               /* 0x354 4 bytes for each region; t3dAddPointLightToZone and
                                               t3dAddDirectionalLightToZone gather region numbers here */
    int maxClipSegments;                    /* 0x358 room in clipSegmentStack */
    ClipSegment* clipSegmentStack;          /* 0x35C */
    unsigned char constantAmbient[4];       /* 0x360 a color: blue, green, red; a world file's fragment of type 0x35. This one and the next are added to
                                           the light on each point of the DM sprites (s3dLightWorldDMSprite2 0x1004c740) */
    unsigned char specialAmbient[4];        /* 0x364 the same order; the game sets it (CDisplay::SetAmbientLight 0x004b234b) */
    unsigned int numAllocationPools, maxAllocationPools, firstFreeAllocationPool; void** allocationPoolList; /* 0x368 type 0x53 */
    struct S3D_ALLOCATIONPOOL* availablePools;             /* 0x378 pools with room left, S3dapool.h */
    struct S3D_ALLOCATIONPOOL* availablePoolsKind1;        /* 0x37C the same, of kind 1 */
    unsigned int flags;                     /* 0x380 1: it is being destroyed */
    void* readBuffer;                       /* 0x384 0xfa000 bytes */
    void* dpvsCommander;                    /* 0x388 a MyCommander */
    void* dpvsCamera;                       /* 0x38C a DPVS::Camera */
    void* dpvsCell;                         /* 0x390 a DPVS::Cell */
};

#endif
