#include <stdio.h>
#include <stdlib.h>
#include "Options.h"
#include "TextStyles.h"

// 0x1001c8d0 -- the dialog that asks for the display adapter. Saves its description in eqdevice.txt and returns its number, 0 when there are no
// adapters. Escape and Enter do the same as the button
short __cdecl showAdapterDialog()
{
    bool done;
    UISurface *image;
    UIButton *overlay;                  // drawn over the picture, in the player's language; one pixel in English. Made as a button
    UIButton *okButton;
    UIEvent *event;
    FILE *file;

    done = false;
    if (adapterCount == 0)   // 0x1006796c
        return 0;
    dialog_push();
    surface_darken(screenSurface);   // 0x1005e1b0
    image = surface_load_cached(L"seldisplay.bmp", 0x10);
    surface_blit(screenSurface, 0x6c, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    overlay = button_create(screenSurface, 0x6c, 0x32, 0, getLocalizedImageName(L"seldisplay_overlay.bmp"),   // 0x1005e1b0
                            getLocalizedImageName(L"seldisplay_overlay.bmp"),
                            getLocalizedImageName(L"seldisplay_overlay.bmp"));
    okButton = button_create_standard(screenSurface, 0, 0x16a, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(okButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_OKBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    adapterList = listbox_create(screenSurface, 0xc0, 0x7a, 0xe0, 0x4e, 0, TEXTCOLOR_LIGHT_BROWN);   // 0x100676e4, 0x1005e1b0
    adapterScrollbar = scrollbar_create(screenSurface, 0x8a, 0x5e, 0x10, 0xc5, 0);   // 0x100673e8, 0x1005e1b0
    adapterList->selected = 0;   // 0x100676e4
    fillAdapterList();
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    while (!done) {
        event = event_get();
        if (event) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == okButton)
                    done = true;
                break;
            case UIEVENT_PRESS:
                if (event->element == adapterScrollbar) {   // 0x100673e8
                    if (adapterScrollbar->position < 0)   // 0x100673e8
                        adapterScrollbar->position = 0;   // 0x100673e8
                    adapterList->first = adapterScrollbar->position;   // 0x100676e4, 0x100673e8
                    listbox_draw(adapterList);   // 0x100676e4
                }
                break;
            case UIEVENT_KEY:
                switch (event->key) {
                case UIKEY_ESCAPE:
                    gfx_update();
                    done = true;
                    break;
                case UIKEY_ENTER:
                    done = true;
                    break;
                }
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    chosenAdapter = adapterList->selected;   // 0x10067968, 0x100676e4
    if (chosenAdapter == -1)   // 0x10067968
        chosenAdapter = 0;   // 0x10067968
    file = fopen("eqdevice.txt", "w");
    if (file) {
        wcscpy(savedAdapter, adapterDescriptions[chosenAdapter]);   // 0x100676e8, 0x100678e8, 0x10067968
        fwrite(savedAdapter, 0x100, 1, file);   // 0x100676e8
        fclose(file);
    }
    button_destroy(okButton);
    button_destroy(overlay);
    listbox_destroy(adapterList);   // 0x100676e4
    scrollbar_destroy(adapterScrollbar);   // 0x100673e8
    surface_release(image);
    dialog_pop();
    return chosenAdapter;   // 0x10067968
}
