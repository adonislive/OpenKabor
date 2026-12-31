/* 0x100761b0 CD3DTexture8PointerList::~CD3DTexture8PointerList: frees the nodes, but does not release their textures; the body is in
   FontManager.h. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
#pragma inline_depth(0)
inline void writeOut_CD3DTexture8PointerList_destructor(CD3DTexture8PointerList* object)
{
    object->CD3DTexture8PointerList::~CD3DTexture8PointerList();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_CD3DTexture8PointerList_destructor)(CD3DTexture8PointerList*) = writeOut_CD3DTexture8PointerList_destructor;
