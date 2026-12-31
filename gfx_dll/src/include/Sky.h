/* Sky.h -- the sky: two shells around the camera, and between them a hierarchical sprite (the sun, the moon and so on). "Sky" is a hint
   from the Mac client's file list (SRC/render/sky.c); nothing in this DLL names the file. The layers' names come from the names t3dInitSky
   0x10060990 looks up (LAYER11_DMSPRITEDEF, LAYER12_HS_DEF ...): the first number is the kind of sky (type) plus 1, the second one is 1
   for the first shell, 2 for the sprite, 3 for the second shell. The other fields' names are ours. */
#ifndef SKY_H
#define SKY_H

#include "T3ddev.h"

extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Materapi.h"
#include "Hsprite.h"
#include "RenderFunctions.h"
}

struct T3D_SKY {                        /* the name is the PPC client's (t3dFillSkyColors, here 0x10064460) */
    T3D_WORLD* world;                   /* 0x00 the game sets these three (CDisplay::StartWorldDisplay 0x004a849e); no code of the DLL uses them */
    T3D_RENDERCONTEXT* context;         /* 0x04 */
    T3D_CAMERA* camera;                 /* 0x08 */
    char pad_0C[0x28 - 0x0C];           /* no code of the DLL uses it; none was found in the game or the Mac client */
    int step;                           /* 0x28 the time of the day, 0..59: a row of colors */
    float fraction;                     /* 0x2C how much of this step is left, 1 to 0 */
    char pad_30[0x38 - 0x30];           /* no code of the DLL uses it. The game has two numbers here that go up by 0.00025 and 0.0025 at each
                                           CDisplay::ProcessSky (0x004b1c47) and back to 0 when they reach 1; nothing was found that reads them */
    float sunHeading;                   /* 0x38 0 to 512, the game's (ProcessSky sets it, CDisplay::SetSunLight 0x004b18b1 reads it); no code of the
                                           DLL uses it or the next */
    float oppositeHeading;              /* 0x3C sunHeading + 256 */
    char pad_40[0x78 - 0x40];           /* no code of the DLL uses it; none was found in the game or the Mac client */
    float timeOfDay;                    /* 0x78 0 to 1, set by the game (ProcessSky); it says where in its track each part of the sprite is
                                           (t3dPaintSky 0x10063a00) */
    int bDualLayer;                     /* 0x7C 1: the second shell is drawn too (t3dSetSkyDualLayer) */
    unsigned int type;                  /* 0x80 which kind of sky, 0..16 (t3dSetSky) */
    S3D_DMSPRITEINSTANCE* layer11;      /* 0x84 */
    T3D_ACTORINSTANCE layer12Actor;     /* 0x88 where the sprite is drawn; for the kinds 0 to 4 */
    T3D_HIERARCHICALSPRITEINSTANCE* layer12;    /* 0x19C for the kinds 0, 1, 3 and 4 */
    S3D_DMSPRITEINSTANCE* layer13;      /* 0x1A0 */
    S3D_DMSPRITEINSTANCE* layer21;      /* 0x1A4 */
    S3D_DMSPRITEINSTANCE* layer23;      /* 0x1A8 */
    S3D_DMSPRITEINSTANCE* layer31;      /* 0x1AC */
    T3D_ACTORINSTANCE layer32Actor;     /* 0x1B0 made ready but never drawn with: t3dPaintSky takes layer12Actor for this kind too */
    T3D_HIERARCHICALSPRITEINSTANCE* layer32;    /* 0x2C4 for the kind 2 */
    S3D_DMSPRITEINSTANCE* layer33;      /* 0x2C8 */
    S3D_DMSPRITEINSTANCE* layer41;      /* 0x2CC */
    S3D_DMSPRITEINSTANCE* layer43;      /* 0x2D0 */
    S3D_DMSPRITEINSTANCE* layer51;      /* 0x2D4 */
    S3D_DMSPRITEINSTANCE* layer53;      /* 0x2D8 */
    S3D_DMSPRITEINSTANCE* layer61;      /* 0x2DC */
    T3D_ACTORINSTANCE layer62Actor;     /* 0x2E0 for the kinds 5 to 10 */
    T3D_HIERARCHICALSPRITEINSTANCE* layer62;    /* 0x3F4 the same */
    S3D_DMSPRITEINSTANCE* layer63;      /* 0x3F8 */
    S3D_DMSPRITEINSTANCE* layers[11][2];        /* 0x3FC the shells of the kinds 6 to 16: LAYER71 and LAYER73 to LAYER171 and LAYER173 */
    unsigned int* vertexToColorMaps[17][2];     /* 0x454 for each point of a kind's two shells which of the 18 colors it has; "vertex to color
                                           map" is what t3dInitSky's messages call it */
    T3D_RGB (*colors)[18];              /* 0x4DC 60 steps */
};

