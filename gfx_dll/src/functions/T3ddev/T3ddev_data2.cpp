// COMPILE_FLAGS: /O2
/* The rest of T3ddev.cpp's data: these follow the static of t3dSelectTexture 0x10064cd0. Names as in the Mac client's symbols. */
#include "T3ddev.h"

int g_iRTDTLAlphaRef = 176;  /* 0x100f85d4: only points with more alpha are drawn of a texture with holes; 0x10 or 0xC0 later on */
float sphere_points[12][3] = {       /* 0x100f85d8: a solid with twenty faces around the middle */
    { 0.0f, 0.0f, 1.17557f },
    { 1.05146f, 0.0f, 0.525731f },
    { 0.32492f, 1.0f, 0.525731f },
    { -0.850651f, 0.618034f, 0.525731f },
    { -0.850651f, -0.618034f, 0.525731f },
    { 0.32492f, -1.0f, 0.525731f },
    { 0.850651f, 0.618034f, -0.525731f },
    { -0.32492f, 1.0f, -0.525731f },
    { -1.05146f, 0.0f, -0.525731f },
    { -0.32492f, -1.0f, -0.525731f },
    { 0.850651f, -0.618034f, -0.525731f },
    { 0.0f, 0.0f, -1.17557f },
};
int sphere_triangles[20][3] = {      /* 0x100f8668: its faces, by the numbers of their points */
    { 0, 2, 1 },
    { 0, 3, 2 },
    { 0, 4, 3 },
    { 0, 5, 4 },
    { 0, 1, 5 },
    { 1, 2, 6 },
    { 2, 3, 7 },
    { 3, 4, 8 },
    { 4, 5, 9 },
    { 5, 1, 10 },
    { 6, 2, 7 },
    { 7, 3, 8 },
    { 8, 4, 9 },
    { 9, 5, 10 },
    { 10, 1, 6 },
    { 6, 7, 11 },
    { 7, 8, 11 },
    { 8, 9, 11 },
    { 9, 10, 11 },
    { 10, 6, 11 },
};
int iLastRef = -1;  /* 0x100f8758: what _t3dRenderBuffer 0x1006d820 made of g_iRTDTLAlphaRef last; -1: nothing yet */
