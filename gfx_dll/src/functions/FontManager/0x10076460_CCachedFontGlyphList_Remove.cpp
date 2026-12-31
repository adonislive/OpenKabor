/* 0x10076460 CCachedFontGlyphList::Remove: takes a node out, without freeing it or counting it off; if its place was the next to be
   given up, the node behind it takes its turn. Gives the first node left, or NULL. Named as in the PPC client, Unlink here before. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

CCachedFontGlyphNode* CCachedFontGlyphList::Remove(CCachedFontGlyphNode* node)
{
    if (node != NULL) {
        if (node == first && node == last) {
            first = NULL;
            last = NULL;
            nextToReuse = NULL;
        } else if (node == first) {
            first->next->previous = NULL;
            first = first->next;
            if (node == nextToReuse)
                nextToReuse = first;
        } else if (node == last) {
            last->previous->next = NULL;
            last = last->previous;
            if (node == nextToReuse)
                nextToReuse = NULL;
        } else {
            node->next->previous = node->previous;
            node->previous->next = node->next;
            if (node == nextToReuse)
                nextToReuse = node->next;
        }
    }
    return first;
}