extern "C" {
extern int bPreSkyFogEnabled;           /* 0x103cc84c; name as in the Mac symbols */
extern int bSetSpriteClipFlags;         /* 0x100f63ec */

S3D_DMSPRITEINSTANCE* s3dCreateDMSprite(T3D_WORLD* world, S3D_DMSPRITEDEFINITION* definition, Volume* volume);          /* 0x100146a0 */
T3D_HIERARCHICALSPRITEINSTANCE* t3dCreateHierarchicalSprite(T3D_WORLD* world,
    HierarchicalSpriteDefinition* definition, Volume* volume);                                                          /* 0x10017cd0 */
int s3dSetMaterialDefUVShiftPerMs(T3D_WORLD* world, MaterialDefinition* material, float u, float v);                    /* 0x1001cee0 */
int t3dSetDagInterpolate(T3D_DAG* dag, unsigned int interpolate);                                                       /* 0x100192f0 */
int t3dSetDagToThisFrameAndTime(T3D_DAG* dag, unsigned int frame, unsigned int now);                                    /* 0x100194a0 */
int _t3dPaintHierarchicalSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor);                /* 0x100442b0 */
int s3dReallocateDMSpriteRenderContextPools(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);                  /* 0x10050c80 */
void transformVerticesByMatrix(S3D_PVERTEX2* from, T3D_XYZ* to, float* matrix, int count, unsigned char* inView);       /* 0x1004b200 */
void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);                      /* 0x100508d0 */
int s3dSetDMSpriteClipFlagsInEyeSpace(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);                        /* 0x10050770 */
int s3dProcessDMSpriteInEyeSpace4(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* definition,
    void* palette);                                                                                                     /* 0x1004f6f0 */

void turnOffFogAndDepthBuffer(void);                                                                                    /* 0x100643c0 */
void restoreFogAndDepthBuffer(void);                                                                                    /* 0x10064410 */
void t3dFillSkyColors(unsigned int* map, T3D_RGBUNION* out, T3D_SKY* sky, unsigned int count);                          /* 0x10064460 */
}

/* turns the sky's own coordinates into the camera's (x and y as the clipping has them, z straight ahead), 5000 times as large; our name */
#define SKY_MATRIX(matrix, context) \
    (matrix)[0] = (context)->worldToClipX[0] * 5000.0f; \
    (matrix)[1] = (context)->worldToClipY[0] * 5000.0f; \
    (matrix)[2] = (context)->worldToEye[0][2] * 5000.0f; \
    (matrix)[3] = (context)->worldToClipX[1] * 5000.0f; \
    (matrix)[4] = (context)->worldToClipY[1] * 5000.0f; \
    (matrix)[5] = (context)->worldToEye[1][2] * 5000.0f; \
    (matrix)[6] = (context)->worldToClipX[2] * 5000.0f; \
    (matrix)[7] = (context)->worldToClipY[2] * 5000.0f; \
    (matrix)[8] = (context)->worldToEye[2][2] * 5000.0f;

#endif
