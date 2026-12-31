#include "SharedArray.h"

// 0x1000aa80 -- the assignment of SharedArray<char>: gives up the array it had and shares other's from now on; the characters are not copied. The
// same code as eqgfx 0x1002a710 and eqgame 0x004d6ac6.
// Inline, as in addFileSystem 0x10011a90: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the
// compiler write it out; the linker drops the pointer.
template<>
inline SharedArray<char>& SharedArray<char>::operator=(SharedArray<char> other)
{
    if (&other == this)
        return *this;
    if (shared)
        shared->decrementReferenceCount();
    shared = other.shared;
    if (other.shared)
        ++other.shared->refCount;
    return *this;
}

__declspec(selectany) SharedArray<char>& (SharedArray<char>::*g_writeOut_1000aa80)(SharedArray<char>) = &SharedArray<char>::operator=;
