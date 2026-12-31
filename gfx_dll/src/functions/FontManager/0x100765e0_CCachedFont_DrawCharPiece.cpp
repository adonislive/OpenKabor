/* 0x100765e0 CCachedFont::DrawCharPiece: puts one character, cut at the clip rectangle, into the locked buffers; x and y are its upper
   left corner on the screen. A texture is taken to be 256 points wide and high. Always gives 0, also when the character is in no texture
   and nothing was put in. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

int CCachedFont::DrawCharPiece(wchar_t character, int x, int y, CXRect clip, unsigned long color) const
{
    CCachedFontGlyphNode* node = GetCachedFontGlyph(character);

    if (node != NULL && node->glyph.inTexture) {
        STextureVertexBuffer* buffer = &textureBuffers[node->glyph.textureInfo.textureNumber];

        if (buffer != NULL) {
            FONT_D3DTLVERTEX* corners = lockedVertices;
            unsigned short* numbers = lockedIndices;
            int start = fontManager->nextIndex + buffer->firstIndex + buffer->indicesWritten;
            int first = start * 2 / 3;      /* four corners for every six numbers */

            numbers += start;
            corners += first;
            float left = (float)x;
            float top = (float)y;
            float width = (float)node->glyph.width;
            float height = (float)charHeight;
            float cutLeft = 0.0f, cutTop = 0.0f, cutRight = 0.0f, cutBottom = 0.0f;
            float clipTop = (float)clip.top;
            float clipLeft = (float)clip.left;
            float clipRight = (float)clip.right;
            float clipBottom = (float)clip.bottom;

            if (left < clipLeft)
                cutLeft = clipLeft - left;
            if (left + width > clipRight)
                cutRight = clipRight - (left + width);
            if (top < clipTop)
                cutTop = clipTop - top;
            if (top + height > clipBottom)
                cutBottom = clipBottom - (top + height);
            left -= 0.5f;
            top -= 0.5f;
            const CCachedFontGlyphTextureInfo& info = FindFontChar(character);
            float textureLeft = info.GetLeft();
            float textureTop = info.GetTop();
            float textureRight = info.GetRight();
            float textureBottom = info.GetBottom();
            float uLeft = textureLeft / 256.0f;
            float vTop = textureTop / 256.0f;
            float uRight = textureRight / 256.0f;
            float vBottom = textureBottom / 256.0f;

            width = (uRight - uLeft) * 256.0f;
            height = (vBottom - vTop) * 256.0f;

            corners[0].sx = left + cutLeft;
            corners[0].sy = top + cutTop;
            corners[0].sz = 0.0f;
            corners[0].rhw = 1.0f;
            corners[0].color = color;
            corners[0].specular = 0xff000000;
            corners[0].tu = (info.GetLeft() + cutLeft) / 256.0f;
            corners[0].tv = (info.GetTop() + cutTop) / 256.0f;
            corners[1].sx = left + width + cutRight;
            corners[1].sy = top + cutTop;
            corners[1].sz = 0.0f;
            corners[1].rhw = 1.0f;
            corners[1].color = color;
            corners[1].specular = 0xff000000;
            corners[1].tu = (info.GetRight() + cutRight) / 256.0f;
            corners[1].tv = (info.GetTop() + cutTop) / 256.0f;
            corners[2].sx = left + width + cutRight;
            corners[2].sy = top + height + cutBottom;
            corners[2].sz = 0.0f;
            corners[2].rhw = 1.0f;
            corners[2].color = color;
            corners[2].specular = 0xff000000;
            corners[2].tu = (info.GetRight() + cutRight) / 256.0f;
            corners[2].tv = (info.GetBottom() + cutBottom) / 256.0f;
            corners[3].sx = left + cutLeft;
            corners[3].sy = top + height + cutBottom;
            corners[3].sz = 0.0f;
            corners[3].rhw = 1.0f;
            corners[3].color = color;
            corners[3].specular = 0xff000000;
            corners[3].tu = (info.GetLeft() + cutLeft) / 256.0f;
            corners[3].tv = (info.GetBottom() + cutBottom) / 256.0f;
            numbers[0] = first;
            numbers[1] = first + 1;
            numbers[2] = first + 2;
            numbers[3] = first;
            numbers[4] = first + 2;
            numbers[5] = first + 3;
            indicesWritten += 6;
            buffer->indicesWritten += 6;
        }
    }
    return 0;
}
