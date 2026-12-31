#include "Keyboard.h"

// 0x10034310 -- the character of a key; 0 for a key without one, and for every key while the left Alt key is held. When Shift and the right Alt key
// are both held, Shift counts. With if and return instead of the conditional expression the bytes would be others
char UIKeyboard::getCharacter(const UIKeyEvent *event)
{
    if (!(event->flags & (KEYFLAG_LEFT_ALT | 0x30)))   // nothing sets 0x10 and 0x20
        return !(event->flags & KEYFLAG_SHIFT)
            ? ((event->flags & KEYFLAG_RIGHT_ALT) ? mKeymapAltArray[event->key] : mKeymapArray[event->key])   // 0x10295ab8, 0x10059a08
            : mKeymapShiftArray[event->key];   // 0x10059b08
    return 0;
}
