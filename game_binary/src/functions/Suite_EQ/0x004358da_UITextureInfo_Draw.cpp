#include "EQGfx_Dx8.h"   // t3dDeferQuadTexC
#include "CEQSuiteTextureLoader.h"
#include "CUITextureInfo.h"
// 0x004358da UITextureInfo_Draw
// Mac (__Z18UITextureInfo_DrawPK14CUITextureInfo6CXRectS2_S2_PmS3_) and PPC (UITextureInfo_Draw__FPC14CUITextureInfo...);
// the file was adjustColorAlphaAndRender_or_renderTexturedQuadWithClipping. One of the Suite_EQ module's free functions.
// TEXV(1)/TEXU(1) in reversed source order (twin 0x00435ba8 writes
//      texCoords[3] before texCoords[2] in the analogous block)
#pragma optimize("y", off)

#include "EQMisc.h"   // g_DrawHandler
class CEQSuiteTextureLoader; extern "C" CEQSuiteTextureLoader g_0x00630398;

struct CXRect_and {   // definer's declaration (?Intersect@CXRect_and@@QBE?AU1@U1@@Z, 0x00437651; its fields as the definer declares them)
    int Left;
    int Top;
    int Right;
    int Bottom;
    CXRect_and Intersect(CXRect_and other) const;   // 0x00437651
};
struct CXRect_acr {
    int Left, Top, Right, Bottom;
    CXRect_acr Intersect(CXRect_acr other) const;   // 0x00437651
};

extern "C" int __cdecl ToVertexColor(int color);   // 0x004357e0

extern "C" int __cdecl UITextureInfo_Draw(CUITextureInfo* texture,   // 0x004358da
                                    CXRect_acr srcRect,
                                    CXRect_acr destRect,
                                    CXRect_acr clipRect,
                                    int* vertexColorData,
                                    int extraFlag)
{
    struct { float x, y, z; } positions[4];
    float texcoords[8];
#define TEXU(i) texcoords[(i)*2]
#define TEXV(i) texcoords[(i)*2+1]
    int colors[4];
    int renderContextHandle;
    struct { int Width, Height; } texDim;
#define textureWidth  texDim.Width
#define textureHeight texDim.Height
    CUITextureInfo* tex = texture;
    float destLeft;
    float destTop, destWidth, destHeight;
    float srcWidth, srcHeight;
    float clipB, clipR, clipT, clipL;
    float offLeft, offTop, offRight, offBottom;
    float u0, u1, v1;
    float v0;
    float x0, y, t;
    double yd;
    int c1;

    if (texture == 0)
        return 0;

    textureWidth  = tex->Width;
    textureHeight = tex->Height;
    if (tex->TextureSlot == -1)
        g_DrawHandler.CreateTexture(*tex); // 0x00630398; 0x004196a0
    renderContextHandle = g_DrawHandler.GetTexture(*tex); // 0x00630398; 0x00419941

    if (textureWidth != 0 && textureHeight != 0 && renderContextHandle != 0)
    {
    destLeft   = (float)destRect.Left;
    destTop    = (float)destRect.Top;
    float texW = (float)textureWidth;
    float texH = (float)textureHeight;
    destWidth  = (float)(destRect.Right - destRect.Left);
    destHeight = (float)(destRect.Bottom - destRect.Top);
    srcWidth   = (float)(srcRect.Right - srcRect.Left);
    srcHeight  = (float)(srcRect.Bottom - srcRect.Top);

    offLeft   = 0.0f;
    offTop    = 0.0f;
    offRight  = 0.0f;
    offBottom = 0.0f;

    clipT = (float)clipRect.Top;
    clipL = (float)clipRect.Left;
    clipR = (float)clipRect.Right;
    clipB = (float)clipRect.Bottom;

    CXRect_and intersection = ((const CXRect_and*)&destRect)->Intersect(*(CXRect_and*)&clipRect);   // 0x00437651 (direct: the result built in place, as the original)

    if (intersection.Right - intersection.Left != 0 || intersection.Bottom - intersection.Top != 0)
    {
    if (destLeft < clipL)
        offLeft = clipL - destLeft;
    if (destLeft + destWidth > clipR)
        offRight = clipR - (destLeft + destWidth);
    if (destTop < clipT)
        offTop = clipT - destTop;
    if (destHeight + destTop > clipB)
        offBottom = clipB - (destHeight + destTop);

    destLeft -= 0.5f;   // 0x005e60ec
    destTop  -= 0.5f;   // 0x005e60ec

    u1 = (float)(((double)offRight / destWidth * srcWidth + srcRect.Right) / texW);
    u0 = (offLeft / destWidth * srcWidth + srcRect.Left) / texW;
    v0 = (offTop / destHeight * srcHeight + srcRect.Top) / texH;
    v1 = (offBottom / destHeight * srcHeight + srcRect.Bottom) / texH;

    positions[0].x = x0 = offLeft + destLeft;
    positions[0].y = offTop + destTop;
    positions[0].z = 1.0f;
    colors[0] = ToVertexColor(vertexColorData[0]);   // 0x004357e0

    TEXU(0) = u0;
    TEXV(0) = v0;
    t = offRight;
    t += destWidth;
    t += destLeft;
    positions[1].y = offTop + destTop;
    positions[1].x = t;
    positions[1].z = 1.0f;
    yd = offBottom;
    c1 = ToVertexColor(vertexColorData[1]);   // 0x004357e0

    colors[1] = c1;
    yd += destHeight;
    TEXU(1) = u1;
    TEXV(1) = v0;
    positions[2].x = t;
    yd += destTop;
    y = (float)yd;
    positions[2].y = y;
    positions[2].z = 1.0f;
    colors[2] = ToVertexColor(vertexColorData[2]);   // 0x004357e0

    TEXU(2) = u1;
    TEXV(2) = v1;
    positions[3].x = x0;
    positions[3].y = y;
    positions[3].z = 1.0f;
    colors[3] = ToVertexColor(vertexColorData[3]);   // 0x004357e0

    TEXU(3) = u0;
    TEXV(3) = v1;

    t3dDeferQuadTexC(renderContextHandle, (float*)positions, (float*)texcoords, colors);   // 0x007f9908
    }
    }
    return 0;
}

#pragma optimize("", on)


