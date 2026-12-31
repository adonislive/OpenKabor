/* 0x10075d10 CCachedFontGlyphTextureAllocator::AddTexture: divides a new texture into places of `width` by `height` points, as many as
   fit, all free. A texture with this number that is there already stays as it is. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void CCachedFontGlyphTextureAllocator::AddTexture(unsigned int number, int size, int width, int height)
{
    int i;

    for (i = 0; i < textures.GetCount(); i++)
        if (number == textures[i].number)
            return;

    CCachedFontGlyphTextureStatus status;

    status.number = number;

    int rows = size / height;

    status.rows = rows;

    int columns = size / width;

    status.columns = columns;
    status.placeWidth = width;
    status.placeHeight = height;
    placeCount += rows * columns;
    freeCount += rows * columns;
    status.taken.SetCount(rows);
    for (i = 0; i < rows; i++) {
        status.taken[i].SetCount(columns);
        for (int j = 0; j < columns; j++)
            status.taken[i][j] = false;
    }
    textures.AddElement(status);
}
