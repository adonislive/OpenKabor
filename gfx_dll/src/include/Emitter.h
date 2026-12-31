/* Emitter.h -- one emitter of particles. "Emitter" is a hint from the Mac client's file list (SRC/render/Emitter.cpp); nothing in this DLL
   names the file. */
#ifndef EMITTER_H
#define EMITTER_H

#include "Pcloudbase.h"                 /* T3D_XYZ */

typedef struct T3D_tagACTORINSTANCE T3D_ACTORINSTANCE;
struct T3D_DAG;

typedef struct EmitterParticle {        /* one particle of an emitter, 0x64 bytes; the meanings are from what
                                           CParticleSystem::ProcessFrame 0x10055ef0 does with it */
    T3D_XYZ position;                   /* 0x00 the middle its angle, distance and height are from */
    T3D_XYZ axisZ;                      /* 0x0C its axes: the emitter's, tilted */
    T3D_XYZ axisX;                      /* 0x18 */
    T3D_XYZ axisY;                      /* 0x24 */
    float angle;                        /* 0x30 around axisZ (512 to the circle) */
    float distance;                     /* 0x34 from that axis; below 0: not drawn */
    float height;                       /* 0x38 how far along axisZ it is */
    float outDistance, outHeight;       /* 0x3C the direction speedOut moves it in (distance, height); 1 and 0 at the start */
    float speedZ;                       /* 0x44 along axisZ */
    float speedX;                       /* 0x48 along axisX */
    float speedY;                       /* 0x4C along axisY */
    float speedOut;                     /* 0x50 in the direction outDistance, outHeight */
    float speedAround;                  /* 0x54 around axisZ */
    float fallSpeed;                    /* 0x58 down in the world */
    float life;                         /* 0x5C how long it lives, in seconds */
    float timeLeft;                     /* 0x60 how long it has left */
} EmitterParticle;

class CEmitter {
public:
    CEmitter(unsigned long tag, int room, int begin, int step, float rate, float time, float strength, T3D_XYZ place,
             T3D_ACTORINSTANCE* actor, T3D_DAG* dag);                       /* 0x10043660 */
    virtual ~CEmitter();
    bool boIsValid() const;             /* it was made without an error; 0x100551e0, one copy with CParticleSystem's */

    bool valid;                         /* 0x04 it was made without an error */
    unsigned long tag;                  /* 0x08 t3dParticleSystemDestroyTaggedEmitters */
    int room;                           /* 0x0C for how many particles */
    int stepsDone;                      /* 0x10 how far it has got making particles; below 0: not begun */
    int madeCount;                      /* 0x14 how many particles it has made */
    int beginCount;                     /* 0x18 how many it makes at once when it begins */
    int stepCount;                      /* 0x1C how many it makes in each step after that */
    float stepRate;                     /* 0x20 steps a second */
    float duration;                     /* 0x24 how long it lasts, in seconds */
    float timeLeft;                     /* 0x28 how long it has left */
    float strength;                     /* 0x2C how strongly its particles are drawn */
    float minBeginShare;                /* 0x30 the least share of beginCount it makes, however far away it is */
    float minStepShare;                 /* 0x34 the same for stepCount */
    T3D_XYZ position;                   /* 0x38 where it is in the world */
    T3D_XYZ axisZ;                      /* 0x44 its axes, (0, 0, 1), (1, 0, 0) and (0, 1, 0) until it follows an object */
    T3D_XYZ axisX;                      /* 0x50 */
    T3D_XYZ axisY;                      /* 0x5C */
    T3D_ACTORINSTANCE* actor;           /* 0x68 the object it is bound to */
    T3D_DAG* dag;                       /* 0x6C the part of that object */
    EmitterParticle* firstParticle;     /* 0x70 its particles, a ring: the first place in it */
    EmitterParticle* lastParticle;      /* 0x74 the last place */
    EmitterParticle* oldestParticle;    /* 0x78 the oldest living one */
    EmitterParticle* nextParticle;      /* 0x7C where the next one goes */
    CEmitter* next;                     /* 0x80 the next emitter of its definition */
};

#endif