#include <stdlib.h>
#include "UI.h"

// 0x10006530 -- puts an event after the waiting ones. For UIEVENT_KEY the argument element is the key
void __cdecl event_post(int type, void *element, int x, int y)
{
    UIEvent *event;

    event = (UIEvent *)malloc(sizeof(UIEvent));
    if (event != 0) {
        event->type = type;
        event->element = (UIElement *)element;
        event->x = x;
        event->y = y;
        insertLinkedListNodeAfter(&waitingEvents, 0, event);   // 0x1005e158
    }
}
