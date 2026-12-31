#include "CXStr.h"
// 0x005776d0 CXStr::Insert (PPC Insert(long, const CXStr&)) -- laid out as 0x005770d0 CXStr::operator+=(const CXStr&): raw int* rep with
// rep[2] / rep[3] subscripts, length locals at the top, and #pragma optimize("t", on) after the class, so the inline ctor / dtor /
// Length bodies are not compiled under /Ot.
#include "Interlocked.h"

extern "C" void* __cdecl memmove(void*, const void*, unsigned int);  // 0x005c7db0 _memmove (the library_names.h prototype)

struct CXStr_t_5776d0 {   // this function's own forms: Length(), AddRef copy, dtor without rep = 0
    int* rep;

    static void AddRef(int* q) {
        if (q) {
            int zero;
            int* volatile vp = q;
            INTERLOCKED_INCREMENT(vp, zero);
        }
    }
    CXStr_t_5776d0(const CXStr_t_5776d0& s) {
        AddRef(s.rep);
        rep = s.rep;
    }
    ~CXStr_t_5776d0() {
        if (rep) {
            ((CXStr*)this)->FreeRep((int)(rep)); // 0x00575dc0
        }
     rep = 0; }
    int Length() { return rep ? rep[2] : 0; }
};

#pragma optimize("t", on)

// 0x005776d0
void CXStr::Insert(long pos, const CXStr& str) {   // 0x005776d0 (PPC Insert(long, const CXStr&))
    int length;
    int srcLen;

    if (str.rep == 0) return;
    if (((int*)str.rep)[2] == 0) return;

    if (pos < 0) pos = 0;
    if (pos > ((CXStr_t_5776d0*)this)->Length()) pos = ((CXStr_t_5776d0*)this)->Length();
    int p = pos;

    if (GetEncoding() == ((CXStr&)str).GetEncoding()) {   // GetEncoding is non-const in CXStr.h (PPC: const)
        length = rep ? ((int*)rep)[2] : 0;
        srcLen = str.rep ? ((int*)str.rep)[2] : 0;
        Assure(srcLen + length + 1, GetEncoding());
        if (rep == 0) return;
        if (((int*)rep)[3] == 0) {
            if (p < ((int*)rep)[2]) {
                int sl = str.rep ? ((int*)str.rep)[2] : 0;
                memmove((char*)rep + sl + p + 0x14, (char*)rep + p + 0x14, ((int*)rep)[2] - p);  // 0x005c7db0
            }
            int sl2 = str.rep ? ((int*)str.rep)[2] : 0;
            memmove((char*)rep + p + 0x14, (char*)str.rep + 0x14, sl2);  // 0x005c7db0
            int sl3 = str.rep ? ((int*)str.rep)[2] : 0;
            ((int*)rep)[2] += sl3;
            *((char*)rep + ((int*)rep)[2] + 0x14) = 0;
            return;
        }
        if (((int*)rep)[3] == 1) {
            if (p < ((int*)rep)[2]) {
                int sl = str.rep ? ((int*)str.rep)[2] : 0;
                int shifted = ((-p) << 31) - p + ((int*)rep)[2];
                memmove((char*)rep + 0x14 + (sl + p) * 2, (char*)rep + 0x14 + p * 2, shifted * 2);  // 0x005c7db0
            }
            int sl2 = str.rep ? ((int*)str.rep)[2] : 0;
            memmove((char*)rep + 0x14 + p * 2, (char*)str.rep + 0x14, sl2 * 2);  // 0x005c7db0
            int sl3 = str.rep ? ((int*)str.rep)[2] : 0;
            ((int*)rep)[2] += sl3;
            *(short*)((char*)rep + 0x14 + ((int*)rep)[2] * 2) = 0;
            return;
        }
        return;
    }

    {
        CXStr_t_5776d0 temp(*(CXStr_t_5776d0*)&str);
        ((CXStr*)(&temp))->SetEncoding(GetEncoding()); // 0x00577e50
        length = rep ? ((int*)rep)[2] : 0;
        int tempLen = (temp.rep ? temp.rep[2] : 0);
        Assure(tempLen + length + 1, GetEncoding());
        if (rep == 0) return;
        if (((int*)rep)[3] == 0) {
            if (p < ((int*)rep)[2]) {
                int sl = (temp.rep ? temp.rep[2] : 0);
                memmove((char*)rep + sl + p + 0x14, (char*)rep + p + 0x14, ((int*)rep)[2] - p);  // 0x005c7db0
            }
            memmove((char*)rep + p + 0x14, (char*)temp.rep + 0x14, (temp.rep ? temp.rep[2] : 0));  // 0x005c7db0
            ((int*)rep)[2] += (temp.rep ? temp.rep[2] : 0);
            *((char*)rep + ((int*)rep)[2] + 0x14) = 0;
        } else if (((int*)rep)[3] == 1) {
            if (p < ((int*)rep)[2]) {
                int sl = (temp.rep ? temp.rep[2] : 0);
                memmove((char*)rep + 0x14 + (sl + p) * 2, (char*)rep + 0x14 + p * 2, (((-p) << 31) - p + ((int*)rep)[2]) * 2);  // 0x005c7db0
            }
            memmove((char*)rep + 0x14 + p * 2, (char*)temp.rep + 0x14, (temp.rep ? temp.rep[2] : 0) * 2);  // 0x005c7db0
            ((int*)rep)[2] += (temp.rep ? temp.rep[2] : 0);
            *(short*)((char*)rep + 0x14 + ((int*)rep)[2] * 2) = 0;
        }
    }
}

#pragma optimize("", on)
