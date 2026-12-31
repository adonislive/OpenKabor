#include "CXWnd.h"
#include "CRaidWnd.h"

// 0x00430762 CRaidWnd_SetRaidCount

#include "Interlocked.h"

#include "CXStr.h"



void CRaidWnd::SetRaidCount(int count)   // 0x00430762
{
    if ((int)SidlPiece) {
        CXStr str;
        ((CXStr*)(&str))->PrintString("%d", count); // 0x00578110
        ((CXWnd*)PlayerCountLabel)->SetWindowTextA(str);
    }
}
