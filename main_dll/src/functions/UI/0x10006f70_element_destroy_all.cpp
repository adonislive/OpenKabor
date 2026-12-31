#include "UI.h"

// 0x10006f70 -- destroys all elements of a surface
void __cdecl element_destroy_all(UISurface *surface)
{
    LinkedListNode *node;
    void *element;

    elementUnderMouse = 0;   // 0x1005e168
    if (surface != 0) {
        node = surface->children.first;
        while (node != 0) {
            element = node->data;
            node = node->next;
            element_destroy(element);
        }
    }
}
