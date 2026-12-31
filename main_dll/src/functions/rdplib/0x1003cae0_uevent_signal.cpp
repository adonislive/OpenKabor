#include "rdplib.h"

// 0x1003cae0 uevent_signal (the Mac client's name) -- signals an event
void __cdecl uevent_signal(uevent_t* event)
{
    SetEvent(event->event);
}
