/* 0x10040820 t3dDeferQuad: a filled shape with four corners in one color that is drawn later, in front of the 3D view. Gives 0, -1 when 4000 are
   waiting already. When there is no room for its points it is not drawn, and 0 comes back all the same. Unlike t3dDeferLine it does not test for a
   depth of 0: 1 / z is infinite then. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

extern "C" int t3dDeferQuad(T3D_XYZ* quad, T3D_RGB color)
{
    int i;
    D3DCOLOR diffuse;

    if (s_iNumDeferred2DItems >= 4000)
        return -1;
    s_aDeferred2DItem[s_iNumDeferred2DItems].type = 3;
    s_aDeferred2DItem[s_iNumDeferred2DItems].firstVertex = s_iNumD3DVerts;
    s_aDeferred2DItem[s_iNumDeferred2DItems].texture = NULL;
    diffuse = T3D_RGBA_MAKE(color.r, color.g, color.b, color.a);
    if (s_iNumD3DVerts + 4 < 24000) {
        for (i = 0; i < 4; i++) {
            s_aD3DVert[s_iNumD3DVerts].x = quad[i].x;
            s_aD3DVert[s_iNumD3DVerts].y = quad[i].y;
            s_aD3DVert[s_iNumD3DVerts].z = quad[i].z;
            s_aD3DVert[s_iNumD3DVerts].rhw = 1.0f / quad[i].z;
            s_aD3DVert[s_iNumD3DVerts].color = diffuse;
            s_aD3DVert[s_iNumD3DVerts].specular = 0;
            s_aD3DVert[s_iNumD3DVerts].tu = 0.0f;
            s_aD3DVert[s_iNumD3DVerts].tv = 0.0f;
            s_iNumD3DVerts++;
        }
        t3dAddDeferred2DItem(1, s_iNumDeferred2DItems);
        s_iNumDeferred2DItems++;
    }
    return 0;
}
