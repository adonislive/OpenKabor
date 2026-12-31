/* 0x100762a0 CCachedFontList::~CCachedFontList: frees the nodes, but not their fonts; the body is in FontManager.h. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
#pragma inline_depth(0)
inline void writeOut_CCachedFontList_destructor(CCachedFontList* object)
{
    object->CCachedFontList::~CCachedFontList();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_CCachedFontList_destructor)(CCachedFontList*) = writeOut_CCachedFontList_destructor;
