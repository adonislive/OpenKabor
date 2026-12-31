/* 0x10073480 CFontManager::~CFontManager: releases the buffers, all fonts with their textures, the two drawing contexts and the textures
   left. The DLL's own mistake: when Init 0x10073640 has failed there is no table of fonts, and reading its first entry here crashes. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

#define SAFE_RELEASE(p) { if (p) { (p)->Release(); (p) = NULL; } }

/* the body of ReleaseVertexBuffer 0x100737f0, which the DLL has inline here too */
inline int CFontManager::ReleaseVertexBuffer()
{
    SAFE_RELEASE(indexBuffer);
    SAFE_RELEASE(vertexBuffer);
    return 0;
}

inline void CFontManager::ReleaseD3DTexture(CD3DTexture8PointerNode* node) const
{
    if (node != NULL) {
        SAFE_RELEASE(node->texture);
        textures.Delete(node);
    }
}

inline void CFontManager::DeleteCachedFont(CCachedFontNode* node) const
{
    if (node != NULL) {
        CCachedFont* font = node->font;

        if (font != NULL) {
            logFonts[font->logFontNumber].fontNode = NULL;
            fonts.Delete(node);
            delete font;
        }
    }
}

CFontManager::~CFontManager()
{
    Release();
    while (textures.first != NULL)
        ReleaseD3DTexture(textures.first);
}
