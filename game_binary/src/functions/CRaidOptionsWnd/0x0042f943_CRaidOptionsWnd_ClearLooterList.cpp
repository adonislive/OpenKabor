#include "CListWnd.h"
#include "CRaidOptionsWnd.h"

// 0x0042f943 CRaidOptionsWnd_ClearLooterList


void CRaidOptionsWnd::ClearLooterList()   // 0x0042f943
{
    if ((int)SidlPiece) {
        RAIDOPTIONSLooterList->DeleteAll();
    }
}
