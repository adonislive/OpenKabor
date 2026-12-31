
// 0x004cbd2c EQ_Columns_IsPaused
// Mac (__ZN10EQ_Columns8IsPausedEv) and PPC name it; ours was Activate_ (its label said EQ_Columns_Activate, the name of
// 0x004cbb8b). It returns Paused. Caller: ExecuteCmd 0x0054050c.
#include "EQ_Columns.h"
int EQ_Columns::IsPaused()   // 0x004cbd2c
{ return Paused; }
