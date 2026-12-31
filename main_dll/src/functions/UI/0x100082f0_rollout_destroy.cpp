#include <stdlib.h>
#include "UI.h"

// 0x100082f0 rollout_destroy (the DLL's own name, from its error text) -- takes the rollout off its surface and frees it, with its items if it owns them.
// Mistake of the DLL: pressedElement can still point at it (see listbox_destroy)
void __cdecl rollout_destroy(UIRollout *rollout)
{
    LinkedListNode *node;

    if (rollout == 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_ROLL_NULL]);   // 0x1007ff60
        return;
    }
    if (rollout->images[0] != 0)
        surface_release(rollout->images[0]);
    if (rollout->images[1] != 0)
        surface_release(rollout->images[1]);
    for (node = rollout->parent->children.first; node != 0; node = node->next) {
        if (rollout == node->data) {
            removeLinkedListNode(&rollout->parent->children, node);
            break;
        }
    }
    if (rollout->ownsItems)
        delete rollout->items;
    free(rollout);
}
