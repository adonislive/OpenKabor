#include "CRaidOptionsWnd.h"
// 0x0042f8d7 CRaidOptionsWnd_AddLooterToList
#include "CXStr.h"
#include "CListWnd.h"
void CRaidOptionsWnd::AddLooterToList(const char* name)   // 0x0042f8d7
{
    if ((int)SidlPiece) {
        CXStr str;
        str = name;
        RAIDOPTIONSLooterList->AddString(str, -1, 0, 0); // 0x005797a0
    }
}
