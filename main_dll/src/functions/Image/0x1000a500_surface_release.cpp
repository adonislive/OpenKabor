#include "Image.h"

// 0x1000a500 -- frees a surface: takes it out of the list of surfaces, releases its DirectDraw surface unless it has a front (only the screen has
// one), and takes its bytes off the count in surfaceBytes
void __cdecl surface_release(UISurface *surface)
{
    LinkedListNode *node;

    if (surface != 0) {
        for (node = surfaces.first; node != 0; node = node->next) {   // 0x1005e188
            if (surface == node->data) {
                removeLinkedListNode(&surfaces, node);   // 0x1005e188
                break;
            }
        }
        if (surface->front == 0)
            surface->surface->Release();
        surfaceBytes -= surface->width * surface->height * 2;   // 0x1005e1b4
        free(surface);
    }
}
