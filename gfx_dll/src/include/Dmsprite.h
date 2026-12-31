/* Dmsprite.h -- the DM sprites (meshes whose points can move): their definitions (made by s3dDefineDMSprite, or by
   s3dDefineDMSprite2 in one piece of memory), the sprites made from them, the DM tracks that move their points and the DM RGB tracks
   that change their colors, and the detail steps that take faces away at a distance. "Dmsprite" is a hint from the Mac client's
   file list (SRC/database/Dmsprite.c); nothing in this DLL names the file. The meanings come from the exported functions that use a
   field. The bits of `flags` that all objects have in common: T3D_OBJECT in Object.h. */
#ifndef DMSPRITE_H
#define DMSPRITE_H

#include <string.h>
#include <windows.h>
#include "Object.h"
#include "Volume.h"
#include "T3drgb.h"

typedef struct S3D_DMFACE {                 /* a face of a definition made by s3dDefineDMSprite; 0x10 bytes. The name is the PPC client's, whose
                                               copy operator for it copies these fields */
    int type;                               /* 0x00 always 0x4b (_t3dParseTokenStream) */
    unsigned int material;                  /* 0x04 its material, in the sprite's palette (s3dCollideRayWithDMSprite 0x10006350) */
    unsigned short flags;                   /* 0x08 1: left out at this detail, 2 / 4 / 8: it faces z / x / y most
                                               (s3dComputeDMSpriteDefPlanarEquations), 0x10: PASSABLE in the world file; with 0x01
                                               or 0x10 a ray only hits it if it asks to */
    unsigned short vertices[3];             /* 0x0A */
} S3D_DMFACE;

typedef struct S3D_DMSPRITEOP {             /* one step of the detail list, a "mesh op" of the world file (NUMMESHOPS); 0xC bytes. The name is the
                                               PPC client's, whose copy operator for it copies as many bytes */
    int type;                               /* 0x00 1: a corner moves to another point, 2: a face goes, 3: a point goes, 4: a distance (in the
                                               world file MESHOP_SW, MESHOP_FA, MESHOP_VA, MESHOP_EL) */
    union { int index; float distance; } operand;   /* 0x04 the face or point; for 4 the distance */
    unsigned short corner;                  /* 0x08 which corner */
    unsigned short vertex;                  /* 0x0A the point it moves to; once done, the one it had */
} S3D_DMSPRITEOP;

typedef struct DMMaterialGroup {            /* faces or points in a row with one material, of a definition made by s3dDefineDMSprite; our name */
    unsigned short first;                   /* 0x00 the first face or point */
    unsigned short count;                   /* 0x02 */
    unsigned short material;                /* 0x04 */
} DMMaterialGroup;

typedef struct DMVertexMaterialGroup {      /* a point material group of a definition made by s3dDefineDMSprite; 8 bytes; our name */
    DMMaterialGroup group;                  /* 0x00 */
    unsigned short field_06;                /* 0x06 set to 0; nothing reads it, nor does the PPC client's s3dVertexMaterialGroupCompare */
} DMVertexMaterialGroup;

typedef struct S3D_PLANE {                  /* the plane of a face; the name is the Mac and PPC clients' (s3dPointInDMFace). The same fields as in
                                               Geom.h's T3D_PLANAREQUATION, the plane of a 3D sprite's polygon */
    T3D_XYZ normal;                         /* 0x00 */
    float distance;                         /* 0x0C minus the product of the normal and a point of the plane */
} S3D_PLANE;

typedef struct DMSkinRun {                  /* a run of points that follow one part; 4 bytes. The name is ours */
    unsigned short count;                   /* 0x00 how many points */
    unsigned short dag;                     /* 0x02 the DAG they follow */
} DMSkinRun;

