#include "CPetitionQWnd.h"

// 0x0042e20c CPetitionQWnd_CheckedOut
// thiscall, 2 stack params, RET 8


#include <string.h>  // memcpy (the real C runtime header)

void CPetitionQWnd::CheckedOut(const petitionQtype* data, int size)   // 0x0042e20c
{
    memcpy((char*)&Petition, data, size);  // 0x005c6c50
    SetButtonsForPetition(0, 1); // 0x0042e5a4
    FillFields();   // 0x0042e2e8
    SetPriorityDisplay(); // 0x0042df16
    LogPetitionText(); // 0x0042e641
}
