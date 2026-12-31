// 0x00576950 CXStr_CompareN
#include "Interlocked.h"


#include "CXStr.h"
#pragma optimize("t", on)
int CXStr::CompareN(const CXStr& other, int count, int flags) const {   // 0x00576950
    int myLen = rep ? *(int*)((char*)rep + 8) : 0;
    if (myLen >= count) {
        int otherLen = other.rep ? *(int*)((char*)other.rep + 8) : 0;
        if (otherLen >= count) {
            CXStr myCopy(*this);
            CXStr otherCopy(other);
            myCopy.CopySelf(0, count);
            otherCopy.CopySelf(0, count);
            return myCopy.Compare(otherCopy, flags);
        }
    }
    return Compare(other, flags);
}

#pragma optimize("", on)
