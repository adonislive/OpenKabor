#include "CStmlWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00589110 CStmlWnd::OnResize (Mac, MMOBUGS OnResize(int, int); slot 37; was ours, setNavigationFlag_returnZero): marks the text for
// parsing (ParseWhenIdle); 0


// 0x00589110
int CStmlWnd::OnResize(int a, int b)
{
    ParseWhenIdle = 1;
    return 0;
}
