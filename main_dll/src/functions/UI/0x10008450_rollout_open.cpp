#include <stdlib.h>
#include "UI.h"
#include "TextStyles.h"

// 0x10008450 -- shows the open rollout's list, below it or, when the screen ends too soon, above it, and waits until a row is pressed. Returns its
// number. Escape keeps the old choice. For a rollout with rows set it calls rollout_open_scrolling
short __cdecl rollout_open(UIRollout *rollout)
{
    UIScrollableList *list;
    UIEvent *event;
    int x, y, top;
    unsigned int height;
    short i, selected;
    bool done;

    if (rollout->rows != 0)
        return rollout_open_scrolling(rollout);
    dialog_push();
    done = false;
    x = rollout->area.left;
    y = rollout->area.top + rollout->images[0]->height;
    height = rollout->count * 14 + rollout->images[1]->height - 0x11;
    top = y;
    if (y + height >= 0x1e0) {
        y = rollout->area.top - height;
        top = y + rollout->images[1]->height - 0xe;
        surface_blit(screenSurface, x, y, rollout->images[1], 0, 0x10, rollout->images[1]->width, rollout->images[1]->height - 0x10,   // 0x1005e1b0
                     UIBLIT_TRANSPARENT);
        y += 0x10;
        for (i = 0; i < (int)rollout->count; i++) {
            surface_blit(screenSurface, x, y, rollout->images[1], 0, 0, rollout->images[1]->width, 0xe, UIBLIT_TRANSPARENT);   // 0x1005e1b0
            y += 0xe;
        }
    }
    else {
        for (i = 0; i < (int)rollout->count; i++) {
            surface_blit(screenSurface, x, y, rollout->images[1], 0, 0, rollout->images[1]->width, 0xe, UIBLIT_TRANSPARENT);   // 0x1005e1b0
            y += 0xe;
        }
        surface_blit(screenSurface, x, y, rollout->images[1], 0, 0xe, rollout->images[1]->width, rollout->images[1]->height - 0xe,   // 0x1005e1b0
                     UIBLIT_TRANSPARENT);
    }
    list = listbox_create(screenSurface, x + 0x14, top, rollout->images[1]->width - 0x36, y - top, 0, TEXTCOLOR_DARK_BROWN);   // 0x1005e1b0
    listbox_clear(list);
    for (i = 0; i < (int)rollout->count; i++)
        listbox_add_row(list, rollout->images[1]->width - 0x37, rollout_get_text(rollout, i), 0, TEXTCOLOR_LIGHT_BROWN);
    list->selected = rollout->selected;
    listbox_draw(list);
    do {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_PRESS:
                if (event->element == list) {
                    selected = listbox_get_selected_index(list);
                    if (selected == -1)
                        selected = 0;
                    done = true;
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    done = true;
                    selected = rollout->selected;
                }
                break;
            }
            free(event);
        }
    } while (!done);
    listbox_destroy(list);
    dialog_pop();
    return selected;
}
