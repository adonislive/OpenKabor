/* 0x10040b40 t3dDeferRectC: the outline of a rectangle with a color for each corner that is drawn later, in front of the 3D view. The last point,
   back at the first corner, has the color of the fourth: the DLL's own mistake. Gives 0, -1 when 4000 are waiting already. When there is no room for
   its points it is not drawn, and 0 comes back all the same. Unlike t3dDeferLine it does not test for a depth of 0: 1 / z is infinite then. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

extern "C" int t3dDeferRectC(T3D_XYZ* rect, T3D_RGB* colors)
{
    int i;
    D3DCOLOR diffuse;

    if (s_iNumDeferred2DItems >= 4000)
        return -1;
    s_aDeferred2DItem[s_iNumDeferred2DItems].type = 2;
    s_aDeferred2DItem[s_iNumDeferred2DItems].firstVertex = s_iNumD3DVerts;
    s_aDeferred2DItem[s_iNumDeferred2DItems].texture = NULL;
    if (s_iNumD3DVerts + 5 < 24000) {
        for (i = 0; i < 4; i++) {
            diffuse = T3D_RGBA_MAKE(colors[i].r, colors[i].g, colors[i].b, colors[i].a);
            s_aD3DVert[s_iNumD3DVerts].x = rect[i].x;
            s_aD3DVert[s_iNumD3DVerts].y = rect[i].y;
            s_aD3DVert[s_iNumD3DVerts].z = rect[i].z;
            s_aD3DVert[s_iNumD3DVerts].rhw = 1.0f / rect[i].z;
            s_aD3DVert[s_iNumD3DVerts].color = diffuse;
            s_aD3DVert[s_iNumD3DVerts].specular = 0;
            s_aD3DVert[s_iNumD3DVerts].tu = 0.0f;
            s_aD3DVert[s_iNumD3DVerts].tv = 0.0f;
            s_iNumD3DVerts++;
        }
        s_aD3DVert[s_iNumD3DVerts].x = rect[0].x;       /* back to the first corner */
        s_aD3DVert[s_iNumD3DVerts].y = rect[0].y;
        s_aD3DVert[s_iNumD3DVerts].z = rect[0].z;
        s_aD3DVert[s_iNumD3DVerts].rhw = 1.0f / rect[0].z;
        s_aD3DVert[s_iNumD3DVerts].color = diffuse;
        s_aD3DVert[s_iNumD3DVerts].specular = 0;
        s_aD3DVert[s_iNumD3DVerts].tu = 0.0f;
        s_aD3DVert[s_iNumD3DVerts].tv = 0.0f;
        s_iNumD3DVerts++;
        t3dAddDeferred2DItem(1, s_iNumDeferred2DItems);
        s_iNumDeferred2DItems++;
    }
    return 0;
}
