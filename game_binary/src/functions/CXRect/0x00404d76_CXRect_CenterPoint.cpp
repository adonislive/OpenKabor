#include "CXRect.h"
#include "CXPoint.h"

CXPoint CXRect::CenterPoint() const   // 0x00404d76
{
    return CXPoint((right - left) / 2 + left, (bottom - top) / 2 + top);
}
