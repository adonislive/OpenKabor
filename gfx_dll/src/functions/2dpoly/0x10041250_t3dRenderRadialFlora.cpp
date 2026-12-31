/* 0x10041250 _t3dRenderRadialFlora: hands the grass around the place to the card, in the scene's ambient light and 0.15 more, the more
   see-through the further away, at most 3000 pieces; only when the card turns points itself. Where a piece is too far along y alone, the
   next 64 are left out too. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

extern "C" void _t3dRenderRadialFlora(T3D_RENDERCONTEXT* context)
{
    T3DFloraObject* flora;
    D3DCOLOR color;
    int r, g, b;
    int i;
    int count;
    int alpha;
    float x, y, ySquared, distanceSquared;

    if (!g_bUseTnL)
        return;
    convertFloatToInt((context->ambientRed + 0.15f) * 255.0f, &r);
    convertFloatToInt((context->ambientGreen + 0.15f) * 255.0f, &g);
    convertFloatToInt((context->ambientBlue + 0.15f) * 255.0f, &b);
    if (r > 255)
        r = 255;
    if (g > 255)
        g = 255;
    if (b > 255)
        b = 255;
    color = (r << 16) | (g << 8) | b;
    if (!g_pFloraObjects)
        return;
    count = 0;
    for (i = 0; i < g_iFloraCount; i++) {
        flora = &g_pFloraObjects[i];
        if (flora->texture) {
            x = flora->corners[0].x - g_fFloraCenterX;
            y = flora->corners[0].y - g_fFloraCenterY;
            ySquared = y * y;
            distanceSquared = x * x + ySquared;
            if (distanceSquared < g_fFloraRadiusSquared) {
                alpha = (int)(distanceSquared / (g_fFloraRadiusSquared * (1.0f / 255.0f)));
                if (alpha <= 254) {
                    if (alpha < 20)
                        alpha = 20;
                    _t3dDeferPolys(5 /* a plant */, context, flora->texture, NULL, 0, 1, 0, 0, 0xFF000000, 0, ((255 - alpha) << 24) | color, flora->corners);
                }
                count++;
            }
            if (ySquared > g_fFloraRadiusSquared)
                i += 64;
        }
        if (count >= 3000)
            break;
    }
}
