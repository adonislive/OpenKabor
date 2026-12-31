#include "UI.h"

// 0x10006eb0 -- moves the pressed scrollbar on while one of its buttons is held
void __cdecl scrollbar_repeat()
{
    unsigned int now;

    now = timeGetTime();
    if (pressedScrollbar != 0 && scrollRepeatTime < now) {   // 0x1005e17c, 0x1005e13c
        scrollRepeatTime = now + scrollRepeatInterval;   // 0x1005e13c, 0x10055e0c
        if (PtInRect(&pressedScrollbar->down, mousePosition) && pressedScrollbar->position < pressedScrollbar->count - 1)   // 0x1005e17c, 0x1005e148
            pressedScrollbar->position++;   // 0x1005e17c
        else if (PtInRect(&pressedScrollbar->up, mousePosition) && pressedScrollbar->position > 0)   // 0x1005e17c, 0x1005e148
            pressedScrollbar->position--;   // 0x1005e17c
        else
            return;
        scrollbar_draw(pressedScrollbar);   // 0x1005e17c
        event_post(UIEVENT_PRESS, pressedScrollbar, mousePosition.x, mousePosition.y);   // 0x1005e17c, 0x1005e148
    }
}
