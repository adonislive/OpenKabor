/* Pcloudbase.h -- what all particle clouds have in common, 0x1005c850..0x1005eb7f. "Pcloudbase" is a hint from the Mac client's file list
   (SRC/render/pcloudbase.c); nothing in this DLL names the file. */
#ifndef PCLOUDBASE_H
#define PCLOUDBASE_H

#include "T3dxyz.h"                     /* T3D_XYZ */
#include "T3drgb.h"                     /* T3D_RGB */

typedef struct PCloudDefBase {          /* 0x7C bytes: the part all particle cloud definitions have; our name. A cloud's fields
                                           of the same name start as these (t3dInitPCloudInstBase) */
    int particleType;                   /* 0x00 1 POINT: points, 2 LINE: lines back along the velocity, 3 BLITSPRITE: blit
                                           sprites, 4 SPLASH: level squares, seen from above or below, that grow from nothing to
                                           spawnScale each way (t3dPaintParticleCloud). The words in capitals, here and below, are
                                           those of a text file (rules 201 to 226 of _t3dParseTokenStream 0x100371e0) */
    int flags;                          /* 0x04 the same bits as T3D_PARTICLECLOUDINSTANCE_BASE's */
    unsigned int count;                 /* 0x08 of particles */
    float gravityStrength;              /* 0x0C */
    T3D_XYZ gravity;                    /* 0x10 a direction, or with flag 0x800 a point */
    T3D_XYZ min;                        /* 0x1C the bounds, from the cloud's place */
    T3D_XYZ max;                        /* 0x28 */
    int spawnType;                      /* 0x34 where particles start and which way they go: 0 BOX: in a box, along the normal;
                                           1 SPHERE: on a sphere, outward; 2 RING: on a circle, outward; 3 SPRAY: at one point, in a
                                           cone around the normal; 4 DISK: on a disc, along the normal; 5 RING2: on a circle, along
                                           the normal. When the place follows an object (without flag 0x4000), 2 and 3 turn with it;
                                           with 4 and 5 only the disc or circle turns, not the direction; 0 does not turn at all */
    int duration;                       /* 0x38 how long it makes new particles, in milliseconds; 0: without end */
    T3D_XYZ spawnMin;                   /* 0x3C */
    T3D_XYZ spawnMax;                   /* 0x48 */
    T3D_XYZ spawnNormal;                /* 0x54 */
    float spawnRadius;                  /* 0x60 */
    float spawnAngle;                   /* 0x64 512 to the circle */
    int lifespan;                       /* 0x68 in milliseconds */
    float velocityScale;                /* 0x6C */
    unsigned int spawnRate;             /* 0x70 milliseconds per new particle, 0 for one each update */
    float spawnScale;                   /* 0x74 */
    T3D_RGB color;                      /* 0x78 white (255, 255, 255) if none is given */
} PCloudDefBase;

typedef struct T3D_PARTICLE {           /* 0x44 bytes; the name is the Mac and PPC clients' */
    T3D_XYZ pos;                        /* 0x00 */
    T3D_XYZ vel;                        /* 0x0C */
    unsigned int deathTime;             /* 0x18 */
    int next;                           /* 0x1C the number of the next one in its list (free or live), -1 for none */
    unsigned int birthTime;             /* 0x20 */
    unsigned int frame;                 /* 0x24 counts up to the cloud's frameCount, then starts at 0 again */
    unsigned int nextFrameTime;         /* 0x28 when the next frame is due */
    int brownian;                       /* 0x2C an index into brownian_table */
    int prev;                           /* 0x30 the number of the one before it in the live list, -1 for none */
    T3D_XYZ hitPlace;                   /* 0x34 where it hits something, and goes on in a child cloud when it dies */
    int hitFlags;                       /* 0x40 what ends its way; 0: nothing, it just dies; 1: a face; else the flags of the region it
                                           comes to: 0x80000000 water (then it does not go on in the first child cloud), 0x40000000 lava,
                                           0x20000000 slime */
} T3D_PARTICLE;

typedef struct T3D_INHERITED_XYZ {      /* a place that can follow an object; the name is the Mac and PPC clients' */
    struct _T3D_OBJECT* object;     /* 0x00 an actor (type 0x18) or a part of a hierarchical sprite (0x3b); 0: none */
    T3D_XYZ xyz;                        /* 0x04 */
} T3D_INHERITED_XYZ;

