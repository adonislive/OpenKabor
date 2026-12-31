#include "Account.h"

// 0x10014d70 -- takes away the control for the state or province, whichever it is
void __cdecl destroyStateControl()
{
    if (stateField != 0)   // 0x1005e7c4
        input_destroy(stateField);   // 0x1005e7c4
    if (stateRollout != 0)   // 0x1005e7b8
        rollout_destroy(stateRollout);   // 0x1005e7b8
    stateRollout = 0;   // 0x1005e7b8
    stateField = 0;   // 0x1005e7c4
}
