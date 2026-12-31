// 0x00408208 CXStr operator+(const CXStr&, const char*)
// Output-ref ctor trick
#include "CXStr.h"


CXStr operator+(const CXStr& source, const char* str)   // 0x00408208
{
    CXStr local(source);
    local += CXStr(str);
    return local;
}