typedef struct PCloudWorld {            /* our name: what a cloud uses of the world it is in */
    struct T3D_tagWORLD* world;         /* 0x00 */
    struct _T3D_tagRENDERCONTEXT* context;  /* 0x04 the render context; passed on to s3dCollideRaySegmentWithWorld with the world */
} PCloudWorld;

/* The bits of a cloud's flags, from the code that asks about them. The words in capitals are those of a text file (rules 201 to 214 of
   _t3dParseTokenStream 0x100371e0); the other bits have no word there:
   1        AUTODESTROY: the cloud goes away by itself once it has stopped and its last particle is gone
   2        COLLIDE: a particle ends where it hits something (t3dComputeLinearParticleCollision)
   4        RESPAWN: a new particle is made for each dead one, unless that went on in a child cloud
   8, 0x10, 0x20    VIEWRELX, VIEWRELY, VIEWRELZ: a new particle's x, y or z is counted from the camera
   0x40     a particle more than 200 from the camera along an axis comes in again on the other side
   0x80     BROWNIAN: the particles tremble (brownian_table) when they are drawn
   0x100    FADE: a particle fades out over its life
   0x200    the cloud is not drawn while its bounds are out of view. With 0x4000 or 0x8000 and an object to hang on it is drawn all the
            same, the DLL's own mistake: it takes the size from max minus max, not max minus min
   0x400    UPDATEBBOX: the bounds are kept around the particles
   0x800    POINTGRAVITY: the gravity goes toward a point; without it, along a direction
   0x1000   gravityStrength is not 0
   0x2000   the definition goes with the cloud when nothing else uses it
   0x4000   OBJECTRELATIVE: the particles' places are counted from the object the cloud hangs on, and turn with it
   0x8000   PARENTOBJECTRELATIVE: the same, counted from the part above, for a cloud on a part of a hierarchical sprite
   0x10000  SPAWNSCALERELATIVE: the particles' size follows the scale of the object the cloud hangs on (with 0x4000 or 0x8000 it
            does so anyway)
   0x20000  HIDEWITHSPAWNOBJECT: the cloud is not drawn while its actor is out of sight
   0x40000  fewer particles far from the camera, and none beyond a distance. The drawing then works out spawnRate, lifespan,
            velocityScale and maxLiveCount from the definition every time, so what was set in the cloud itself does not last */
typedef struct T3D_PARTICLECLOUDINSTANCE_BASE {     /* the part all particle clouds have; the name is the Mac and PPC clients'. Field names from
                                           the exported t3dSetPCloud... functions where one sets the field */
    int flags;                          /* 0x00 the bits listed above */
    int maxLiveCount;                   /* 0x04 the most live particles: the definition's count times the density */
    unsigned int liveCount;             /* 0x08 particles in the live list */
    T3D_PARTICLE* particles;            /* 0x0C */
    float gravityStrength;              /* 0x10 t3dSetPCloudGravity */
    T3D_INHERITED_XYZ gravity;          /* 0x14 a direction, or with flag 0x800 a point, which can follow an object
                                           (t3dBindParticleCloudGravity) */
    T3D_XYZ min;                        /* 0x24 the bounds, kept with flag 0x400 */
    T3D_XYZ max;                        /* 0x30 */
    T3D_INHERITED_XYZ spawn;            /* 0x3C where particles are made, which can follow an object (t3dBindParticleCloudSpawn) */
    T3D_XYZ spawnMin;                   /* 0x4C the box of spawn type 0, from the spawn place */
    T3D_XYZ spawnMax;                   /* 0x58 */
    T3D_XYZ spawnNormal;                /* 0x64 */
    float spawnRadius;                  /* 0x70 of spawn types 1, 2, 4 and 5 */
    float spawnAngle;                   /* 0x74 how wide the cone of spawn type 3 is, 512 to the circle: its sine is how far
                                           a particle goes aside at most for 1 along the normal; at 128 that is 45 degrees, and
                                           above it the cone gets no wider */
    unsigned int lifespan;              /* 0x78 in milliseconds */
    float velocityScale;                /* 0x7C t3dSetPCloudSpawnVelocity */
    unsigned int spawnRate;             /* 0x80 milliseconds per new particle, 0 for one each update */
    T3D_XYZ spawnFrame[3];              /* 0x84 two axes across the spawn normal, and the normal */
    float spawnScale;                   /* 0xA8 the size its particles are drawn at */
    int field_AC;                       /* 0xAC nothing uses it, in the DLL or the Mac and PPC clients */
    unsigned int stopTime;              /* 0xB0 no new particles from this time on, 0 for never */
    T3D_RGB color;                      /* 0xB4 of the sprites and squares; points and lines get the color of the rain */
    unsigned int currentTime;           /* 0xB8 */
    unsigned int lastUpdateTime;        /* 0xBC */
    unsigned int leftoverTime;          /* 0xC0 time left over toward the next new particle */
    T3D_XYZ minusCameraPos;             /* 0xC4 the camera's place with the sign turned (the render context's 0x1AC): added to a particle's
                                           place it gives the place from the camera (flag 0x40), taken from a new one's it makes the
                                           particle start from the camera (flags 8, 0x10, 0x20) */
    unsigned int frameCount;            /* 0xD0 */
    unsigned int frameStep;             /* 0xD4 how long a frame lasts, in milliseconds */
    unsigned int firstFrame;            /* 0xD8 the frame a new particle starts at */
    PCloudWorld* worldInfo;             /* 0xDC Pcloud points it at a record of its own */
    int freeHead;                       /* 0xE0 the first free particle, -1 for none */
    int liveHead;                       /* 0xE4 the first live particle, -1 for none */
    struct T3D_PARTICLECLOUDINSTANCE_BASE* childCloud;  /* 0xE8 a cloud that dead particles go on in */
    struct T3D_PARTICLECLOUDINSTANCE_BASE* childCloud2; /* 0xEC another, for those childCloud does not take */
    PCloudDefBase* definition;          /* 0xF0 */
} T3D_PARTICLECLOUDINSTANCE_BASE;

