#include "CRaidWnd.h"
// 0x00431e43 CRaidWnd_FindPlayerIndexInGroup
#include "CListWnd.h"


int CRaidWnd::FindPlayerIndexInGroup(char* name, int group)   // 0x00431e43
{
    int cmp;
    CXStr nameStr(name);
    int i = group * 7;
    int end = i + 6;
    for (; i < end; i++) {
        cmp = nameStr == PlayerList->GetItemText(i, 1);
        if (cmp)
            return i;
    }
    return -1;
}
