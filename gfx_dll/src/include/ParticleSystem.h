/* ParticleSystem.h -- the particle system of the spell effects, 0x10054fe0..0x1005a17f, and the t3dParticleSystem functions that work on
   its one object, 0x1005a180..0x1005a49f. "ParticleSystem" is a hint from the Mac client's file list (SRC/render/ParticleSystem.cpp, the
   class in INCLUDE/internal/ParticleSystem.h, the t3dParticleSystem functions in ParticleSystemWrapper.cpp); nothing in this DLL names
   the file. */
#ifndef PARTICLESYSTEM_H
#define PARTICLESYSTEM_H

#include <stdio.h>
#include <d3d8.h>
#include "Pcloudbase.h"                 /* T3D_XYZ */
#include "EmitterDef.h"

typedef struct T3D_tagACTORINSTANCE T3D_ACTORINSTANCE;
struct T3D_DAG;
typedef struct T3D_tagWORLD T3D_WORLD;

extern "C" int __cdecl stfdebug(const char* format, ...);     /* 0x10080f60 */

typedef struct ParticleTexture {        /* a texture the particles are drawn with, in the list at CParticleSystem::textures; our name
                                           (freed in ~CParticleSystem 0x10055150) */
    char fileName[0x20];                /* 0x00 */
    IDirect3DTexture8* texture;         /* 0x20 */
    struct ParticleTexture* next;       /* 0x24 */
} ParticleTexture;

class CParticleSystem {                 /* 0x28 bytes, vtable 0x100c7578 */
public:
    CParticleSystem();                                                                  /* 0x10054fe0 */
    virtual ~CParticleSystem();                                                         /* 0x10055150; the deleting one 0x10055130 */
    bool boIsValid() const;                                                             /* 0x100551e0 */
    int AddEmitterDef(int copyFrom);                                                    /* 0x100551f0 */
    int CondenseEmitterDef(int index, int* duplicate);                                  /* 0x10055360 */
    int AppendEmitterDefDataFile(char* file);                                           /* 0x10055a00 */
    int SaveEmitterDefDataFile(char* file);                                             /* 0x10055b90 */
    int ReleaseTexture(int index);                                                      /* 0x10055c70 */
    int CreateEmitter(int index, unsigned long tag, int duration, float density, float strength, T3D_XYZ place,
                      T3D_ACTORINSTANCE* actor, T3D_DAG* dag, void** emitter) const;    /* 0x10055cb0 */
    int ReplaceEmitterBinding(T3D_ACTORINSTANCE* from, T3D_ACTORINSTANCE* to) const;    /* 0x10055d50 */
    int DestroyEmitter(void* emitter);                                                  /* 0x10055da0 */
    int DestroyBoundEmitters(T3D_ACTORINSTANCE* actor) const;                           /* 0x10055e10 */
    int DestroyTaggedEmitters(unsigned long tag) const;                                 /* 0x10055e80 */
    int ProcessFrame(T3D_WORLD* world, struct T3D_tagCAMERA* camera);                   /* 0x10055ef0 */
    int Render();                                                                       /* 0x100584b0 */
    int CreateBuffers();                                                                /* 0x100588f0 */
    void ReleaseBuffers();                                                              /* 0x10058940 */
    int ReadEmitterDefData(char* file, int* count, SEmitterDefData** data) const;       /* 0x10058960 */
    void SetDefaultEmitterDefData(int index);                                           /* 0x100599e0 */
    void CopyEmitterDefData(int to, int from);                                          /* 0x10059d70 */

    bool valid;                         /* 0x04 it was made whole (boIsValid) */
    char pad_05[0x08 - 0x05];
    int lastFrameTime;                  /* 0x08 timeGetTime at the last frame */
    float nearClipPlane;                /* 0x0C t3dParticleSystemSetNearClipPlane; 2.0 at the start */
    int emitterDefCount;                /* 0x10 t3dParticleSystemEmitterDefCount */
    SEmitterDefData* emitterDefData;    /* 0x14 t3dParticleSystemEmitterDefData */
    CEmitterDef** emitterDefs;          /* 0x18 one per emitter definition */
    ParticleTexture* textures;          /* 0x1C */
    IDirect3DVertexBuffer8* vertexBuffer;   /* 0x20 the particles are drawn from it (CreateBuffers) */
    IDirect3DDevice8* device;           /* 0x24 _t3dParticleSystemSetDevice */
};

