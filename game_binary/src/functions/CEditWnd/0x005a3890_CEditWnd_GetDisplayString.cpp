#include "CEditWnd.h"
// 0x005a3890 CEditWnd::GetDisplayString (Mac, MMOBUGS; our earlier name: GetMaskedText): the text as shown: a copy of Text, all '*'
// for a password window (style bit 0x20000)

#include "Interlocked.h"

extern "C" {
    extern int g_0x0062ffe0;   // defined in EQ_Main_data.cpp
}

struct CXStr_t_5a3890 { int* rep; int GetLength() const { return rep ? rep[2] : 0; } };   // this file's inline length accessor
#include "CXStr.h"


#pragma optimize("y", off)
#pragma optimize("t", on)

// 0x005a3890
CXStr CEditWnd::GetDisplayString() const   // 0x005a3890
{
    CXStr text = Text;

    char buf[16];
    *(CXRect*)buf = GetClientRect();   // slot 54: the result goes into buf

    int len = ((CXStr_t_5a3890*)&text)->GetLength();
    const int& lenRef = len;   // on purpose: the test through a reference keeps eqgame's branch shape
    if (lenRef <= 0)
        return CXStr((const char*)&g_0x0062ffe0);

    text = text.Right(len);   // CXStr::operator=(const CXStr&) 0x00576140

    if ((char)(WindowStyleFlags >> 0x11) & 1) {
        CXStr masked;
        int i = 0;
        while (i < ((CXStr_t_5a3890*)&text)->GetLength()) {
            masked += '*';   // CXStr::operator+=(char) 0x00577430
            i++;
        }
        text = masked;   // CXStr::operator=(const CXStr&) 0x00576140
    }

    return text;
}
#pragma optimize("", on)
