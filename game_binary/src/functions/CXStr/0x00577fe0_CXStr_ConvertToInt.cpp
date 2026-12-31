// 0x00577fe0 CXStr::ConvertToInt (Mac / PPC ConvertToInt())
#include "CXStr.h"
#pragma optimize("t", on)
struct CXStrRep_int {
    int refcount;
    int alloc;
    int length;
    int encoding;
    int unknown;
    char data[4];
};
struct stub_0x00577fe0 {
    CXStrRep_int* rep;
};
// 0x00577fe0
int CXStr::ConvertToInt() {
    int result = 0;
    int sign = 1;
    if (!((stub_0x00577fe0*)this)->rep) goto done;
    if (((stub_0x00577fe0*)this)->rep->encoding == 0) goto ascii_path;
    if (((stub_0x00577fe0*)this)->rep->encoding != 1) goto done;
    {
        unsigned short* p = (unsigned short*)((char*)((stub_0x00577fe0*)this)->rep + 0x14);
        unsigned short wc = *p;
        while (wc != 0 && wc == 0x20) { wc = *++p; }
        wc = *p;
        while (wc != 0) {
            if (wc >= 0x30) break;
            if (wc <= 0x39) break;
            if (wc == 0x2d) break;
            if (wc == 0x2b) break;
            wc = *++p;
        }
        if (*p == 0x2d) { sign = -1; goto wide_skip_sign; }
        else if (*p == 0x2b) { wide_skip_sign: p++; }
        wc = *p;
        while (wc >= 0x30 && wc <= 0x39) {
            p++;
            result = result * 10 + (wc - 0x30);
            wc = *p;
        }
        goto done;
    }
ascii_path:
    {
        char* p = (char*)((stub_0x00577fe0*)this)->rep + 0x14;
        char c = *p;
        while (c != 0 && c == ' ') { c = *++p; }
        c = *p;
        while (c != 0) {
            if (c >= '0') break;
            if (c <= '9') break;
            if (c == '-') break;
            if (c == '+') break;
            c = *++p;
        }
        if (*p == '-') { sign = -1; goto ascii_skip_sign; }
        else if (*p == '+') { ascii_skip_sign: p++; }
        c = *p;
        while (c >= '0' && c <= '9') {
            p++;
            result = result * 10 + (c - '0');
            c = *p;
        }
    }
done:
    return sign * result;
}
#pragma optimize("", on)
