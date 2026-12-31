// 0x005775e0 CXStr::Insert (Mac / PPC Insert(long, char))
#pragma optimize("t", on)
extern "C" void* __cdecl memmove(void*, const void*, unsigned int);  // 0x005c7db0 _memmove (the library_names.h prototype)
struct CXStrRep_0x005775e0 { int refcount; int alloc; int length; int encoding; int unknown; char data[4]; };
#include "CXStr.h"
void CXStr::Insert(long pos, char character) {   // 0x005775e0
    int len = rep ? ((CXStrRep_0x005775e0*)rep)->length : 0;
    int enc = GetEncoding();
    len++;
    Assure(len, enc);
    if (!rep) return;
    if (!character) return;
    if (character & 0x80) return;
    if (pos < 0) pos = 0;
    if (pos > ((CXStrRep_0x005775e0*)rep)->length) pos = ((CXStrRep_0x005775e0*)rep)->length;
    if (((CXStrRep_0x005775e0*)rep)->encoding == 0) {
        if (pos < ((CXStrRep_0x005775e0*)rep)->length) {
            int remaining = ((CXStrRep_0x005775e0*)rep)->length - pos;
            memmove((char*)rep + 0x14 + pos + 1, (char*)rep + 0x14 + pos, remaining);  // 0x005c7db0
        }
        *((char*)rep + 0x14 + pos) = character;
        ((CXStrRep_0x005775e0*)rep)->length++;
        *((char*)rep + 0x14 + ((CXStrRep_0x005775e0*)rep)->length) = 0;
    } else if (((CXStrRep_0x005775e0*)rep)->encoding == 1) {
        if (pos < ((CXStrRep_0x005775e0*)rep)->length) {
            int neg = -pos;
            int shifted = (neg << 31) - pos + ((CXStrRep_0x005775e0*)rep)->length;
            int bytes = shifted * 2;
            memmove((char*)rep + 0x14 + pos * 2 + 2, (char*)rep + 0x14 + pos * 2, bytes);  // 0x005c7db0
        }
        *(short*)((char*)rep + 0x14 + pos * 2) = (short)(signed char)character;
        ((CXStrRep_0x005775e0*)rep)->length++;
        *(short*)((char*)rep + 0x14 + ((CXStrRep_0x005775e0*)rep)->length * 2) = 0;
    }
}
#pragma optimize("", on)
