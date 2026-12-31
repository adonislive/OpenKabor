/* 0x10075fc0 CCachedFontGlyphTextureAllocator::GetFreeTexturePiece: takes the next free place after the one given last; its
   textureNumber is -1 when there is none. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void CCachedFontGlyphTextureAllocator::GetFreeTexturePiece(CCachedFontGlyphTextureInfo* info)
{
    if (freeCount > 0) {
        for (int i = lastPlace.textureNumber; i < textures.GetCount(); i++) {
            CCachedFontGlyphTextureStatus* status = &textures[i];

            if (status != NULL) {
                for (int row = lastPlace.row; row < status->rows; row++) {
                    for (int column = lastPlace.column; column < status->columns; column++) {
                        if (!status->taken[row][column]) {
                            info->row = row;
                            info->column = column;
                            info->textureNumber = i;
                            int left = status->placeWidth * column;
                            int top = status->placeHeight * row;

                            info->rect = CXRect(left, top, left + status->placeWidth, top + status->placeHeight);
                            status->taken[row][column] = true;
                            freeCount--;
                            lastPlace = *info;
                            return;
                        }
                    }
                    lastPlace.column = 0;
                }
                lastPlace.row = 0;
            }
        }
    }
    info->textureNumber = -1;
}
