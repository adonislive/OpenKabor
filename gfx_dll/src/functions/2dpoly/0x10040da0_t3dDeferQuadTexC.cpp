/* 0x10040da0 t3dDeferQuadTexC: a shape with four corners, a texture and a color for each corner that is drawn later, in front of the 3D view; all of
   it at the depth of its first corner. Gives 0, -1 when 4000 are waiting already. When there is no room for its points it is not drawn, and 0 comes
   back all the same. Unlike t3dDeferLine it does not test for a depth of 0: 1 / z is infinite then. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

extern "C" int t3dDeferQuadTexC(T3D_tagBMINFO* texture, T3D_XYZ* quad, T3D_UV* coords, T3D_RGB* colors)
{
    int i;
    float z, rhw;
    D3DCOLOR diffuse;

    if (s_iNumDeferred2DItems >= 4000)
        return -1;
    s_aDeferred2DItem[s_iNumDeferred2DItems].type = 3;
    s_aDeferred2DItem[s_iNumDeferred2DItems].firstVertex = s_iNumD3DVerts;
    s_aDeferred2DItem[s_iNumDeferred2DItems].texture = texture->texture;
    z = quad[0].z;
    rhw = 1.0f / z;
    if (s_iNumD3DVerts + 4 < 24000) {
        for (i = 0; i < 4; i++) {
            diffuse = T3D_RGBA_MAKE(colors[i].r, colors[i].g, colors[i].b, colors[i].a);
            s_aD3DVert[s_iNumD3DVerts].x = quad[i].x;
            s_aD3DVert[s_iNumD3DVerts].y = quad[i].y;
            s_aD3DVert[s_iNumD3DVerts].z = z;
            s_aD3DVert[s_iNumD3DVerts].rhw = rhw;
            s_aD3DVert[s_iNumD3DVerts].color = diffuse;
            s_aD3DVert[s_iNumD3DVerts].specular = 0;
            s_aD3DVert[s_iNumD3DVerts].tu = coords[i].u;
            s_aD3DVert[s_iNumD3DVerts].tv = coords[i].v;
            s_iNumD3DVerts++;
        }
        t3dAddDeferred2DItem(1, s_iNumDeferred2DItems);
        s_iNumDeferred2DItems++;
    }
    return 0;
}
