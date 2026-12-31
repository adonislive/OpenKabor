/* Region.h -- what a sky region has; the regions themselves, the parts of the world, are T3D_REGION in Zoneapi.h. "Region" is a hint from
   the Mac client's file list (SRC/database/Region.c); nothing in this DLL names the file. What the fields mean, and their names, come from
   the exported functions that use them (t3dGetSkyRegionNumActions ...).
   Only the text parser makes sky regions (SKYREGION). Apart from the functions here nothing in the DLL knows them, and eqgame does not
   call these: the sky one sees in the game is Sky.h's. */
#ifndef REGION_H
#define REGION_H

#include "Volume.h"
#include "Lightapi.h"
#include "Renderinfo.h"

typedef struct SkyRegionRenderInfo {        /* what a sky region has in the place of a RegionRenderInfo; named after the PPC client's
                                               newSkyRegionRenderInfo, here 0x1003e290 */
    int type;                               /* 0x00 always 0x28 */
    T3D_LIGHTINSTANCE* ambientLight;        /* 0x04 */
    unsigned int numActions;                /* 0x08 */
    ActorAction* actions;                   /* 0x0C as an actor's: the parser fills both from the same lists; here a level of detail's
                                               spriteIndex goes into renderInfos */
    unsigned int currentAction;             /* 0x10 */
    int numRenderInfos;                     /* 0x14 */
    T3D_RENDERINFO* renderInfos;            /* 0x18 the surfaces */
    int field_1C;                           /* 0x1C newSkyRegionRenderInfo sets it to -1; no code for sky regions reads it, in the
                                               PPC client neither (an ordinary region has its sprite here) */
    float fogDistance;                      /* 0x20 */
} SkyRegionRenderInfo;

#endif
