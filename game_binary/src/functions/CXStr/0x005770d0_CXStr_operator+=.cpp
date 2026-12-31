#include "CXStr.h"
// 0x005770d0 CXStr_operator+= (const CXStr&)
#include "Interlocked.h"

extern "C" void* __cdecl memmove(void*, const void*, unsigned int);  // 0x005c7db0 _memmove (the library_names.h prototype)

#pragma optimize("t", on)

// (placement): the temporary is the real CXStr (the original's unwind calls ~CXStr 0x00402247) and the three cases are one if / else-if / else chain -- with the real dtor's rep = 0 the early-return form let c2 keep the other copy of the shared wide-copy block (+3 B)

void CXStr::operator+=(const CXStr& other) {   // 0x005770d0
    int thisLen;
    int otherLen;
    char* dst;
    int size;

    if (!other.rep) return;
    if (((int*)other.rep)[2] == 0) return;

    if (GetEncoding() == ((CXStr&)other).GetEncoding()) {
        thisLen = rep ? ((int*)rep)[2] : 0;
        otherLen = other.rep ? ((int*)other.rep)[2] : 0;
        Assure(otherLen + thisLen + 1, ((CXStr&)other).GetEncoding());
        if (!rep) return;
        if (((int*)rep)[3] == 0) {
            memmove((char*)rep + 0x14 + ((int*)rep)[2], (char*)other.rep + 0x14, ((int*)other.rep)[2] + 1);  // 0x005c7db0
            ((int*)rep)[2] += ((int*)other.rep)[2];
        } else {
            if (((int*)rep)[3] != 1) return;
            memmove((char*)rep + 0x14 + ((int*)rep)[2] * 2, (char*)other.rep + 0x14, ((int*)other.rep)[2] * 2 + 2);  // 0x005c7db0
            ((int*)rep)[2] += ((int*)other.rep)[2];
        }
    } else if (GetEncoding() == 0) {
        if (((CXStr&)other).GetEncoding() != 1) return;
        thisLen = rep ? ((int*)rep)[2] : 0;
        otherLen = other.rep ? ((int*)other.rep)[2] : 0;
        Assure(otherLen + thisLen + 1, ((CXStr&)other).GetEncoding());
        if (!rep) return;
        memmove((char*)rep + 0x14 + ((int*)rep)[2] * 2, (char*)other.rep + 0x14, ((int*)other.rep)[2] * 2 + 2);  // 0x005c7db0
        ((int*)rep)[2] += ((int*)other.rep)[2];
    } else {
    if (GetEncoding() != 1) return;
    if (((CXStr&)other).GetEncoding() != 0) return;
    {
        CXStr temp(other);
        ((CXStr*)(&temp))->SetEncoding(1); // 0x00577e50
        thisLen = rep ? ((int*)rep)[2] : 0;
        int tempLen = temp.rep ? ((int*)temp.rep)[2] : 0;
        Assure(tempLen + thisLen + 1, ((CXStr*)(&temp))->GetEncoding()); // 0x00577e40
        if (!rep)
            return;
        memmove((char*)rep + 0x14 + ((int*)rep)[2] * 2, (char*)temp.rep + 0x14, ((int*)temp.rep)[2] * 2 + 2);  // 0x005c7db0
        ((int*)rep)[2] += ((int*)temp.rep)[2];
    }
    }
}

#pragma optimize("", on)
