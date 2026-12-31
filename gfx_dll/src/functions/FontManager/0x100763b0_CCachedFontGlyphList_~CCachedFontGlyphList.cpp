/* 0x100763b0 CCachedFontGlyphList::~CCachedFontGlyphList: frees the characters; the body is in FontManager.h. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
#pragma inline_depth(0)
inline void writeOut_CCachedFontGlyphList_destructor(CCachedFontGlyphList* object)
{
    object->CCachedFontGlyphList::~CCachedFontGlyphList();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_CCachedFontGlyphList_destructor)(CCachedFontGlyphList*) = writeOut_CCachedFontGlyphList_destructor;
