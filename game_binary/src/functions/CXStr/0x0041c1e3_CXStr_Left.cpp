#include "CXStr.h"

#pragma optimize("gtsyp", off)
#pragma optimize("gs", on)
CXStr CXStr::Left(int len) {   // 0x0041c1e3
    return Copy(0, len);
}
#pragma optimize("", on)
