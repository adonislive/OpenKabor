#include "Keyboard.h"

// 0x10034110 -- takes the next key from the keyboard's buffer. Returns false when there is none, and also when the key is Alt or Shift: those only
// change held. When another program has taken the keyboard away, it asks to have it back
bool UIKeyboard::getKeyEvent(UIKeyEvent *event)
{
    DWORD count = 1;
    DIDEVICEOBJECTDATA keyChange;

    event->key = 0;
    event->flags = 0;
    HRESULT result = device->GetDeviceData(sizeof(keyChange), &keyChange, &count, 0);
    if (result == DI_OK) {
        if (count > 0) {
            switch (keyChange.dwOfs) {       // the key; 0x80 in dwData: it goes down
            case DIK_LMENU:
                if (keyChange.dwData & 0x80)
                    held |= KEYFLAG_LEFT_ALT;
                else
                    held &= ~KEYFLAG_LEFT_ALT;
                return false;
            case DIK_RMENU:
                if (keyChange.dwData & 0x80)
                    held |= KEYFLAG_RIGHT_ALT;
                else
                    held &= ~KEYFLAG_RIGHT_ALT;
                return false;
            case DIK_LSHIFT:
                if (keyChange.dwData & 0x80)
                    held |= KEYFLAG_LEFT_SHIFT;
                else
                    held &= ~KEYFLAG_LEFT_SHIFT;
                return false;
            case DIK_RSHIFT:
                if (keyChange.dwData & 0x80)
                    held |= KEYFLAG_RIGHT_SHIFT;
                else
                    held &= ~KEYFLAG_RIGHT_SHIFT;
                return false;
            default:
                event->key = keyChange.dwOfs;
                if (!(keyChange.dwData & 0x80)) {
                    event->flags = KEYFLAG_RELEASED;
                    event->flags |= heldAtPress[event->key];   // together with the line above the bytes differ
                } else {
                    event->flags = held;
                    heldAtPress[event->key] = held;
                }
                return true;
            }
        }
    } else if (result == DIERR_INPUTLOST) {
        device->Acquire();
    }
    return false;
}
