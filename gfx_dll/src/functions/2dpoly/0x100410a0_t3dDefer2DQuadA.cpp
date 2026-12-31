/* 0x100410a0 t3dDefer2DQuadA: a filled shape with four corners given in the camera's directions, with or without a texture. Its places
   on the screen are worked out here and noted in a list of its own, which nothing in the DLL reads or empties. Gives 0, -1 when that list
   (6000) is full. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

extern "C" int t3dDefer2DQuadA(T3D_RENDERCONTEXT* context, T3D_tagBMINFO* texture, T3D_RGB* color, T3D_XYZ* quad)
{
    int i;
    float rhw;
    D3DCOLOR diffuse;
    float centerX = context->left + context->scaleX;
    float centerY = context->top + context->scaleY;
    float scaleX = context->scaleX;
    float scaleY = context->scaleY;
    float scaleZ = context->scaleZ;
    float nearZ = context->nearZ;

    if (s_iNumDeferred2DItemsA >= 6000)   /* 0x103a3e18 */
        return -1;
    s_aDeferred2DItemA[s_iNumDeferred2DItemsA].type = 3;   /* 0x10209b70; 0x103a3e18 */
    s_aDeferred2DItemA[s_iNumDeferred2DItemsA].firstVertex = s_iNumD3DVertsA;   /* 0x10209b70; 0x103a3e18; 0x103a3e14 */
    s_aDeferred2DItemA[s_iNumDeferred2DItemsA].flags = 0x2A;   /* 0x10209b70; 0x103a3e18 */
    s_aDeferred2DItemA[s_iNumDeferred2DItemsA].texture = texture;   /* 0x10209b70; 0x103a3e18 */
    diffuse = T3D_RGBA_MAKE(color->r, color->g, color->b, color->a);
    for (i = 0; i < 4; i++) {
        if (s_iNumD3DVertsA < 24000) {   /* 0x103a3e14 */
            rhw = 1.0f / quad[i].z;
            s_aD3DVertA[s_iNumD3DVertsA].x = rhw * quad[i].x * scaleX + centerX;   /* 0x102e85f0; 0x103a3e14 */
            s_aD3DVertA[s_iNumD3DVertsA].y = centerY - rhw * quad[i].y * scaleY;   /* 0x102e85f0; 0x103a3e14 */
            s_aD3DVertA[s_iNumD3DVertsA].z = scaleZ - rhw * nearZ * scaleZ;   /* 0x102e85f0; 0x103a3e14 */
            s_aD3DVertA[s_iNumD3DVertsA].rhw = rhw;   /* 0x102e85f0; 0x103a3e14 */
            s_aD3DVertA[s_iNumD3DVertsA].color = diffuse;   /* 0x102e85f0; 0x103a3e14 */
            s_aD3DVertA[s_iNumD3DVertsA].specular = 0;   /* 0x102e85f0; 0x103a3e14 */
            if (texture) {
                switch (i) {
                case 0:
                    s_aD3DVertA[s_iNumD3DVertsA].tu = 0.0f;   /* 0x102e85f0; 0x103a3e14 */
                    s_aD3DVertA[s_iNumD3DVertsA].tv = 1.0f;   /* 0x102e85f0; 0x103a3e14 */
                    break;
                case 1:
                    s_aD3DVertA[s_iNumD3DVertsA].tu = 1.0f;   /* 0x102e85f0; 0x103a3e14 */
                    s_aD3DVertA[s_iNumD3DVertsA].tv = 1.0f;   /* 0x102e85f0; 0x103a3e14 */
                    break;
                case 2:
                    s_aD3DVertA[s_iNumD3DVertsA].tu = 0.0f;   /* 0x102e85f0; 0x103a3e14 */
                    s_aD3DVertA[s_iNumD3DVertsA].tv = 0.0f;   /* 0x102e85f0; 0x103a3e14 */
                    break;
                case 3:
                    s_aD3DVertA[s_iNumD3DVertsA].tu = 1.0f;   /* 0x102e85f0; 0x103a3e14 */
                    s_aD3DVertA[s_iNumD3DVertsA].tv = 0.0f;   /* 0x102e85f0; 0x103a3e14 */
                    break;
                }
            } else {
                s_aD3DVertA[s_iNumD3DVertsA].tu = 0.0f;   /* 0x102e85f0; 0x103a3e14 */
                s_aD3DVertA[s_iNumD3DVertsA].tv = 0.0f;   /* 0x102e85f0; 0x103a3e14 */
            }
        }
        s_iNumD3DVertsA++;   /* 0x103a3e14 */
    }
    s_iNumDeferred2DItemsA++;   /* 0x103a3e18 */
    return 0;
}
