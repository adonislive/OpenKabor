/* 0x100763f0 CCachedFontGlyphList::InsertAndNew: puts a copy of a character at the end; NULL when there is no memory. Named as in the
   PPC client, Add here before. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

CCachedFontGlyphNode* CCachedFontGlyphList::InsertAndNew(CCachedFontGlyphInfo glyph)
{
    CCachedFontGlyphNode* node = new CCachedFontGlyphNode(glyph);

    if (node != NULL) {
        count++;
        Insert(node);
    }
    return node;
}
