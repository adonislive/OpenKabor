#include "CXStr.h"

#pragma optimize("gtsyp", off)
#pragma optimize("gs", on)
CXStr CXStr::Mid(int start, int count)   // 0x004136d5
{
    return Copy(start, count);
}
#pragma optimize("", on)
