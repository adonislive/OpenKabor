/* 0x10075080 CCachedFont::~CCachedFont: gives back its drawing context, font, bitmap and textures. The loop over the textures takes only
   every second one off the allocator's list, because the rest moves up each time; the allocator goes right after it. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

/* functions without a copy of their own in the DLL: the compiler built them into the destructor. In FontManager.h they would make every
   file with that header ask for the vector destructor helper, and the C library's order would change */
inline void CCachedFont::ReleaseAllTextures()
{
    for (int i = 0; i < textures.GetCount(); i++) {
        CD3DTexture8PointerNode* texture = textures[i];

        fontManager->ReleaseD3DTexture(texture);
        textureAllocator.textures.DeleteElement(i);
    }
    textures.SetCount(0);
    textureBuffers.SetCount(textures.GetCount());
}

inline void CCachedFont::ReleaseAllResources()
{
    SelectObject(characterDC, oldFont);
    SelectObject(characterDC, oldBitmap);
    DeleteObject(fontHandle);
    DeleteObject(bitmap);
    DeleteObject(characterDC);
    ReleaseAllTextures();
}

/* the body of the destructor 0x10075ca0, which the DLL has inline here too */
inline CCachedFontGlyphTextureAllocator::~CCachedFontGlyphTextureAllocator()
{
}

CCachedFont::~CCachedFont()
{
    ReleaseAllResources();
}
