#include <stdlib.h>
#include "UI.h"
#include "TextStyles.h"

// 0x100086f0 -- does what rollout_open does, with rollout->rows rows in sight and a scrollbar. It lists only half as many rows as there are texts, which
// is right for a rollout with pairs; every rollout with rows has them
short __cdecl rollout_open_scrolling(UIRollout *rollout)
{
    UIScrollableList *list;
    UIScrollbar *scrollbar;
    UIEvent *event;
    int x, y, top, last;
    unsigned int height, item;
    short i, selected;
    bool done, above;

    dialog_push();
    done = false;
    above = false;
    x = rollout->area.left;
    y = rollout->area.top + rollout->images[0]->height;
    height = rollout->rows * 14 + rollout->images[1]->height - 0x11;
    top = y;
    if (y + height >= 0x1e0) {
        y = rollout->area.top - height;
        above = true;
        top = y + rollout->images[1]->height - 0xe;
        surface_blit(screenSurface, x, y, rollout->images[1], 0, 0x10, rollout->images[1]->width, rollout->images[1]->height - 0x10,   // 0x1005e1b0
                     UIBLIT_TRANSPARENT);
        y += 0x10;
    }
    for (i = 0; i < rollout->rows; i++) {
        surface_blit(screenSurface, x, y, rollout->images[1], 0, 0, rollout->images[1]->width, 0xe, UIBLIT_TRANSPARENT);   // 0x1005e1b0
        y += 0xe;
    }
    if (!above)
        surface_blit(screenSurface, x, y, rollout->images[1], 0, 0xe, rollout->images[1]->width, rollout->images[1]->height - 0xe,   // 0x1005e1b0
                     UIBLIT_TRANSPARENT);
    list = listbox_create(screenSurface, x + 0x14, top, rollout->images[1]->width - 0x48, y - top, 0, TEXTCOLOR_DARK_BROWN);   // 0x1005e1b0
    listbox_clear(list);
    for (item = 0; item < rollout->count / 2; item++)
        listbox_add_row(list, rollout->images[1]->width - 0x48, rollout_get_text(rollout, item), 0, TEXTCOLOR_LIGHT_BROWN);
    list->selected = rollout->selected;
    list->first = list->selected;
    last = rollout->count;
    if (rollout->pairs)
        last = rollout->count / 2;
    last -= rollout->rows;
    if (list->first > last)
        list->first = last;
    if (list->first < 0)
        list->first = 0;
    listbox_draw(list);
    scrollbar = scrollbar_create(screenSurface, x + rollout->images[1]->width - 0x30, top, 0x10, rollout->rows * 14, 0);   // 0x1005e1b0
    scrollbar->count = rollout->count;
    if (rollout->pairs)
        scrollbar->count /= 2;
    scrollbar->count += 1 - rollout->rows;
    scrollbar->position = list->first;
    scrollbar_draw(scrollbar);
    do {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_PRESS:
                if (event->element == scrollbar) {
                    list->first = scrollbar->position;
                    if (list->first < 0)
                        list->first = 0;
                    listbox_draw(list);
                    scrollbar_draw(scrollbar);
                }
                else if (event->element == list) {
                    selected = listbox_get_selected_index(list);
                    if (selected == -1)
                        selected = 0;
                    done = true;
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    selected = rollout->selected;
                    done = true;
                }
                break;
            }
            free(event);
        }
    } while (!done);
    listbox_destroy(list);
    scrollbar_destroy(scrollbar);
    dialog_pop();
    return selected;
}
