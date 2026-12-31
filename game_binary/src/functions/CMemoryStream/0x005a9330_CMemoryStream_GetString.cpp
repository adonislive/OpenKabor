// 0x005a9330 CMemoryStream::GetString (Mac, MMOBUGS EQClasses.h:2860 void GetString(CXStr&)): reads the next string from the stream
// (GetString 0x005c4bf0, its CXStr result a temporary) into s (CXStr::operator= 0x00576140)
#include "CXStr.h"   // in the default state: its ~CXStr copy is the binary's /Os form (0x00402247)
#include "CMemoryStream.h"
#pragma optimize("t", on)

void CMemoryStream::GetString(CXStr& s) {   // 0x005a9330
    s = GetString();   // 0x00576140, 0x005c4bf0 (its CXStr result, a temporary; 0x00402247)
}
#pragma optimize("", on)
