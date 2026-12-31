/* Render.h -- the render context, made, changed and used to draw a scene. "Render" is a hint from the Mac client's file list
   (SRC/render/render.c); nothing in this DLL names the file. The render context is T3ddev.h's T3D_RENDERCONTEXT (the Mac client's
   _T3D_tagRENDERCONTEXT); the camera is a record of its own, T3D_CAMERA (T3D_tagCAMERA).
   Names of the functions as the DLL exports them, unless marked as ours. */
#ifndef RENDER_H
#define RENDER_H

#include "T3ddev.h"

extern "C" {
extern unsigned int* g_pRenderMethodAssignment;     /* 0x103cc848: the render methods of the last context made; name as in the Mac symbols */

T3D_RENDERCONTEXT* t3dCreateRenderContext(unsigned int numUserDefinedRenderMethods);                  /* 0x1005ec10 */

int t3dSetRenderContextUserDefinedRenderMethod(T3D_RENDERCONTEXT* context, unsigned int index, unsigned int method);    /* 0x1005eb80 */
int t3dSetRenderContextZBuffering(T3D_RENDERCONTEXT* context, int bEnable);                     /* 0x1005ebd0 */
int t3dSetRenderContextTessellation(T3D_RENDERCONTEXT* context, int bEnable);                   /* 0x1005ebf0 */
int t3dDestroyRenderContext(void* unused, T3D_RENDERCONTEXT* context);                          /* 0x1005f060 */
unsigned char t3dGetRenderContextTransparentPen(T3D_RENDERCONTEXT* context);                    /* 0x1005f1f0 */
int t3dSetRenderContextTransparentPen(T3D_RENDERCONTEXT* context, unsigned char pen);           /* 0x1005f200 */
int t3dGetRenderContextClearRenderBuffer(T3D_RENDERCONTEXT* context);                           /* 0x1005f220 */
int t3dSetRenderContextClearRenderBuffer(T3D_RENDERCONTEXT* context, int bClear);               /* 0x1005f230 */
int t3dGetRenderContextMipMapsEnabled(T3D_RENDERCONTEXT* context);                              /* 0x1005f250 */
float t3dGetRenderContextMipMapSharpness(T3D_RENDERCONTEXT* context);                           /* 0x1005f260 */
float t3dGetRenderContextTexture2SolidFillProportion(T3D_RENDERCONTEXT* context);               /* 0x1005f270 */
float t3dGetRenderContextTexture2Texture4Proportion(T3D_RENDERCONTEXT* context);                /* 0x1005f290 */
int t3dSetRenderContextTexture2Proportions(T3D_RENDERCONTEXT* context, float solidFill, float texture4);    /* 0x1005f2a0 */
int t3dGetRenderContextMMXEnabled(T3D_RENDERCONTEXT* context);                                  /* 0x1005f300 */
int t3dSetRenderContextMMXEnabled(T3D_RENDERCONTEXT* context, int bEnable);                     /* 0x1005f340 */
unsigned char t3dGetRenderContextBackgroundPen(T3D_RENDERCONTEXT* context);                     /* 0x1005f390 */
T3D_RGB t3dGetRenderContextBackgroundRGB(T3D_RENDERCONTEXT* context);                           /* 0x1005f3a0 */
int t3dSetRenderContextBackgroundColor(T3D_RENDERCONTEXT* context, unsigned char pen, T3D_RGB* rgb);        /* 0x1005f3b0 */
int t3dGetRenderContextFogControl(T3D_RENDERCONTEXT* context);                                  /* 0x1005f3e0 */
float t3dGetRenderContextMaxFogDistance(T3D_RENDERCONTEXT* context);                            /* 0x1005f3f0 */
int t3dSetRenderContextFogControl(T3D_RENDERCONTEXT* context, int control, float maxDistance);  /* 0x1005f400 */
int t3dSetRenderContextNoFogDistance(T3D_RENDERCONTEXT* context, float distance);               /* 0x1005f470 */
float t3dGetRenderContextNoFogDistance(T3D_RENDERCONTEXT* context);                             /* 0x1005f4a0 */
int t3dGetPolygonCount(T3D_RENDERCONTEXT* context);                                             /* 0x1005f8b0 */
int t3dGetRegionCount(T3D_RENDERCONTEXT* context);                                              /* 0x1005f8c0 */
int t3dSetRenderContextTessellationIntensityThreshold(T3D_RENDERCONTEXT* context, float threshold);    /* 0x1005f9a0 */
int t3dSetRenderContextTessellationAngleThreshold(T3D_RENDERCONTEXT* context, float angle);    /* 0x1005f9c0 */
int t3dSetRenderContextTessellationMultiPolygon(T3D_RENDERCONTEXT* context, int bEnable);      /* 0x1005fa00 */
int isMMXSupported(void);                                                               /* 0x1005f310; our name */
float t3dFloatCosine(float angle);                                                      /* 0x1007c130 */
float t3dFloatSine(float angle);                                                        /* 0x1007c0a0 */
/* names as in the Mac client's symbols; its t3dCreateRenderContext and t3dDestroyRenderContext call them at the same places */
int _t3dCreateClippingLists(T3D_RENDERCONTEXT* context, int count);                             /* 0x10042140 */
int _t3dDestroyClippingLists(T3D_RENDERCONTEXT* context);                                       /* 0x10042200 */
int _t3dCreateDagStack(T3D_RENDERCONTEXT* context, int count);                                   /* 0x10043b10 */
int _t3dDestroyDagStack(T3D_RENDERCONTEXT* context);                                            /* 0x10043b50 */
}

#endif
