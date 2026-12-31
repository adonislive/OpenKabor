// 0x004136f2 CXStr operator+(const CXStr&, const CXStr&) -- PPC operator+(const CXStr &, const CXStr &)
#include "CXStr.h"

// 0x004136f2
CXStr operator+(const CXStr& source, const CXStr& rhs)
{
    CXStr local(source);
    local += rhs;   // CXStr::operator+=(const CXStr&) 0x005770d0
    return local;
}
