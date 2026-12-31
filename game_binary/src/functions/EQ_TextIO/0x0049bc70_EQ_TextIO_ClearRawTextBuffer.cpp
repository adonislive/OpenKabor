#include <string.h>  // memset (the real C runtime header)
extern int g_0x007cf278; // best guess: g_memoryBufferSize

// 0x0049bc70 EQ_TextIO_ClearRawTextBuffer
// Our binary's own name: its caller CEverQuest::SetDefaultGameValues 0x0053b28f prints "TextIO is NULL, can't
// ClearRawTextBuffer()!!" when it can't call it; Mac (__ZN9EQ_TextIO18ClearRawTextBufferEv) and PPC have it too. Ours was B.
// It zeroes the raw text buffer g_0x007cf274 and resets its pointers.
extern "C" int g_0x007cf274;
extern "C" int g_0x007cf288;
extern "C" int g_0x007cf280;
extern "C" int g_0x007cf284;
#include "EQ_TextIO.h"
int EQ_TextIO::ClearRawTextBuffer()   // 0x0049bc70
{
    int buf = g_0x007cf274;
    if(buf) {
        memset((void*)buf, 0, g_0x007cf278);  // 0x005c6810
        buf = g_0x007cf274;
        g_0x007cf288 = buf;
        int s = buf + 4;
        g_0x007cf280 = s;
        g_0x007cf284 = s;
    }
    return buf;
}

// 0x00440da3 EQ_CharCreateS_IsEvilRace
// on purpose: a second copy of EQ_CharCreateS::IsEvilRace (the real definer is EQ_CharCreateS/0x00440da3); nothing
// calls this one, but the build needs it in this file (removing it moved 63410 text bytes: 0 of 4)
struct stub_er { char p[0x1BCE]; unsigned short race; int IsEvilRace(); };   // 0x00440da3
int stub_er::IsEvilRace() {   // 0x00440da3
    int r = (int)race;
    int ret = 0;
    r++;
    if(r == 10 || r == 9 || r == 6 || r == 0x80) ret = 1;
    return ret;
}
