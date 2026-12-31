/* ClipRGB.h -- clipping polygons with colors at the planes of the view, and testing a sphere or a box against these planes. "ClipRGB" is
   a hint from the Mac client's file list (SRC/render/ClipRGB.c), which has these five functions in this order; nothing in this DLL names
   the file. */
#ifndef CLIPRGB_H
#define CLIPRGB_H

#include "T3ddev.h"
#ifdef __cplusplus
extern "C" {
#endif
#include "Geom.h"

/* These three return -1 when the sphere or the box is outside, else one bit for each plane that cuts it (0: all of it is inside). */
int _t3dClipWorldSpaceSpherical(Frustum* frustum, T3D_XYZ* center, float radius);                   /* 0x10043480 */
int _s3dClipWorldSpaceSphericalWithFarPlane(Frustum* frustum, T3D_XYZ* center, float radius);       /* 0x100434f0: only the far plane, and no bits */
int _t3dClipWorldSpaceAxial(Frustum* frustum, T3D_XYZ* least, T3D_XYZ* greatest);                   /* 0x10043540: a box along the axes */

#ifdef __cplusplus
}
#endif
#endif