extern float fLookupBy1024[1024];       /* 0x103cb83c: n / 1024 for n = 0..1023; name as in the Mac symbols */
/* 0x100f6a08: name as in the Mac symbols */
extern int (__cdecl *t3dComputeLinearParticleCollision)(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_PARTICLE* particle);
extern T3D_XYZ brownian_table[32];      /* 0x10a50f60: points on a circle of radius 0.5; name as in the Mac symbols */
extern float fOneOneThousandth;         /* 0x100f6a10: 0.001; name as in the Mac symbols */
/* 0x100f6a04: name as in the Mac symbols */
extern int (__cdecl *t3dEvaluateInheritedXYZ)(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_INHERITED_XYZ* inherited);
extern int (__cdecl *t3dUpdateSpawnMatrix)(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, float* matrix);       /* 0x100f6a0c: name as in the Mac symbols */

float t3dFloatFastSine(float angle);                                                                    /* 0x1007c110; Mfloat.h has no prototype */
float t3dFloatFastCosine(float angle);                                                                  /* 0x1007c1a0 */

int __cdecl t3dInitParticleCloudTables(void);                                                           /* 0x1005c850 */
int __cdecl t3dInitParticleCloudDefBase(PCloudDefBase* definition, int particleType, int flags, unsigned int count, float gravityStrength,
                                        T3D_XYZ* gravity, T3D_XYZ* min, T3D_XYZ* max, int spawnType, int duration,
                                        T3D_XYZ* spawnMin, T3D_XYZ* spawnMax, T3D_XYZ* spawnNormal, float spawnRadius, float spawnAngle,
                                        int lifespan, float velocityScale, unsigned int spawnRate, float spawnScale, T3D_RGB* color);  /* 0x1005c8e0 */
int __cdecl t3dInitPCloudInstBase(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, PCloudDefBase* definition, int startTime, float density, T3D_XYZ* place,
                                  struct T3D_PARTICLECLOUDINSTANCE_BASE* childCloud, struct T3D_PARTICLECLOUDINSTANCE_BASE* childCloud2);  /* 0x1005ca30 */
int __cdecl t3dFreePCloudInstBase(T3D_PARTICLECLOUDINSTANCE_BASE* cloud);                               /* 0x1005cc90 */
int __cdecl t3dSetPCloudBaseSpawnNormal(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_XYZ* normal);        /* 0x1005ccb0 */
int __cdecl t3dUpdateParticle(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_PARTICLE* particle, float dt, unsigned long time);  /* 0x1005ce60 */
void __cdecl t3dRespawnDeadParticleInCloud(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_PARTICLE* particle, float* matrix);  /* 0x1005e2d0 */
void __cdecl allocateAndInitializeParticle(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_XYZ* pos, T3D_XYZ* vel, float age);  /* 0x1005e8b0 */
int __cdecl allocateParticleFromPool(T3D_PARTICLECLOUDINSTANCE_BASE* cloud);                            /* 0x1005ea30 */
int __cdecl t3dUpdateParticleCloud(T3D_PARTICLECLOUDINSTANCE_BASE* cloud);                              /* 0x1005d190 */

#endif
