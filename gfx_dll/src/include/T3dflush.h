/* T3dflush.h -- empties the world. "T3dflush" is a hint from the Mac client's file list (SRC/database/T3dflush.c); nothing in this
   DLL names the file. */
#ifndef T3DFLUSH_H
#define T3DFLUSH_H

#include "Object.h"
#include "Zoneapi.h"
#include "Sphrlist.h"
#include "Polyhdrn.h"
#include "Ssprite.h"
#include "BSprite.h"
#include "2dsprite.h"
#include "3dsprite.h"
#include "Csprite.h"
#include "Hsprite.h"
#include "Lightapi.h"

/* An object of most types belongs to a definition, and each definition has a default instance of its own, which goes with it. */

int __cdecl _t3dFlushList(T3D_WORLD* world, T3D_DATATYPE type);                    /* 0x10022da0 */

/* What _t3dFlushList destroys the objects with. Each function takes an object of its own type; here they all take void*, as the lists hold them. */
int __cdecl t3dUndefineSphereList(T3D_WORLD* world, void* object);                 /* 0x10021a40 */
int __cdecl t3dDestroySphereList(T3D_WORLD* world, void* object);                  /* 0x10021c40 */
int __cdecl t3dUndefinePolyhedron(T3D_WORLD* world, void* object);                 /* 0x1001ec60 */
int __cdecl t3dDestroyPolyhedron(T3D_WORLD* world, void* object);                  /* 0x10021c40 */
int __cdecl t3dUndefineSimpleSprite(T3D_WORLD* world, void* object);               /* 0x10022900 */
int __cdecl t3dUndefineBlitSprite(T3D_WORLD* world, void* object);                 /* 0x10011030 */
int __cdecl t3dDestroyBlitSprite(T3D_WORLD* world, void* object);                  /* 0x100111c0 */
int __cdecl t3dUndefine2DSprite(T3D_WORLD* world, void* object);                   /* 0x100094e0 */
int __cdecl t3dDestroy2DSprite(T3D_WORLD* world, void* object);                    /* 0x100098b0 */
int __cdecl t3dUndefine3DSprite(T3D_WORLD* world, void* object);                   /* 0x10009f30 */
int __cdecl t3dDestroy3DSprite(T3D_WORLD* world, void* object);                    /* 0x1000a5e0 */
int __cdecl t3dUndefineCompositeSprite(T3D_WORLD* world, void* object);            /* 0x10011610 */
int __cdecl t3dDestroyCompositeSprite(T3D_WORLD* world, void* object);             /* 0x10011990 */
int __cdecl t3dUndefineHierarchicalSprite(T3D_WORLD* world, void* object);         /* 0x10017a90 */
int __cdecl t3dUndefineTrack(T3D_WORLD* world, void* object);                      /* 0x100242b0 */
int __cdecl t3dDestroyTrack(T3D_WORLD* world, void* object);                       /* 0x10024550 */
int __cdecl t3dUndefineActor(T3D_WORLD* world, void* object);                      /* 0x1000be00 */
int __cdecl t3dDestroyActor(T3D_WORLD* world, void* object);                       /* 0x1000cb80 */
int __cdecl t3dUndefineParticleCloud(T3D_WORLD* world, void* object);              /* 0x1005a660 */
int __cdecl _t3dDestroyRegion(T3D_WORLD* world, void* object);                     /* 0x1001f210 */
int __cdecl t3dUndefineAI(T3D_WORLD* world, void* object);                         /* 0x1000e810 */
int __cdecl t3dUndefineBMInfo(T3D_WORLD* world, void** object);                    /* 0x10010680 */
int __cdecl t3dUndefineLight(T3D_WORLD* world, void* object);                      /* 0x10019880 */
int __cdecl t3dDestroyLight(T3D_WORLD* world, void* object);                       /* 0x10019bc0 */
int __cdecl t3dDestroyPointLight(T3D_WORLD* world, void* object);                  /* 0x10019ff0 */
int __cdecl t3dDestroyDirectionalLight(T3D_WORLD* world, void* object);            /* 0x1001aae0 */
int __cdecl t3dDestroyPalette(T3D_WORLD* world, void* object);                     /* 0x1001dea0 */
int __cdecl t3dDestroyZone(T3D_WORLD* world, void* object);                        /* 0x10028ac0 */
int __cdecl s3dUndefineMaterial(T3D_WORLD* world, void* object);                   /* 0x1001cdb0 */
int __cdecl s3dDestroyMaterialPalette(T3D_WORLD* world, void* object);             /* 0x1001d200 */
int __cdecl s3dUndefineDMSprite(T3D_WORLD* world, void* object);                   /* 0x10013b20 */
int __cdecl s3dDestroyDMSprite(T3D_WORLD* world, void* object);                    /* 0x10014930 */
int __cdecl s3dUndefineDMTrack(T3D_WORLD* world, void* object);                    /* 0x10014fc0 */
int __cdecl s3dDestroyDMTrack(T3D_WORLD* world, void* object);                     /* 0x10015580 */
int __cdecl s3dUndefineDMRGBTrack(T3D_WORLD* world, void* object);                 /* 0x100153d0 */
int __cdecl s3dDestroyDMRGBTrack(T3D_WORLD* world, void* object);                  /* 0x10015580 */
int __cdecl s3dDestroyFontTexture(T3D_WORLD* world, void* object);                 /* 0x100213c0 */
int __cdecl s3dDestroyStringSprite(T3D_WORLD* world, void* object);                /* 0x10021710 */
int __cdecl s3dDestroyAllocationPool(T3D_WORLD* world, void* object);              /* 0x1001fc90 */
void* __cdecl t3dGetTrackDefinition(void* track);                                  /* 0x1000af50 */
void* __cdecl t3dGetTrackDefinitionDefaultInstance(void* definition);              /* 0x10024920 */
int __cdecl t3dReleaseCachedTexture(void* texture);                                /* 0x10064f30 */

#endif
