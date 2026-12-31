// 0x00577e20 CXStr::Strip (Mac / PPC Strip(char))
#include "CXStr.h"
#pragma optimize("t", on)
// 0x00577e20
void CXStr::Strip(char trimChar) {
    StripTrailing(trimChar);
    StripLeading(trimChar);
}
#pragma optimize("", on)
