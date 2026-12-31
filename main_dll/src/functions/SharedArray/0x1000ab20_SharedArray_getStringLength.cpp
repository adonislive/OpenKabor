#include "SharedString.h"

// 0x1000ab20 -- SharedArray<char>: how many characters the array has, the end byte counted; 0 without an array. The same code as eqgfx 0x1002abd0 and
// eqgame 0x004d6b1c.
// eqmain calls it everywhere except in 0x1000a2b0, so SharedArray.h only declares it; its body is here.
template<class T> unsigned int SharedArray<T>::getStringLength() const   // 0x1000ab20 (T = char)
{
    return shared ? shared->length() : 0;
}

template class SharedArray<char>;   // getStringLength is 0x1000ab20
