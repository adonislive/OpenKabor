#include "CStmlWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005869b0 CStmlWnd::ForceParseNow (Mac, MMOBUGS ForceParseNow(); was the free function CStmlWnd_ForceParseNow): parses the text now
// (CompleteParse 0x00586c00)
void CStmlWnd::ForceParseNow()   // 0x005869b0
{
    CompleteParse();   // 0x00586c00
}
