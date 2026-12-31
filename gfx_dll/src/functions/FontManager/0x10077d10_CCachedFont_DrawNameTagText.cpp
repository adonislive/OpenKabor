/* 0x10077d10 CCachedFont::DrawNameTagText: draws a text, such as the name over a figure, scaled so that a single line fills the
   rectangle `place`; `depth` is only for the depth buffer. A line break moves the line it ends up by one line; the lines after the first
   are 0.85 times as large. With three lines or more, all but the last are drawn at the same height, one over the other: the DLL's own
   mistake. Flags: 8 align right, 16 center. Gives the number of lines; 0 when there is no text or no room, -1 when Direct3D refuses
   to draw. The mistakes of DrawWrappedText 0x10076fa0 with more than 1024 characters, buffers that can't be locked and too many different
   characters are here too. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

/* the body of SetDiscard 0x10073720, which the DLL has inline here too */
inline void CFontManager::SetDiscard(bool on) const
{
    discard = on;
    if (on)
        nextIndex = 0;
}

/* the body of GetWidth 0x10076500, which the DLL has inline here too */
inline int CCachedFont::GetWidth(wchar_t character) const
{
    CCachedFontGlyphNode* node = NULL;
    int width;

    if (character < glyphsByCharacter.GetCount())
        node = glyphsByCharacter[character].node;
    width = -1;
    if (node != NULL) {
        width = node->glyph.width;
    } else {
        node = GetCachedFontGlyph(character);
        if (node != NULL)
            width = node->glyph.width;
    }
    return width;
}

/* the first function of a file is laid out another way; this one was not the first */
extern inline void UNUSED_first()
{
}

int CCachedFont::DrawNameTagText(CXStr text, CXRect place, unsigned long color, unsigned short flags, float depth) const
{
    int result = -1;
    int line = 0;
    int width = place.Width();
    int x = place.left;

    if (width > 0 && text.GetLength() != 0) {
        {
            if (place.IsEmpty())
                return 0;
            bool right = (flags & 8) != 0;
            bool center = (flags & 16) != 0;
            float scaleX = (float)place.Width() / GetTextExtent(text);
            float scaleY = (float)place.Height() / GetHeight();
            ArrayClass2<SUnicodeCharLine> lines;

            lines.SetCount(1);
            lines[0].usedWidth = 0;
            lines[0].y = place.top;
            lines[0].start = 0;
            ClearCounts();
            text.SetEncoding(StringEncodingUnicode);
            for (int m = 0; m < text.GetLength(); m++) {
                wchar_t c = text.GetUnicode(m);

                GetCachedFontGlyph(c);
                if (c == L' ') {
                    if (line <= 0 || lines[line].characters.GetCount() != 0) {
                        SUnicodeCharPos character;

                        character.code = L' ';
                        character.x = x;
                        character.visible = true;
                        x += GetWidth(L' ');
                        lines[line].Add(character);
                    }
                } else if (c == L'\n') {
                    int fontHeight = GetHeight();

                    lines[line].usedWidth = x - place.left;
                    lines[line].y -= (int)((float)fontHeight * scaleY);
                    x = place.left;
                    line++;
                    lines.SetCount(line + 1);
                    lines[line].usedWidth = 0;
                    lines[line].y = place.top;
                    lines[line].start = m;
                } else {
                    SUnicodeCharPos character;

                    character.code = c;
                    character.x = x;
                    character.visible = true;
                    x += GetWidth(c);
                    lines[line].Add(character);
                }
            }
            if (lines[line].characters.GetCount() != 0)
                lines[line].usedWidth = x - place.left;
            line++;
            for (int k = 0; k < line; k++) {
                SUnicodeCharLine* at = &lines[k];
                int used;

                at->offsetX = 0;
                if (k == 0)
                    used = (int)(at->usedWidth * scaleX);
                else
                    used = (int)(at->usedWidth * (scaleX * 0.85f));
                if (center)
                    at->offsetX = (width - used) / 2;
                else if (right)
                    at->offsetX = width - used;
                for (int j = 0; j < at->characters.GetCount(); j++) {
                    AddToTextureCountNoClip(&lines, k, j);
                }
            }
            int total = textureBuffers[0].indexCount;

            for (int n = 0; n < textureBuffers.GetCount() - 1; n++) {
                STextureVertexBuffer* buffer = &textureBuffers[n];
                STextureVertexBuffer* next = &textureBuffers[n + 1];

                next->firstIndex = buffer->firstIndex + buffer->indexCount;
                total += next->indexCount;
            }
            Lock(total);
            if (lockedVertices != NULL) {
                for (int q = 0; q < line; q++) {
                    SUnicodeCharLine* at = &lines[q];
                    float lineX = (float)at->offsetX;
                    float lineY = (float)at->y;
                    float left = (float)place.left;

                    for (int j = 0; j < at->characters.GetCount(); j++) {
                        SUnicodeCharPos* character = &at->characters[j];

                        if (character->visible) {
                            if (DrawCharPieceScaled(character->code, (left + (character->x - left) * scaleX) + lineX, lineY, color, scaleX, scaleY, depth) < 0)
                                goto end;
                        }
                    }
                    if (q == 0) {
                        scaleX *= 0.85f;
                        scaleY *= 0.85f;
                    }
                }
                fontManager->UnlockVB(indicesWritten);
            }
            if (RenderWrappedText() >= 0)
                result = line;
end:
            return result;
        }
    }
    return 0;
}
