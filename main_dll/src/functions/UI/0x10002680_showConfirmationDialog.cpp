#include <stdlib.h>
#include <wchar.h>
#include "UI.h"
#include "Language.h"
#include "TextStyles.h"

// 0x10002680 -- shows a text with one button, or two when the argument no isn't 0; the dialog is larger for Korean and for more than 220 characters.
// Returns true after the yes button or Enter, false after the no button or Escape.
// Mistake of the DLL: a text of 0x800 characters or more runs over the array copy; nothing checks how long the server's texts are
bool __cdecl showConfirmationDialog(UISurface *surface, const wchar_t *text, const wchar_t *yes, const wchar_t *no)
{
    wchar_t copy[0x800];
    UISurface *image;
    UITextBox *box;
    UIEvent *event;
    UIButton *yesButton;
    UIButton *noButton;
    int font;
    bool done, large, result;

    wcscpy(copy, text);
    dialog_push();
    surface_darken(surface);
    noButton = 0;
    done = false;
    result = false;
    large = false;
    if (getConfigFileReader(true, "eqfecfg.cfg")->language != LANGUAGE_KOREAN && wcslen(text) <= 0xdc) {
        image = surface_load_cached(L"dialog.bmp", 0x10);
        surface_blit(surface, 0xaa, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);
    }
    else {
        large = true;
        image = surface_load_cached(L"dialogmedium.bmp", 0x10);
        surface_blit(surface, 0x55, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);
    }
    surface_release(image);
    if (no != 0) {
        if (large) {
            noButton = button_create_standard(surface, 0x22b, 0x1a9, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_SMALL);
            yesButton = button_create_standard(surface, 0x55, 0x1a9, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_SMALL);
        }
        else {
            noButton = button_create_standard(surface, 0x1d6, 0x11c, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_SMALL);
            yesButton = button_create_standard(surface, 0xaa, 0x11c, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_SMALL);
        }
        font = text_fit_font(surface, 0x50, 0x22, no, 0x19, 0);
        font = text_fit_font(surface, 0x50, 0x22, yes, font, 0);
        button_text(noButton, TEXTCOLOR_BLACK, no, font, 0);
        button_text(yesButton, TEXTCOLOR_BLACK, yes, font, 0);
    }
    else {
        if (large)
            yesButton = button_create_standard(surface, 0, 0x1a9, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_SMALL);
        else
            yesButton = button_create_standard(surface, 0, 0x11c, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_SMALL);
        font = text_fit_font(surface, 0x50, 0x22, yes, 0x19, 0);
        button_text(yesButton, TEXTCOLOR_BLACK, yes, font, 0);
    }
    if (large)
        box = textbox_create(surface, 0x87, 0x64, 0x172, 0x113, 0x14, TEXTCOLOR_DARK_BROWN, normalFont, 0);   // 0x1005e1c0
    else
        box = textbox_create(surface, 0xdc, 0x64, 0xc8, 0x86, 0xa, TEXTCOLOR_DARK_BROWN, normalFont, 0);   // 0x1005e1c0
    textbox_add_lines(box, copy);
    while (!done) {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == yesButton) {
                    done = true;
                    result = true;
                }
                else if (event->element == noButton)
                    done = true;
                break;
            case UIEVENT_KEY:
                switch (event->key) {
                case UIKEY_ENTER:
                    done = true;
                    result = true;
                    break;
                case UIKEY_ESCAPE:
                    done = true;
                    break;
                }
                break;
            }
            free(event);
        }
    }
    textbox_destroy(box);
    button_destroy(yesButton);
    if (noButton != 0)
        button_destroy(noButton);
    dialog_pop();
    return result;
}
