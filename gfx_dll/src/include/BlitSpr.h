/* BlitSpr.h -- the drawing of a blit sprite, a simple sprite that always stands square to the view. "BlitSpr" is a hint from the Mac
   client's file list (SRC/render/BlitSpr.c); nothing in this DLL names the file. Names of the functions as in the Mac client's symbols. */
#ifndef BLITSPR_H
#define BLITSPR_H

#include "T3ddev.h"

extern "C" {
#include "BSprite.h"
#include "Ssprite.h"
#include "Zoneapi.h"
#include "Mfloat.h"

int _t3dRenderBlitSprite(BlitSprite* sprite, T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_RENDERINFO* renderInfo,
                         T3D_XYZ* place, float angle, float scale);                                     /* 0x10041430 */
int _t3dPaintBlitSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number);            /* 0x10041780 */
int _t3dClipWorldSpaceSpherical(Frustum* frustum, T3D_XYZ* center, float radius);                       /* 0x10043480 */
}

#endif
