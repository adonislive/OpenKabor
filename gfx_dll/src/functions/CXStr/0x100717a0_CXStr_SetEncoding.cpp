/* 0x100717a0 CXStr::SetEncoding: changes the string to the other encoding, if it is not in it already. When other CXStr share it, this one gets
   a record of its own, and they stay as they are. */
// COMPILE_FLAGS: /O2
#include "CXStr.h"

void CXStr::SetEncoding(EStringEncoding encoding)
{
    if (rep == 0)
        Assure(2, encoding);
    else
        Assure(rep->length + 1, encoding);
}
