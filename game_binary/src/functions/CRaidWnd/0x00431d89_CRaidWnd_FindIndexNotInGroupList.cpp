#include "CRaidWnd.h"
// 0x00431d89 CRaidWnd_FindIndexNotInGroupList
#include "CListWnd.h"


int CRaidWnd::FindIndexNotInGroupList(char* name)   // 0x00431d89
{
    int cmp;
    CXStr nameStr(name);
    int count = NotInGroupPlayerList->Lines.count;
    for (int i = 0; i < count; i++) {
        cmp = nameStr == NotInGroupPlayerList->GetItemText(i, 1);
        if (cmp)
            return i;
    }
    return -1;
}
