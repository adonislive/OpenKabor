/* 0x10076fa0 CCachedFont::DrawWrappedText: breaks a text into lines inside the rectangle `place` and draws what is inside `clip`. The
   first line starts `start` points from the left. Flags: 1 stop where a line is full instead of going on in the next, 2 only count the
   lines, 4 with 1: end a text that is cut with three dots, 8 align right, 16 center, 32 center from top to bottom. Gives the number of
   lines; 0 when there is no text or no room, -1 when Direct3D refuses to draw. A character wider than the rectangle ends the text.
   The DLL's own mistakes: when a word no longer fits and there are 1000 lines or more, the text ends there, but one line that was never made is
   counted and worked on as well; that one is empty and draws nothing, only when the lines made are a multiple of 32 (1024 or more) it lies outside
   the list's memory. More than 1024 characters to draw are written past the end of the buffers. When the buffers can't be locked, what they
   held before is drawn. And when a text has more different characters than the font's textures have places, some of them are missing and others
   show the wrong one, because they take each other's places. */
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

int CCachedFont::DrawWrappedText(CXStr text, CXRect place, CXRect clip, unsigned long color, unsigned short flags, int start) const
{
    int result = -1;
    int width = place.Width();
    int space = -1;
    int x = place.left + start;
    int y = place.top;
    int line = 0;
    bool cut = (flags & 4) != 0;
    bool count = (flags & 2) != 0;
    bool single = (flags & 1) != 0;
    bool right = (flags & 8) != 0;
    bool center = (flags & 16) != 0;
    bool dots = false;

    if ((flags & 32) && !count) {
        int number = DrawWrappedText(text, place, clip, color, flags | 2, start);
        int used = number * GetHeight();
        int over = (place.bottom - used - y) / 2;

        if (over > 0)
            y += over;
    }
    if (width > 0 && text.GetLength() != 0) {
        if (clip.IsEmpty())
            return 0;
        ArrayClass2<SUnicodeCharLine> lines;
        int i;
        int hr;

        lines.SetCount(1);
        lines[0].usedWidth = 0;
        lines[0].y = y;
        lines[0].start = 0;
        ClearCounts();
        text.SetEncoding(StringEncodingUnicode);
        i = 0;
        int number = 1;

        for (; i < text.GetLength(); i++) {
            wchar_t c = text.GetUnicode(i);

            GetCachedFontGlyph(c);
            if (c == L' ') {
                SUnicodeCharPos character;

                character.Set(L' ', x, true);
                x += GetWidth(L' ');
                if (x < place.right) {
                    lines[line].Add(character);
                } else {
                    lines[line].usedWidth = character.x - place.left;
                    if (single) {
                        dots = cut;
                        break;
                    }
                    x = place.left;
                    line++;
                    number++;
                    y += GetHeight();
                    lines.SetCount(number);
                    lines[line].usedWidth = 0;
                    lines[line].y = y;
                    lines[line].start = i;
                }
                space = i;
            } else if (c == L'\n') {
                space = i;
                lines[line].usedWidth = x - place.left;
                x = place.left;
                line++;
                number++;
                y += GetHeight();
                lines.SetCount(number);
                lines[line].usedWidth = 0;
                lines[line].y = y;
                lines[line].start = i;
            } else {
                SUnicodeCharPos character;

                character.Set(c, x, true);
                int wide = GetWidth(c);

                x += wide;
                if (x <= place.right) {
                    lines[line].Add(character);
                } else {
                    if (!single) {
                        if (lines[line].characters.GetCount() == 0 && wide > width) {
                            lines[line].usedWidth = 0;
                            break;
                        }
                        if (lines[line].start < space) {
                            int n = i - space;
                            int end = 0;

                            for (; n != 0; n--) {
                                end = lines[line].characters[lines[line].characters.GetCount() - 1].x;
                                lines[line].RemoveLast();
                            }
                            i = space;
                            lines[line].usedWidth = end - place.left;
                        } else {
                            i--;
                            lines[line].usedWidth = character.x - place.left;
                        }
                        x = place.left;
                        line++;
                        number++;
                        y += GetHeight();
                        if (number >= 1001)
                            break;
                        lines.SetCount(number);
                        lines[line].usedWidth = 0;
                        lines[line].y = y;
                        lines[line].start = i;
                    } else {
                        lines[line].usedWidth = x - place.left;
                        dots = cut;
                        break;
                    }
                }
            }
        }
        if (lines[line].characters.GetCount() != 0)
            lines[line].usedWidth = x - place.left;
        if (dots) {
            if (lines[line].characters.GetCount() > 1) {
                x = lines[line].characters[lines[line].characters.GetCount() - 2].x;
                lines[line].RemoveLast();
                lines[line].RemoveLast();
            } else if (lines[line].characters.GetCount() == 1) {
                x = lines[line].characters[0].x;
                lines[line].RemoveLast();
            }
            SUnicodeCharPos character;

            character.code = L'.';
            character.visible = true;
            for (i = 0; i < 3; i++) {
                character.x = x;
                x += GetWidth(L'.');
                lines[line].Add(character);
            }
            lines[line].usedWidth = x - place.left;
        }
        line++;
        if (!count) {
            for (i = 0; i < line; i++) {
                SUnicodeCharLine* at = &lines[i];
                at->Align(width, center, right);
                for (int j = 0; j < at->characters.GetCount(); j++)
                    AddToTextureCount(&lines, i, j, clip);
            }
            int total = textureBuffers[0].indexCount;

            for (i = 0; i < textureBuffers.GetCount() - 1; i++) {
                STextureVertexBuffer* buffer = &textureBuffers[i];
                STextureVertexBuffer* next = &textureBuffers[i + 1];

                next->firstIndex = buffer->firstIndex + buffer->indexCount;
                total += next->indexCount;
            }
            Lock(total);
            if (lockedVertices != NULL) {
                for (int m = 0; m < line; m++) {
                    SUnicodeCharLine* at = &lines[m];
                    int lineX = at->offsetX;

                    for (int j = 0; j < at->characters.GetCount(); j++) {
                        SUnicodeCharPos* character = &at->characters[j];

                        if (character->visible) {
                            hr = DrawCharPiece(character->code, character->x + lineX, at->y, clip, color);
                            if (hr < 0)
                                goto end;
                        }
                    }
                }
                fontManager->UnlockVB(indicesWritten);
            }
            hr = RenderWrappedText();
            if (hr < 0)
                goto end;
        }
        result = line;
end:
        return result;
    }
    return 0;
}
