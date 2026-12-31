/* 0x100759f0 CCachedFont::CopyBitmapToTexture: copies the drawn character to its place in the texture: each point white, with the upper
   four bits of its brightness as alpha; one with none of them gets alpha 0 (and full red and blue). The DLL's own mistake: whether the texture
   could be locked is not tested; when it couldn't, the points go to an address that was never set. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void CCachedFont::CopyBitmapToTexture(CCachedFontGlyphTextureInfo info) const
{
    CD3DTexture8PointerNode* node = textures[info.textureNumber];

    if (node != NULL) {
        IDirect3DTexture8* texture = node->GetTexture();

        if (texture != NULL) {
            D3DLOCKED_RECT lock;

            texture->LockRect(0, &lock, NULL, 0);

            unsigned char* row = (unsigned char*)lock.pBits + lock.Pitch * info.rect.top;
            int height = charHeight;
            int width = maxCharWidth;

            for (int y = 0; y < height; y++) {
                unsigned short* to = (unsigned short*)row + info.rect.left;

                for (int x = 0; x < width; x++) {
                    unsigned char alpha = (unsigned char)(bitmapBits[y * width + x] >> 4) & 0xf;

                    if (alpha > 0)
                        *to++ = alpha << 12 | 0xfff;
                    else
                        *to++ = 0xf0f;
                }
                row += lock.Pitch;
            }
            texture->UnlockRect(0);
        }
    }
}