typedef struct DMSpriteData {               /* what s3dDefineDMSprite makes; the name is ours */
    unsigned int numVertices;               /* 0x00 */
    T3D_XYZ* vertices;                      /* 0x04 */
    unsigned int numUVs;                    /* 0x08 */
    struct T3D_UV* uvs;                     /* 0x0C 8 bytes each */
    unsigned int numVertexNormals;          /* 0x10 */
    T3D_XYZ* vertexNormals;                 /* 0x14 */
    unsigned int numRGBColors;              /* 0x18 */
    unsigned int* rgbColors;                /* 0x1C */
    unsigned int numFaces;                  /* 0x20 */
    S3D_DMFACE* faces;                      /* 0x24 */
    void* faceMemory;                       /* 0x28 the faces' memory as allocated; faces points into it, to a multiple of 32 */
    S3D_PLANE* planes;                      /* 0x2C one for each face */
    float boundingRadius;                   /* 0x30 */
    Volume* collisionVolume;                /* 0x34 */
    T3D_XYZ centerOffset;                   /* 0x38 how far its middle is from the place of its actor */
    unsigned int numSkinRuns;               /* 0x44 */
    DMSkinRun* skinRuns;                    /* 0x48 */
    unsigned int numFaceMaterialGroups;     /* 0x4C */
    DMMaterialGroup* faceMaterialGroups;    /* 0x50 by material */
    unsigned int numVertexMaterialGroups;   /* 0x54 */
    DMVertexMaterialGroup* vertexMaterialGroups;    /* 0x58 by material */
    unsigned int numMeshOps;                /* 0x5C */
    S3D_DMSPRITEOP* meshOps;                /* 0x60 */
    unsigned int currentMeshOp;             /* 0x64 the step it is at (s3dAdjustDMSpriteMeshDetail) */
    T3D_XYZ lightOffset;                    /* 0x68 a light bound to the sprite stands at it plus the center offset (t3dUpdateBoundPointLight,
                                               the only one that reads it) */
    struct S3D_MATERIALPALETTE* materialPalette;/* 0x74 */
    struct DMTrack* dmTrack;                /* 0x78 */
    struct DMRGBTrack* dmRGBTrack;          /* 0x7C */
    unsigned char* vertexUsed;              /* 0x80 for each point: 1 in use */
    T3D_XYZ boundingBoxMin;                 /* 0x84 */
    T3D_XYZ boundingBoxMax;                 /* 0x90 */
    int vertexCacheStamp;                   /* 0x9C the number the caller of s3dUpdateDMSpriteVertexCacheWith4x3 gave; nothing in the DLL reads it */
    int field_A0;                           /* 0xA0 set to 0; nothing reads it, in the Mac and PPC clients either */
    T3D_XYZ* vertexCache;                   /* 0xA4 one for each point, or 0: the points as s3dUpdateDMSpriteVertexCacheWith4x3 0x10015730 or
                                               s3dUpdateDMSkinSpriteVertexCache 0x10015860 moved them */
} DMSpriteData;

typedef struct S3D_PVERTEX2 {               /* a point of a definition made by s3dDefineDMSprite2; 0x20 bytes. The name is the Mac and PPC
                                               clients' (s3dCulledPTransform4x3_C, s3dPTransformDMSpriteToD3DScreenSpaceText1_C) */
    T3D_XYZ position;                       /* 0x00 */
    float u, v;                             /* 0x0C 0x10 */
    unsigned short normal;                  /* 0x14 5 bits each of x, y and z */
    char pad_16[0x18 - 0x16];               /* 0x16 nothing in the DLL uses it */
    unsigned char red, green, blue, alpha;  /* 0x18 0x19 0x1A 0x1B */
    char pad_1C[0x20 - 0x1C];               /* 0x1C the same; with it a point is 32 bytes long */
} S3D_PVERTEX2;

typedef struct S3D_DMFACE2 {                /* 8 bytes; the name is the PPC client's, whose copy operator for it copies these fields */
    unsigned short flags;                   /* 0x00 as in S3D_DMFACE */
    unsigned short vertices[3];             /* 0x02 */
} S3D_DMFACE2;

#pragma pack(push, 2)
typedef struct PackedDMSpriteOp {           /* S3D_DMSPRITEOP in half the room; 6 bytes. The name is ours */
    union {
        float distance;                     /* for 4 */
        struct { unsigned short index, vertex; } s;     /* the face or point; the point it moves to */
    } operand;                              /* 0x00 */
    unsigned char corner;                   /* 0x04 */
    unsigned char type;                     /* 0x05 1..4, as in S3D_DMSPRITEOP */
} PackedDMSpriteOp;
#pragma pack(pop)

typedef struct DMMaterialRun {              /* a run of faces or points with one material; 4 bytes. The name is ours */
    unsigned short count;                   /* 0x00 how many faces or points */
    unsigned short material;                /* 0x02 */
} DMMaterialRun;

