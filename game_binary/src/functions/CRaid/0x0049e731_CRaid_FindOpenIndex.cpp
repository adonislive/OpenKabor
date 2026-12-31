// 0x0049e731 CRaid_FindOpenIndex
#include "CRaid.h"
int CRaid::FindOpenIndex()   // 0x0049e731
{
    for (int i = 0; i < 72; i++) {
        if (MemberPresent[i] == 0) return i;
    }
    return -1;
}
