#include "UI.h"

// 0x10005a10 -- forgets the focus, the element under the mouse and all waiting events. The argument isn't used. Mistake of the DLL: the events
// leave the list but are not freed
void __cdecl event_clear(int unused)
{
    focusedField = 0;   // 0x1005e1bc
    elementUnderMouse = 0;   // 0x1005e168
    gfx_update();
    event_get();
    clearLinkedList(&waitingEvents);   // 0x1005e158
}
