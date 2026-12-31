
// 0x0049d260 CRaid_IsInRaid
#include "CRaid.h"
bool CRaid::IsInRaid()   // 0x0049d260
{
    int tmp = State;
    return (char)((unsigned char)tmp >> 2) & 1;
}
