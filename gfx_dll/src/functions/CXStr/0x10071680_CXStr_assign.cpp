/* 0x10071680 CXStr::operator=(const CXStr&): both strings share one record afterwards; nothing is copied until one of them changes. */
// COMPILE_FLAGS: /O2
#include "CXStr.h"

CXStr& CXStr::operator=(const CXStr& from)
{
    if (this != &from) {
        if (from.rep) {
            int zero;
            int* volatile vp = &from.rep->refcount;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        if (rep)
            FreeRep(rep);
        rep = from.rep;
    }
    return *this;
}
