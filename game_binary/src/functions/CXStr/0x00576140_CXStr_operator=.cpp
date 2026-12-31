#include "Interlocked.h"

#include "CXStr.h"

#pragma optimize("t", on)
CXStr& CXStr::operator=(const CXStr& source)   // 0x00576140
{
    if (this != &source) {
        if (source.rep) {
            int zero;
            int* volatile vp = (int*)source.rep;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        if (rep)
            FreeRep(rep);
        rep = source.rep;
    }
    return *this;
}
