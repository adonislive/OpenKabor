#include "CXStr.h"
#include "Interlocked.h"

extern "C" void* __cdecl memmove(void*, const void*, unsigned int);  // 0x005c7db0 _memmove (the library_names.h prototype)

#pragma optimize("t", on)

// 0x00577a60 CXStr::Copy (Mac / PPC Copy(long, long) const): count characters from start, as a new string
CXStr CXStr::Copy(long start, long count) const {   // 0x00577a60
    if (start < 0) start = 0;
    if (count < 0 || count > (rep ? ((int*)rep)[2] : 0) - start)
        count = (rep ? ((int*)rep)[2] : 0) - start;
    CXStr result;
    if (rep && start < ((int*)rep)[2] && count > 0) {
        ((CXStr*)&(result))->Assure(count + 1, ((int*)rep)[3]);
        if (rep) {
            if (((int*)rep)[3] == 0) {
                memmove((char*)result.rep + 0x14, (char*)rep + 0x14 + start, count);  // 0x005c7db0
                *((char*)result.rep + 0x14 + count) = 0;
            } else {
                if (((int*)rep)[3] != 1) goto done;
                int n2 = count + count;
                memmove((char*)result.rep + 0x14, (char*)rep + 0x14 + start * 2, n2);  // 0x005c7db0
                *(short*)((char*)result.rep + 0x14 + count * 2) = 0;
            }
            ((int*)result.rep)[2] = count;
        }
    }
done:
    return *(CXStr*)&result;
}

#pragma optimize("", on)
