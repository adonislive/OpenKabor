#include "Keyboard.h"

// 0x100340d0 -- releases the keyboard and DirectInput. open calls it too, when a step fails
void UIKeyboard::close()
{
    if (device != 0) {
        device->Unacquire();
        device->Release();
        device = 0;
    }
    if (directInput != 0 && directInput->Release() == 0)   // 0x10295ab4
        directInput = 0;   // 0x10295ab4
}
