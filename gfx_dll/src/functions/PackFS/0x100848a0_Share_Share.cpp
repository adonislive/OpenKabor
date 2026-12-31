// COMPILE_FLAGS: /O2 /GR
// The same code as eqgame 0x00567370 (functions/SharedPointer/0x00567370_SharedPointer_SharedPointer.cpp).
// 0x100848a0 Share<T>::Share(T*) for the map of the files in a pack: makes the holder that counts the users, with one user; NULL stays NULL.
// The body is in Share.h.
#define SHARE_H_PATH "C:\\eq\\FFCREATE2\\ff\\share.h"   // 0x100f9a50
#include "Share.h"

// Inline, so that it is expanded in the constructor, as in the DLL. It brings the holder's vtable, 0x100c780c.
template<>
inline Share<StdFileMap>::SharedT::SharedT(StdFileMap* pNewT)
    : object(pNewT)
{
}

// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
#pragma inline_depth(0)
inline Share<StdFileMap> writeOut_Share_Share(StdFileMap* pNewT)
{
    return Share<StdFileMap>(pNewT);
}
#pragma inline_depth()
__declspec(selectany) Share<StdFileMap> (*g_writeOut_Share_Share)(StdFileMap*) = writeOut_Share_Share;
