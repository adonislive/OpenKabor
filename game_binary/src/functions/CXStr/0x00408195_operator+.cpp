// 0x00408195 operator+
// = CXStr operator+(const char*, const CXStr&) (callers spell ??H); the definer's CXStr* parameter is now a reference
#include "CXStr.h"

CXStr operator+(const char* s, const CXStr& src)   // 0x00408195
{
    CXStr temp(s);
    temp += src;
    return temp;
}
