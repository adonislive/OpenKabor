#include <stdlib.h>  // atoi (the real C runtime header)
#include "CBazaarWnd.h"
// 0x00407acf CBazaarWnd_GetQtyFromCoinType (292B, SEH, thiscall, RET 4)


#include "CXStr.h"



int CBazaarWnd::GetQtyFromCoinType(int coinType)   // 0x00407acf
{
    switch (coinType) {
    case 0: return atoi(((CXWnd*)Money[0])->GetWindowTextA());  // 0x005c67f6
    case 1: return atoi(((CXWnd*)Money[1])->GetWindowTextA());  // 0x005c67f6
    case 2: return atoi(((CXWnd*)Money[2])->GetWindowTextA());  // 0x005c67f6
    case 3: return atoi(((CXWnd*)Money[3])->GetWindowTextA());  // 0x005c67f6
    }
    return 0;
}
