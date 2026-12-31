/* Paint2ds.h -- the drawing of a 2D sprite, a picture that is chosen by the side it is seen from. "Paint2ds" is a hint from the Mac
   client's file list (SRC/render/Paint2ds.c); nothing in this DLL names the file. The name of the function as in the Mac client's
   symbols. */
#ifndef PAINT2DS_H
#define PAINT2DS_H

#include "T3ddev.h"

extern "C" {
#include "2dsprite.h"
#include "Zoneapi.h"
#include "Mfloat.h"

int _t3dPaint2DSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number);              /* 0x10046c00 */
int _t3dCreateClippingLists(T3D_RENDERCONTEXT* context, int count);                                     /* 0x10042140 */
int _t3dDestroyClippingLists(T3D_RENDERCONTEXT* context);                                               /* 0x10042200 */
float t3dAngleArcTangentFloat(float y, float x, int* exact);                                            /* 0x1007be70 */
}

#endif