typedef struct DMSpriteData2 {              /* what s3dDefineDMSprite2 makes; the name is ours */
    unsigned short numVertices;             /* 0x00 */
    unsigned short numUVs;                  /* 0x02 */
    unsigned short numVertexNormals;        /* 0x04 */
    unsigned short numRGBColors;            /* 0x06 */
    unsigned short numFaces;                /* 0x08 */
    unsigned short numSkinRuns;             /* 0x0A */
    unsigned short numFaceMaterialGroups;   /* 0x0C */
    unsigned short numVertexMaterialGroups; /* 0x0E */
    unsigned short numMeshOps;              /* 0x10 */
    unsigned short scale;                   /* 0x12 the scale of the points as given: _t3dgGlobals.pointScale[scale] */
    S3D_PVERTEX2* vertices;                 /* 0x14 */
    S3D_DMFACE2* faces;                     /* 0x18 */
    DMSkinRun* skinRuns;                    /* 0x1C */
    DMMaterialRun* faceMaterialGroups;      /* 0x20 */
    DMMaterialRun* vertexMaterialGroups;    /* 0x24 */
    PackedDMSpriteOp* meshOps;              /* 0x28 */
    T3D_XYZ centerOffset;                   /* 0x2C how far its middle is from the place of its actor */
    int currentMeshOp;                      /* 0x38 the step it is at (s3dAdjustDMSpriteMeshDetail2) */
    T3D_XYZ lightOffset;                    /* 0x3C as in DMSpriteData */
    struct S3D_MATERIALPALETTE* materialPalette;/* 0x48 */
    struct DMTrack* dmTrack;                /* 0x4C */
    struct DMRGBTrack* dmRGBTrack;          /* 0x50 */
    Volume* collisionVolume;                /* 0x54 */
    float boundingRadius;                   /* 0x58 */
    T3D_XYZ boundingBoxMin;                 /* 0x5C */
    T3D_XYZ boundingBoxMax;                 /* 0x68 */
    S3D_PLANE* planes;                      /* 0x74 one for each face; 0 for a skin */
    unsigned char* vertexUsed;              /* 0x78 for each point: 1 in use */
    unsigned char* faceDrawn;               /* 0x7C for each face: 1 drawn */
} DMSpriteData2;

typedef struct S3D_DMSPRITEDEFINITION {     /* the name is the Mac and PPC clients' */
    int type;                               /* 0x00 always 0x47 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x20: the memory is the caller's, 0x200000: the colors have an
                                               alpha (RGBA in the world file), 0x400000: it has a bounding box, 0x800000: a lightOffset was
                                               given */
    int shareCount;                         /* 0x10 how many use it */
    DMSpriteData* data;                     /* 0x14 0: made by s3dDefineDMSprite2 */
    DMSpriteData2* data2;                   /* 0x18 0: made by s3dDefineDMSprite */
} S3D_DMSPRITEDEFINITION;

typedef struct S3D_DMTRACKTIMING {          /* how far a DM track has been played. The name is the PPC client's: its
                                               _s3dUpdateDMTrackTimingInfo is our _s3dUpdateDMTrackTimingInfo, field by field */
    int startFrame;                         /* 0x00 */
    int currentFrame;                       /* 0x04 */
    unsigned int startTime;                 /* 0x08 when it began */
    int numCycles;                          /* 0x0C cycles done */
    int numCyclesToPlay;                    /* 0x10 0 or less: no end */
    float playSpeed;                        /* 0x14 */
    int donePlaying;                        /* 0x18 */
    unsigned int updateInterval;            /* 0x1C how long a frame lasts, in milliseconds */
} S3D_DMTRACKTIMING;

typedef struct DMTrackData {                /* what s3dDefineDMTrack makes; the name is ours */
    unsigned int numDeformationsPerFrame;   /* 0x00 how many points a frame moves */
    unsigned int numFrames;                 /* 0x04 */
    T3D_XYZ** frames;                       /* 0x08 */
    int startFrame;                         /* 0x0C */
    unsigned int updateInterval;            /* 0x10 how long a frame lasts, in milliseconds */
} DMTrackData;

typedef struct DMTrackData2 {               /* what s3dDefineDMTrack2 makes; the name is ours */
    unsigned short numDeformationsPerFrame; /* 0x00 how many points a frame moves */
    unsigned short numFrames;               /* 0x02 */
    unsigned short startFrame;              /* 0x04 */
    unsigned short scale;                   /* 0x06 the scale of the points as given, as in DMSpriteData2. Nothing in the DLL reads it: it takes the
                                               mesh's own, and in all 211 such tracks of the game's files the two are the same */
    unsigned int updateInterval;            /* 0x08 how long a frame lasts, in milliseconds */
    short* frames;                          /* 0x0C 3 numbers a point */
} DMTrackData2;

