// 0x005786c0 CXStr::LenUnicodeToUtf8 (MMOBUGS LenUnicodeToUtf8(const unsigned short*), static)
// Source shape: while (*p) { c = *p; ...; ++p; }: the compiler's own loop rotation keeps the read pointer (ECX) apart from the
// scan (EDX), as the original does; pragma t gives the add-2 steps.
#include "CXStr.h"
#pragma optimize("t", on)
int CXStr::LenUnicodeToUtf8(const unsigned short* utf16String)   // 0x005786c0 (static member)
{
    int byteCount = 0;
    const unsigned short* p = utf16String;
    while (*p != 0) {
        unsigned short c = *p;
        if (c < 0x80) {
            byteCount++;
        } else if (c < 0x800) {
            byteCount += 2;
        } else {
            byteCount += 3;
        }
        ++p;
    }
    return byteCount;
}
#pragma optimize("", on)
