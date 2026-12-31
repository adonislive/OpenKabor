/* 0x100762e0 CD3DTexture8PointerList::Remove: takes a node out, without freeing it or counting it off; gives the first node left, or
   NULL. Named as in the PPC client, Unlink here before. */
/* CCachedFontList::Remove has the same code; the linker kept one copy, that one */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

CD3DTexture8PointerNode* CD3DTexture8PointerList::Remove(CD3DTexture8PointerNode* node)
{
    if (node != NULL) {
        if (node == first && node == last) {
            first = NULL;
            last = NULL;
        } else if (node == first) {
            first->next->previous = NULL;
            first = first->next;
        } else if (node == last) {
            last->previous->next = NULL;
            last = last->previous;
        } else {
            node->next->previous = node->previous;
            node->previous->next = node->next;
        }
    }
    return first;
}
