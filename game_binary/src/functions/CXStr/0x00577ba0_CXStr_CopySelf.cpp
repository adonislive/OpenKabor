// 0x00577ba0 CXStr::CopySelf (Mac / PPC CopySelf(long, long))
extern "C" void* __cdecl memmove(void*, const void*, unsigned int);  // 0x005c7db0 _memmove (the library_names.h prototype)
#pragma optimize("t", on)
#include "CXStr.h"
struct stub_0x00577ba0 {
    int* rep;
};
// 0x00577ba0
void CXStr::CopySelf(long start, long count) {
    int* r = ((stub_0x00577ba0*)this)->rep;
    if (!r) return;
    int len = r[2];
    if (!len) return;
    if (start < 0) start = 0;
    if (start > len) start = len;
    if (count < 0 || count > len - start) count = len - start;
    if (count > 0) {
        AssureCopy();
        r = ((stub_0x00577ba0*)this)->rep;
        if (!r) return;
        if (r[3] == 0) {
            if (start != 0) {
                memmove((char*)r + 0x14, (char*)r + 0x14 + start, count);  // 0x005c7db0
            }
            ((stub_0x00577ba0*)this)->rep[2] = count;
            *((char*)((stub_0x00577ba0*)this)->rep + 0x14 + count) = 0;
            return;
        }
        if (r[3] != 1) return;
        if (start != 0) {
            memmove((char*)r + 0x14, (char*)r + 0x14 + start * 2, count * 2);  // 0x005c7db0
        }
        ((stub_0x00577ba0*)this)->rep[2] = count;
        *(short*)((char*)((stub_0x00577ba0*)this)->rep + 0x14 + count * 2) = 0;
        return;
    }
    this->FreeRep((int)(r)); // 0x00575dc0
    ((stub_0x00577ba0*)this)->rep = 0;
}
#pragma optimize("", on)
