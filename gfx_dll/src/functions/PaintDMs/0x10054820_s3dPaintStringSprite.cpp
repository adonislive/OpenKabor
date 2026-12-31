/* 0x10054820 s3dPaintStringSprite (named as in the Mac and PPC clients, renderNameTag here before): draws the string sprite that is
   being drawn (context->sprite) above a part's place, lift + 1 higher, when it is in view: through the font manager when there is one
   (in the game's font number 5, at most half the view wide), else each character as a square of the font's texture. Nearer than
   invMaxScaleFactor it is made smaller with the distance, so that it grows no more on the screen. Its color is its tint in the context's
   ambient light made 0.4 brighter. A sprite with bYonClip has a far limit of its own (yonClipDistance) when that is nearer than the view's.
   Always gives 0. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
#include "S3dfontt.h"
#include "Renderinfo.h"

extern "C" int t3dDeferCachedNameTagTextW(EFontStyles style, CXStr text, CXRect place, unsigned long color, float depth);   /* 0x10070a00 */

extern "C" int s3dPaintStringSprite(T3DPlacement* place, T3D_RENDERCONTEXT* context, float lift)
{
    S3D_STRINGSPRITE* sprite = (S3D_STRINGSPRITE*)context->sprite;
    S3D_FONTTEXTURE* font;
    double wx = context->minusCameraX + place->position.x;
    double wy = context->minusCameraY + place->position.y;
    double wz = (double)context->minusCameraZ + place->position.z;     /* the cast places the sprite load as the DLL does */
    float ex = context->worldToEye[0][0] * wx + context->worldToEye[1][0] * wy + context->worldToEye[2][0] * wz;
    float ey = (float)(context->worldToEye[0][1] * wx + context->worldToEye[1][1] * wy + context->worldToEye[2][1] * wz) + lift + 1.0f;
    float ez = context->worldToEye[0][2] * wx + context->worldToEye[1][2] * wy + context->worldToEye[2][2] * wz;
    float farZ;
    float scale;
    float radius;
    unsigned int method;
    float red, green, blue;
    int r, g, b;
    float sx, sy, t;
    float halfW, halfH;
    float left, top;
    void* bitmap;
    T3D_RENDERINFO renderInfo;                /* at function scope: the DLL's store order */

    if (sprite->bYonClip && sprite->yonClipDistance < context->farZ)
        farZ = sprite->yonClipDistance;
    else
        farZ = context->farZ;
    if (ez <= 0.0f)
        return 0;
    if (ez < sprite->invMaxScaleFactor) {
        scale = sprite->maxScaleFactor / (1.0f / ez);
        radius = scale * sprite->radius;
    } else {
        scale = 1.0f;
        radius = sprite->radius;
    }
    if (!s3dSetStringSpriteClipFlags(context, ex, ey, ez, farZ, radius))
        return 0;

    ex *= context->cotangentX;
    ey *= context->cotangentY;
    font = sprite->font;
    method = sprite->renderMethod;
    if (method & 0x80000000)
        method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
    method = method & ~0x00200040 | 0x40000000;

    red = context->ambientRed + 0.4f;
    green = context->ambientGreen + 0.4f;
    blue = context->ambientBlue + 0.4f;
    convertFloatToInt(red * 255.0f, &r);
    convertFloatToInt(green * 255.0f, &g);
    convertFloatToInt(blue * 255.0f, &b);
    if (r & 0xFFFFFF00)
        r = 0xFF;
    if (g & 0xFFFFFF00)
        g = 0xFF;
    if (b & 0xFFFFFF00)
        b = 0xFF;
    r = sprite->tint.r * r >> 8;
    g = sprite->tint.g * g >> 8;
    b = sprite->tint.b * b >> 8;

    bitmap = *font->bitmap;
    sx = scale * context->cotangentX;
    sx *= sprite->scale;
    t = context->cotangentY;                 /* two statements: the DLL's operand order */
    t *= sprite->scale;
    sy = t * scale;
    halfW = sx * _t3dgGlobals.intToFloat[sprite->width] * 0.5f;
    halfH = sy * _t3dgGlobals.intToFloat[sprite->height] * 0.5f;
    left = ex - halfW;
    top = ey + halfH;
    if (scale != 1.0f)
        top -= t * _t3dgGlobals.intToFloat[sprite->height] * 0.5f - halfH;

    if (g_pFontManager) {   /* 0x10646550 */
        float scaleX = context->scaleX;
        float scaleY = context->scaleY;
        float centerX = scaleX + context->left;
        float centerY = scaleY + context->top;
        float scaleZ = context->scaleZ;
        float depth;
        float inv;
        float nearZ;                        /* inv and nearZ declared last: the DLL's operand orders */

        inv = 1.0f / ez;
        nearZ = context->nearZ;
        depth = scaleZ - nearZ * inv * scaleZ;
        CXRect rect((int)(left * inv * scaleX + centerX), (int)(centerY - top * inv * scaleY),
                    (int)((left + halfW * 2) * inv * scaleX + centerX), (int)(centerY - (top - halfH * 2) * inv * scaleY));
        unsigned long color = D3DCOLOR_XRGB(r, g, b);

        if ((float)rect.Width() > context->scaleX) {
            int shift = rect.Width() / 2;
            shift -= (int)(context->scaleX * 0.5f);
            rect.left += shift;
            rect.right -= shift;
        }
        t3dDeferCachedNameTagTextW((EFontStyles)5, CXStr(sprite->text), rect, color, depth);
    } else {
        unsigned char* text;
        float charH;
        unsigned int first;

        renderInfo.type = 0x37;
        renderInfo.simpleSprite = (T3D_OBJECT*)bitmap;
        renderInfo.twoSided = 0;
        renderInfo.kind = 0;
        renderInfo.ambientScaler = 1.0f;
        renderInfo.constantIntensity = 1.0f;
        renderInfo.pen = 0;
        text = (unsigned char*)sprite->text;
        charH = sy * _t3dgGlobals.intToFloat[font->height];
        first = font->firstChar;
        for (; *text; text++) {
            int index = *text - first;
            float right;
            float charW = sx * _t3dgGlobals.intToFloat[font->charWidths[index]];
            T3DPoint* point = context->clipVertA;
            float bottom = top - charH;

            point->x = left;
            point->y = bottom;
            point->z = ez;
            point->u = font->upperLeft[index].u;
            point->v = font->lowerRight[index].v;
            point->r = r;
            point->g = g;
            point->b = b;
            point++;
            point->x = left;
            point->y = top;
            point->z = ez;
            point->u = font->upperLeft[index].u;
            point->v = font->upperLeft[index].v;
            point->r = r;
            point->g = g;
            point->b = b;
            point++;
            right = left + charW;
            point->x = right;
            point->y = top;
            point->z = ez;
            point->u = font->lowerRight[index].u;
            point->v = font->upperLeft[index].v;
            point->r = r;
            point->g = g;
            point->b = b;
            point++;
            point->x = right;
            point->y = bottom;
            point->z = ez;
            point->u = font->lowerRight[index].u;
            point->v = font->lowerRight[index].v;
            point->r = r;
            point->g = g;
            point->b = b;
            t3dDeferPolygon(context, NULL, 4, &renderInfo, method);
            left = right;
        }
    }
    return 0;
}
