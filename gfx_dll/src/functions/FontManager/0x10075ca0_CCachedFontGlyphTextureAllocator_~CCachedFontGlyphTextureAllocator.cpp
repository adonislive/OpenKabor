/* 0x10075ca0 CCachedFontGlyphTextureAllocator::~CCachedFontGlyphTextureAllocator: nothing of its own; the compiler adds what frees the
   list of textures. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

inline CCachedFontGlyphTextureAllocator::~CCachedFontGlyphTextureAllocator()
{
}

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
#pragma inline_depth(0)
inline void writeOut_CCachedFontGlyphTextureAllocator_destructor(CCachedFontGlyphTextureAllocator* object)
{
    object->CCachedFontGlyphTextureAllocator::~CCachedFontGlyphTextureAllocator();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_CCachedFontGlyphTextureAllocator_destructor)(CCachedFontGlyphTextureAllocator*)
    = writeOut_CCachedFontGlyphTextureAllocator_destructor;
