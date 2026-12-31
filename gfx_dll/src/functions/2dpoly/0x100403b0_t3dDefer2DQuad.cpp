/* 0x100403b0 t3dDefer2DQuad: a filled shape with four corners in one color that is drawn later, in front of the 3D view; the flags
   say how solid it is: 0x1040000 a quarter, 0x1080000 half, 0x10C0000 about four fifths, else all of it. Corner 2 is next to 0 and corner
   3 next to 1, not one after the other round the shape as for t3dDeferQuad. Gives 0, -1 when 4000 are waiting already. When there is no
   room for its points it is not drawn, and 0 comes back all the same. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

extern "C" int t3dDefer2DQuad(unsigned int flags, T3D_RGB* color, T3D_XYZ* quad)
{
    D3DCOLOR diffuse;

    if (s_iNumDeferred2DItems >= 4000)
        return -1;
    s_aDeferred2DItem[s_iNumDeferred2DItems].type = 3;
    s_aDeferred2DItem[s_iNumDeferred2DItems].firstVertex = s_iNumD3DVerts;
    s_aDeferred2DItem[s_iNumDeferred2DItems].texture = NULL;
    diffuse = (color->r << 16) | (color->g << 8) | color->b;
    if ((flags & 0x10C0000) == 0x10C0000)
        diffuse |= 0xCF000000;
    else if ((flags & 0x1080000) == 0x1080000)
        diffuse |= 0x7F000000;
    else if ((flags & 0x1040000) == 0x1040000)
        diffuse |= 0x3F000000;
    else
        diffuse |= 0xFF000000;
    if (s_iNumD3DVerts + 4 < 24000) {
        s_aD3DVert[s_iNumD3DVerts].x = quad[0].x;
        s_aD3DVert[s_iNumD3DVerts].y = quad[0].y;
        s_aD3DVert[s_iNumD3DVerts].z = 0.0f;
        s_aD3DVert[s_iNumD3DVerts].rhw = 1.0f;
        s_aD3DVert[s_iNumD3DVerts].color = diffuse;
        s_aD3DVert[s_iNumD3DVerts].specular = 0;
        s_aD3DVert[s_iNumD3DVerts].tu = 0.0f;
        s_aD3DVert[s_iNumD3DVerts].tv = 0.0f;
        s_iNumD3DVerts++;
        s_aD3DVert[s_iNumD3DVerts].x = quad[1].x;
        s_aD3DVert[s_iNumD3DVerts].y = quad[1].y;
        s_aD3DVert[s_iNumD3DVerts].z = 0.0f;
        s_aD3DVert[s_iNumD3DVerts].rhw = 1.0f;
        s_aD3DVert[s_iNumD3DVerts].color = diffuse;
        s_aD3DVert[s_iNumD3DVerts].specular = 0;
        s_aD3DVert[s_iNumD3DVerts].tu = 0.0f;
        s_aD3DVert[s_iNumD3DVerts].tv = 0.0f;
        s_iNumD3DVerts++;
        s_aD3DVert[s_iNumD3DVerts].x = quad[3].x;
        s_aD3DVert[s_iNumD3DVerts].y = quad[3].y;
        s_aD3DVert[s_iNumD3DVerts].z = 0.0f;
        s_aD3DVert[s_iNumD3DVerts].rhw = 1.0f;
        s_aD3DVert[s_iNumD3DVerts].color = diffuse;
        s_aD3DVert[s_iNumD3DVerts].specular = 0;
        s_aD3DVert[s_iNumD3DVerts].tu = 0.0f;
        s_aD3DVert[s_iNumD3DVerts].tv = 0.0f;
        s_iNumD3DVerts++;
        s_aD3DVert[s_iNumD3DVerts].x = quad[2].x;
        s_aD3DVert[s_iNumD3DVerts].y = quad[2].y;
        s_aD3DVert[s_iNumD3DVerts].z = 0.0f;
        s_aD3DVert[s_iNumD3DVerts].rhw = 1.0f;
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
