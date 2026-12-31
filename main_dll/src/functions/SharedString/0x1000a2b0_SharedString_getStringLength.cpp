#include "SharedString.h"

// SharedArray<char>::getStringLength (0x1000ab20), written as in its own file; expanded here, twice, as the original does.
template<class T> inline unsigned int SharedArray<T>::getStringLength() const
{
    return shared ? shared->length() : 0;
}

// 0x1000a2b0 -- the string's length without its end byte. eqmain calls it from 0x1000a0d0 and expands it only in 0x1000a2f0, so SharedString.h only
// declares it; its body is here. eqgfx has no copy of it, only the expanded code.
int SharedString::getStringLength() const
{
    if (m_pfs.getStringLength() > 0) return m_pfs.getStringLength() - 1;   // 0x1000ab20
    return 0;
}
