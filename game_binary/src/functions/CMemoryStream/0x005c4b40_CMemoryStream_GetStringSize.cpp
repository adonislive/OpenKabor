// 0x005c4b40 CMemoryStream::GetStringSize(CXStr&) (Mac, MMOBUGS EQClasses.h:2859, static): the string's size in the stream, its
// length + 2 (the length byte, the characters, the NUL)
#include "CMemoryStream.h"
#pragma optimize("t", on)
int CMemoryStream::GetStringSize(CXStr& s)   // 0x005c4b40
{
    int p = s.rep;
    int delta = p ? *(int*)(p + 8) : 0;
    return delta + 2;
}
#pragma optimize("", on)
