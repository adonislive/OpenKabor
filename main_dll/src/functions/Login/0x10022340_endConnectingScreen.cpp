#include "Login.h"

// 0x10022340 -- ends what 0x10022240 began: hides the mouse pointer and forgets the focus and the waiting events
void __cdecl endConnectingScreen()
{
    cursorVisible = false;   // 0x1005e174
    event_clear(0);
}
