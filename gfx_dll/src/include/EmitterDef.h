/* EmitterDef.h -- an emitter definition. "EmitterDef" is a hint from the Mac client's file list (SRC/render/EmitterDef.cpp); nothing in
   this DLL names the file. */
#ifndef EMITTERDEF_H
#define EMITTERDEF_H

#include "Pcloudbase.h"                 /* T3D_XYZ */
#include <d3d8.h>
#include "Emitter.h"

struct SEmitterDefData {                /* the data of one emitter definition, 0x138 bytes, as in the file; the name is the Mac and PPC
                                           clients', the field names are ours, from what CParticleSystem::ProcessFrame, Render and
                                           CEmitterDef::CreateEmitter do with them. Times in seconds, angles 512 to the circle; X, Y and Z
                                           are the emitter's own axes */
    char name[0x40];                    /* 0x00 "None" for the one made when there is no file */
    char textureFile[0x20];             /* 0x40 in the folder SpellEffects ("nul" for that one) */
    int useDagAxes;                     /* 0x60 1: the axes of the part it is bound to, not of the whole object */
    int noDepthWrite;                   /* 0x64 1: drawn without writing depth */
    int additive;                       /* 0x68 1: added to what is behind it */
    int alongAxis;                      /* 0x6C 1: each particle is drawn along its axisZ, not facing the camera: as wide as size, and
                                           reaching size far each way, which growTime and shrinkTime do not change */
    int followEmitter;                  /* 0x70 1: particles stay with an emitter that is bound to an object; the speeds along
                                           axisX and axisY, gravity and drift then do nothing */
    float duration;                     /* 0x74 how long an emitter lasts when its maker gives no time; below 0: always this long,
                                           without the minus */
    float particleLife;                 /* 0x78 how long a particle lives; below 0: as long as its emitter */
    int beginCount;                     /* 0x7C how many particles are made at once at the beginning */
    int stepCount;                      /* 0x80 how many in each step after that */
    float stepRate;                     /* 0x84 steps a second */
    float startDelay;                   /* 0x88 time before the first ones */
    float fadeInTime;                   /* 0x8C from invisible to full strength */
    float fadeOutTime;                  /* 0x90 back to invisible at the end */
    float growTime;                     /* 0x94 from nothing to full size */
    float shrinkTime;                   /* 0x98 back to nothing at the end */
    float fullCountDistance;            /* 0x9C farther from the camera than this fewer particles are made */
    float maxAlpha;                     /* 0xA0 no particle is stronger than this; 0 to 1 */
    int shape;                          /* 0xA4 where particles start: 0: a point, 1: spread evenly on a circle, 2: evenly on stacked
                                           circles, 3: anywhere on a cylinder, 4: a disc, 5: a sphere, 6: a box, 7: a cone, 8: a torus,
                                           9: anywhere on a circle */
    float radius;                       /* 0xA8 of the shape along axisX */
    float radius2;                      /* 0xAC along axisY; 0: the same as radius */
    float height;                       /* 0xB0 along axisZ: the whole height for shapes 2, 3 and 7; half of it for 5 and 6, where 0 is
                                           the same as radius; for 8 the tube's radius */
    float offsetZ;                      /* 0xB4 from the emitter's place */
    float offsetX;                      /* 0xB8 */
    float offsetY;                      /* 0xBC */
    float tiltX;                        /* 0xC0 turns axisZ toward axisX */
    float tiltY;                        /* 0xC4 turns axisZ toward axisY */
    float size;                         /* 0xC8 how wide a particle is */
    float depthOffset;                  /* 0xCC how much nearer to the camera it is drawn */
    int startRed;                       /* 0xD0 the color, 0 to 255, changes from this to the end one over a particle's life */
    int startGreen;                     /* 0xD4 */
    int startBlue;                      /* 0xD8 */
    int endRed;                         /* 0xDC */
    int endGreen;                       /* 0xE0 */
    int endBlue;                        /* 0xE4 */
    float speedZMin;                    /* 0xE8 each particle gets a speed between min and max */
    float speedZMax;                    /* 0xEC */
    float accelZ;                       /* 0xF0 */
    float speedXMin;                    /* 0xF4 */
    float speedXMax;                    /* 0xF8 */
    float accelX;                       /* 0xFC */
    float speedYMin;                    /* 0x100 */
    float speedYMax;                    /* 0x104 */
    float accelY;                       /* 0x108 */
    float speedOutMin;                  /* 0x10C away from axisZ, for shapes 5 and 6 from the middle */
    float speedOutMax;                  /* 0x110 */
    float accelOut;                     /* 0x114 */
    float speedAroundMin;               /* 0x118 around axisZ */
    float speedAroundMax;               /* 0x11C */
    float accelAround;                  /* 0x120 */
    float gravity;                      /* 0x124 down in the world */
    float drift;                        /* 0x128 a steady speed along the world's x */
    int frameCount;                     /* 0x12C pictures in the texture: 16, 4, or anything else for one */
    float frameRate;                    /* 0x130 pictures a second */
    float spinSpeed;                    /* 0x134 how fast its picture turns */
};

class CEmitterDef {                     /* 0x1C bytes */
public:
    CEmitterDef();                                                          /* 0x100437d0 */
    virtual ~CEmitterDef();
    void ReleaseTexture();                                                  /* 0x10043830 */
    int CreateEmitter(unsigned long tag, int duration, float density, float strength, T3D_XYZ place, T3D_ACTORINSTANCE* actor,
                      T3D_DAG* dag, void** out);                            /* 0x10043840 */

    bool usable;                        /* 0x04 it can make emitters; false when its texture can't be loaded, ReleaseTexture sets it */
    unsigned int firstVertex;           /* 0x08 of its particles in the vertex buffer (Render's DrawPrimitive) */
    unsigned int triangleCount;         /* 0x0C how many triangles they are */
    CEmitter* emitters;                 /* 0x10 its emitters, linked by next */
    SEmitterDefData* data;              /* 0x14 */
    IDirect3DTexture8* texture;         /* 0x18 the texture of data->textureFile, NULL until Render loads it */
};

#endif
