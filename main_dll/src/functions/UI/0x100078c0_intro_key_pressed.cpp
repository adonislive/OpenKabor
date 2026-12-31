#include "UI.h"

// 0x100078c0 -- for the intro video: flips the screen, handles Windows' messages and returns whether a key is pressed. A key let go doesn't count
bool __cdecl intro_key_pressed()
{
    LinkedListNode *node;
    UISurface *surface;
    unsigned int now;
    UIKeyEvent event;
    MSG message;

    now = timeGetTime();
    for (node = surfaces.first; node != 0; node = node->next) {   // 0x1005e188
        surface = (UISurface *)node->data;
        if (surface->front != 0)
            surface->front->Flip(0, DDFLIP_WAIT);
    }
    do {
        while (PeekMessageA(&message, 0, 0, 0, PM_NOREMOVE)) {
            if (GetMessageA(&message, 0, 0, 0) > 0) {
                TranslateMessage(&message);
                DispatchMessageA(&message);
            }
        }
        if (keyboard.getKeyEvent(&event))   // 0x1007fe58
            keyIsHeld = 0;   // 0x1005e178
        else if (keyIsHeld != 0 && keyRepeatTime < now) {   // 0x1005e178, 0x1005e150
            keyRepeatTime = now + keyRepeatInterval;   // 0x1005e150, 0x10055dfc
            event = heldKey;   // 0x1005e154
        }
        else
            return false;
    } while (event.flags & KEYFLAG_RELEASED);
    return true;
}