typedef struct DMTrackDefinition {          /* the name is ours, after s3dIsDMTrackDefinitionValid */
    int type;                               /* 0x00 always 0x49 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    DMTrackData* data;                      /* 0x14 0: made by s3dDefineDMTrack2 */
    DMTrackData2* data2;                    /* 0x18 */
} DMTrackDefinition;

typedef struct DMTrack {                    /* 0x38 bytes; the name is ours, after s3dCreateDMTrack */
    int type;                               /* 0x00 always 0x4a */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 8: not played */
    int shareCount;                         /* 0x10 how many use it */
    S3D_DMTRACKTIMING timing;               /* 0x14 */
    DMTrackDefinition* definition;          /* 0x34 */
} DMTrack;

typedef struct DMRGBTrackDefinition {       /* 0x28 bytes; the name is ours, after s3dIsDMRGBTrackDefinitionValid */
    int type;                               /* 0x00 always 0x4e */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x800000: the colors have an alpha */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int numDeformationsPerFrame;   /* 0x14 how many colors a frame has */
    unsigned int numFrames;                 /* 0x18 */
    unsigned int** frames;                  /* 0x1C */
    int startFrame;                         /* 0x20 */
    unsigned int updateInterval;            /* 0x24 how long a frame lasts, in milliseconds */
} DMRGBTrackDefinition;

typedef struct DMRGBTrack {                 /* 0x38 bytes; the name is ours, after s3dCreateDMRGBTrack */
    int type;                               /* 0x00 always 0x4f */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 8: not played */
    int shareCount;                         /* 0x10 how many use it */
    S3D_DMTRACKTIMING timing;               /* 0x14 */
    DMRGBTrackDefinition* definition;       /* 0x34 */
} DMRGBTrack;

typedef struct S3D_DMSPRITEINSTANCE {       /* 0x38 bytes; the name is the Mac and PPC clients' */
    int type;                               /* 0x00 always 0x48 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    T3D_XYZ centerOffset;                   /* 0x14 how far its middle is from the place of its actor */
    struct S3D_MATERIALPALETTE* materialPalette;/* 0x20 */
    DMTrack* dmTrack;                       /* 0x24 */
    DMRGBTrack* dmRGBTrack;                 /* 0x28 */
    Volume* collisionVolume;                /* 0x2C */
    T3D_RGB constantAmbient;                /* 0x30 */
    S3D_DMSPRITEDEFINITION* definition;     /* 0x34 */
} S3D_DMSPRITEINSTANCE;

void* __cdecl t3dAllocateMemory(unsigned int size);                                     /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                               /* 0x100813a0 */
int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object);               /* 0x10011f70 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);       /* 0x10012860 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                       /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                  /* 0x1001bc40 */
int __cdecl s3dDestroyMaterialPalette(T3D_WORLD* world, struct S3D_MATERIALPALETTE* palette);  /* 0x1001d200 */
int __cdecl t3dGetObjectNumShares(void* object);                                        /* 0x1001da10 */
Volume* __cdecl t3dDuplicateVolume(T3D_WORLD* world, Volume* volume);   /* 0x10024ef0 */
int __cdecl t3dDestroyVolume(T3D_WORLD* world, Volume* volume);           /* 0x10025070 */
void __cdecl _s3dUpdateDMTrackTimingInfo(S3D_DMTRACKTIMING* timing, unsigned int frames, unsigned int now); /* 0x10015660 */
unsigned int __cdecl s3dCalcDMSpriteDef2AllocSize(const char* tag, unsigned short vertices, unsigned short uvs, unsigned short normals,
                                                  unsigned short colors, unsigned short faces, unsigned short runs,
                                                  unsigned short faceGroups, unsigned short pointGroups, unsigned short steps, int track);   /* 0x100133a0 */
int __cdecl s3dFaceMaterialGroupCompare(const void* first, const void* second);         /* 0x10013ae0 */
int __cdecl s3dCreateDMSpriteVertexActiveArray(S3D_DMSPRITEDEFINITION* definition); /* 0x10013e90 */
int __cdecl s3dComputeDMSpriteDefPlanarEquations(S3D_DMSPRITEDEFINITION* definition, int axes); /* 0x10013f90 */
int __cdecl s3dComputeDMSpriteDefBoundingBox(S3D_DMSPRITEDEFINITION* definition); /* 0x100143a0 */


#endif
