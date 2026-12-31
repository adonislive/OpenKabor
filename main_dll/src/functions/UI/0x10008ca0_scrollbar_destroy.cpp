#include <stdlib.h>
#include "UI.h"

// 0x10008ca0 -- takes the scrollbar off its surface and frees it. Mistakes of the DLL: it looks at pressedElement, which is never a scrollbar, so
// pressedScrollbar can still point at it while the button is held (Escape in a rollout's list does that); and it leaves the background that 0x10008b10
// made, which is freed only when the interface ends (0x10005900)
void __cdecl scrollbar_destroy(UIScrollbar *scrollbar)
{
    LinkedListNode *node;

    if (scrollbar != 0) {
        if (scrollbar == pressedElement)   // 0x1005e164
            pressedElement = 0;   // 0x1005e164
        if (scrollbar->up1 != 0)
            surface_release(scrollbar->up1);
        if (scrollbar->up2 != 0)
            surface_release(scrollbar->up2);
        if (scrollbar->down1 != 0)
            surface_release(scrollbar->down1);
        if (scrollbar->down2 != 0)
            surface_release(scrollbar->down2);
        if (scrollbar->thumb != 0)
            surface_release(scrollbar->thumb);
        for (node = scrollbar->parent->children.first; node != 0; node = node->next) {
            if (scrollbar == node->data) {
                removeLinkedListNode(&scrollbar->parent->children, node);
                break;
            }
        }
        free(scrollbar);
    }
}