extern const char FILE_IDENTIFICATION[4];        /* 0x100c7570, "EDD": the start of an emitter definition data file */
extern const char FILE_CURRENT_VERSION[4];       /* 0x100c7574, "105": the version that follows it */
/* the values of a blank emitter definition, each a constant of its own in the order of the fields (SetDefaultEmitterDefData;
   ReadEmitterDefData gives the fields an older file lacks these values) */
extern const float defaultDuration;              /* 0x100c74d0, duration: 0.0f */
extern const float defaultParticleLife;          /* 0x100c74d4, particleLife: -1.0f */
extern const float defaultStepRate;              /* 0x100c74d8, stepRate: 0.0f */
extern const float defaultStartDelay;            /* 0x100c74dc, startDelay: 0.0f */
extern const float defaultFadeInTime;            /* 0x100c74e0, fadeInTime: 0.0f */
extern const float defaultFadeOutTime;           /* 0x100c74e4, fadeOutTime: 0.0f */
extern const float defaultGrowTime;              /* 0x100c74e8, growTime: 0.0f */
extern const float defaultShrinkTime;            /* 0x100c74ec, shrinkTime: 0.0f */
extern const float defaultFullCountDistance;     /* 0x100c74f0, fullCountDistance: 80.0f */
extern const float defaultMaxAlpha;              /* 0x100c74f4, maxAlpha: 1.0f */
extern const float defaultRadius;                /* 0x100c74f8, radius: 0.0f */
extern const float defaultRadius2;               /* 0x100c74fc, radius2: 0.0f */
extern const float defaultHeight;                /* 0x100c7500, height: 0.0f */
extern const float defaultOffsetZ;               /* 0x100c7504, offsetZ: 0.0f */
extern const float defaultOffsetX;               /* 0x100c7508, offsetX: 0.0f */
extern const float defaultOffsetY;               /* 0x100c750c, offsetY: 0.0f */
extern const float defaultTiltX;                 /* 0x100c7510, tiltX: 0.0f */
extern const float defaultTiltY;                 /* 0x100c7514, tiltY: 0.0f */
extern const float defaultSize;                  /* 0x100c7518, size: 1.0f */
extern const float defaultDepthOffset;           /* 0x100c751c, depthOffset: 0.0f */
extern const float defaultSpeedZMin;             /* 0x100c7520, speedZMin: 0.0f */
extern const float defaultSpeedZMax;             /* 0x100c7524, speedZMax: 0.0f */
extern const float defaultAccelZ;                /* 0x100c7528, accelZ: 0.0f */
extern const float defaultSpeedXMin;             /* 0x100c752c, speedXMin: 0.0f */
extern const float defaultSpeedXMax;             /* 0x100c7530, speedXMax: 0.0f */
extern const float defaultAccelX;                /* 0x100c7534, accelX: 0.0f */
extern const float defaultSpeedYMin;             /* 0x100c7538, speedYMin: 0.0f */
extern const float defaultSpeedYMax;             /* 0x100c753c, speedYMax: 0.0f */
extern const float defaultAccelY;                /* 0x100c7540, accelY: 0.0f */
extern const float defaultSpeedOutMin;           /* 0x100c7544, speedOutMin: 0.0f */
extern const float defaultSpeedOutMax;           /* 0x100c7548, speedOutMax: 0.0f */
extern const float defaultAccelOut;              /* 0x100c754c, accelOut: 0.0f */
extern const float defaultSpeedAroundMin;        /* 0x100c7550, speedAroundMin: 0.0f */
extern const float defaultSpeedAroundMax;        /* 0x100c7554, speedAroundMax: 0.0f */
extern const float defaultAccelAround;           /* 0x100c7558, accelAround: 0.0f */
extern const float defaultGravity;               /* 0x100c755c, gravity: 0.0f */
extern const float defaultDrift;                 /* 0x100c7560, drift: 0.0f */
extern const float defaultFrameRate;             /* 0x100c7564, frameRate: 16.0f */
extern const float defaultSpinSpeed;             /* 0x100c7568, spinSpeed: 0.0f */

extern CParticleSystem* s_pParticleSystem;      /* 0x103cb838; name as in the Mac symbols */

#endif
