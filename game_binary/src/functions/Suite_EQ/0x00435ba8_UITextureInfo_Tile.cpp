#include "CEQSuiteTextureLoader.h"
#include "CUITextureInfo.h"

// 0x00435ba8 UITextureInfo_Tile
// Mac's name (__Z18UITextureInfo_TilePK14CUITextureInfo6CXRectPmS3_) and PPC's; ours: renderTexturedQuad. One of the
// Suite_EQ module's free functions.
// textureHeight and the x1-0.5 copy are ONE variable (vc.xc) -- they share [ebp-0xc]
// in the original; the 2-member struct still forces y1-0.5 (vc.yc) to a negative slot.

extern "C" unsigned int __cdecl ToVertexColor(unsigned int color);   // 0x004357e0


#include "EQMisc.h"   // g_DrawHandler
class CEQSuiteTextureLoader; extern "C" CEQSuiteTextureLoader g_0x00630398;

#include "EQGfx_Dx8.h"   // t3dDeferQuadTexC

extern "C" int __cdecl UITextureInfo_Tile(const CUITextureInfo* textureObject, int x1, int y1, int x2, int y2, int* colorData)   // 0x00435ba8; CUITextureInfo::Tile's worker
{
    float vertices[12];
    float texCoords[8];
    int colors[4];
    struct { int w; float xc; float yc; } vc;
    int renderContext;

    if (textureObject != 0) {
        vc.w = textureObject->Width;
        *(int*)&vc.xc = textureObject->Height;   // the height shares vc.xc's slot (see the note at the top)
        if (textureObject->TextureSlot == -1) {
            g_DrawHandler.CreateTexture(*textureObject); // 0x00630398; 0x004196a0
        }
        renderContext = g_DrawHandler.GetTexture(*textureObject); // 0x00630398; 0x00419941
        if (vc.w != 0 && *(int*)&vc.xc != 0 && renderContext != 0) {
            float widthRatio;
            float heightRatio;
            int* cd = colorData;
            widthRatio = (float)(x2 - x1) / (float)vc.w;
            heightRatio = (float)(y2 - y1) / (float)*(int*)&vc.xc;

            vc.xc = (float)x1 - 0.5f;
            vertices[0] = vc.xc;
            vc.yc = (float)y1 - 0.5f;
            vertices[1] = vc.yc;
            vertices[2] = 1.0f;
            colors[0] = (int)ToVertexColor(cd[0]);   // 0x004357e0

            texCoords[0] = 0.0f;
            texCoords[1] = 0.0f;
            vertices[4] = vc.yc;
            *(float*)&colorData = (float)x2 - 0.5f;
            vertices[3] = *(float*)&colorData;
            vertices[5] = 1.0f;
            colors[1] = (int)ToVertexColor(cd[1]);   // 0x004357e0

            texCoords[3] = 0.0f;
            texCoords[2] = widthRatio;
            vertices[6] = *(float*)&colorData;
            *(float*)&colorData = (float)y2 - 0.5f;
            vertices[7] = *(float*)&colorData;
            vertices[8] = 1.0f;
            colors[2] = (int)ToVertexColor(cd[2]);   // 0x004357e0

            texCoords[4] = widthRatio;
            texCoords[5] = heightRatio;
            vertices[9] = vc.xc;
            vertices[10] = *(float*)&colorData;
            vertices[11] = 1.0f;
            colors[3] = (int)ToVertexColor(cd[3]);   // 0x004357e0

            texCoords[7] = heightRatio;
            texCoords[6] = 0.0f;
            t3dDeferQuadTexC(renderContext, vertices, texCoords, colors);   // 0x007f9908
        }
    }
    return 0;
}
