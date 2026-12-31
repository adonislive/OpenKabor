/* 0x1006a820 _t3dRenderDeferredOverlay: draws one of the overlays that wait, in its real size: its one texture, or the parts that are needed of
   its six, which stand in two rows of three, 256 by 256 points each. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void _t3dRenderDeferredOverlay(int index)
{
    D3DTLVERTEX2 vertices[4];
    float uLeft, vTop, uRight, vBottom;
    int i;

    for (i = 0; i < 4; i++) {
        vertices[i].color = 0xFFFFFFFF;
        vertices[i].rhw = 1.0f;
        vertices[i].z = 0.0f;
    }
    if (g_aDeferredOverlay[index].texture) {
        vertices[0].x = (float)g_aDeferredOverlay[index].x;
        vertices[0].y = (float)g_aDeferredOverlay[index].y;
        vertices[1].x = (float)g_aDeferredOverlay[index].x + (g_aDeferredOverlay[index].part.right - g_aDeferredOverlay[index].part.left);
        vertices[1].y = (float)g_aDeferredOverlay[index].y;
        vertices[2].x = (float)g_aDeferredOverlay[index].x;
        vertices[2].y = (float)g_aDeferredOverlay[index].y + (g_aDeferredOverlay[index].part.bottom - g_aDeferredOverlay[index].part.top);
        vertices[3].x = (float)g_aDeferredOverlay[index].x + (g_aDeferredOverlay[index].part.right - g_aDeferredOverlay[index].part.left);
        vertices[3].y = (float)g_aDeferredOverlay[index].y + (g_aDeferredOverlay[index].part.bottom - g_aDeferredOverlay[index].part.top);
        uLeft = (g_aDeferredOverlay[index].part.left + 0.5f) / g_aDeferredOverlay[index].width;
        vTop = (g_aDeferredOverlay[index].part.top + 0.5f) / g_aDeferredOverlay[index].height;
        uRight = (g_aDeferredOverlay[index].part.right + 0.5f) / g_aDeferredOverlay[index].width;
        vBottom = (g_aDeferredOverlay[index].part.bottom + 0.5f) / g_aDeferredOverlay[index].height;
        vertices[0].tu = uLeft;
        vertices[0].tv = vTop;
        vertices[1].tu = uRight;
        vertices[1].tv = vTop;
        vertices[2].tu = uLeft;
        vertices[2].tv = vBottom;
        vertices[3].tu = uRight;
        vertices[3].tv = vBottom;
        _t3dgGlobals.device.pD3DDevice8->SetTexture(0, g_aDeferredOverlay[index].texture);
        _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
        _t3dgGlobals.device.pD3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, vertices, sizeof(vertices[0]));
    } else if (g_aDeferredOverlay[index].textures) {
        RECT part, inTile, tile;
        int row, column, texture;

        part = g_aDeferredOverlay[index].part;
        _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
        tile.top = 0;
        tile.bottom = 256;
        texture = 0;
        for (row = 0; row < 2; row++) {
            tile.left = 0;
            tile.right = 256;
            for (column = 0; column < 3; column++) {
                if (part.left < tile.right && part.right > tile.left && part.top < tile.bottom && part.bottom > tile.top) {
                    int x = g_aDeferredOverlay[index].x;
                    int y = g_aDeferredOverlay[index].y;

                    if (part.left < tile.left) {
                        x += tile.left - part.left;
                        inTile.left = 0;
                    } else {
                        inTile.left = part.left - tile.left;
                    }
                    if (part.right > tile.right)
                        inTile.right = 256;
                    else
                        inTile.right = part.right - tile.left;
                    if (part.top < tile.top) {
                        y += tile.top - part.top;
                        inTile.top = 0;
                    } else {
                        inTile.top = part.top - tile.top;
                    }
                    if (part.bottom > tile.bottom)
                        inTile.bottom = 256;
                    else
                        inTile.bottom = part.bottom - tile.top;
                    vertices[0].x = (float)x - 0.5f;
                    vertices[0].y = (float)y - 0.5f;
                    vertices[1].x = (float)x + (inTile.right - inTile.left) - 0.5f;
                    vertices[1].y = (float)y - 0.5f;
                    vertices[2].x = (float)x - 0.5f;
                    vertices[2].y = (float)y + (inTile.bottom - inTile.top) - 0.5f;
                    vertices[3].x = (float)x + (inTile.right - inTile.left) - 0.5f;
                    vertices[3].y = (float)y + (inTile.bottom - inTile.top) - 0.5f;
                    uLeft = inTile.left / 256.0f;
                    vTop = inTile.top / 256.0f;
                    uRight = inTile.right / 256.0f;
                    vBottom = inTile.bottom / 256.0f;
                    vertices[0].tu = uLeft;
                    vertices[0].tv = vTop;
                    vertices[1].tu = uRight;
                    vertices[1].tv = vTop;
                    vertices[2].tu = uLeft;
                    vertices[2].tv = vBottom;
                    vertices[3].tu = uRight;
                    vertices[3].tv = vBottom;
                    _t3dgGlobals.device.pD3DDevice8->SetTexture(0, g_aDeferredOverlay[index].textures[texture]);
                    _t3dgGlobals.device.pD3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, vertices, sizeof(vertices[0]));
                }
                tile.left += 256;
                tile.right += 256;
                texture++;
            }
            tile.top += 256;
            tile.bottom += 256;
        }
    }
}
