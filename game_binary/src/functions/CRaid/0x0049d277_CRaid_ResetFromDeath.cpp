// 0x0049d277 CRaid_ResetFromDeath
#include "CRaid.h"
void CRaid::ResetFromDeath()   // 0x0049d277
{
    if (State & 2) {
        InviterHasNoRaid = 0;
        InviterName[0] = 0;
        State = 1;
    }
}
