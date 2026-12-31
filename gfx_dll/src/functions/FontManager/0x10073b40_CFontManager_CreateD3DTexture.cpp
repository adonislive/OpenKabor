/* 0x10073b40 CFontManager::CreateD3DTexture: makes a texture for characters, `size` points wide and high, with four bits each for alpha,
   red, green and blue, and puts it on the list; NULL without a device. While there are 36 textures or more, the font used longest ago
   goes, with its textures. The DLL's own mistake: whether Direct3D made the texture is not tested, and without one a
   pointer that was never set goes on the list. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

/* the body of DeleteCachedFont 0x10073ad0, which the DLL has inline here too */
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

CD3DTexture8PointerNode* CFontManager::CreateD3DTexture(int size) const
{
    IDirect3DTexture8* texture;

    while (textures.count >= 36)
        DeleteCachedFont(fonts.first);
    if (d3dDevice != NULL) {
        d3dDevice->CreateTexture(size, size, 1, 0, D3DFMT_A4R4G4B4, D3DPOOL_MANAGED, &texture);
        return textures.InsertAndNew(texture);
    }
    return NULL;
}
