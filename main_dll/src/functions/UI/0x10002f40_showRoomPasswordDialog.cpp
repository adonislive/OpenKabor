#include <stdlib.h>
#include <wchar.h>
#include "UI.h"
#include "Comms.h"
#include "TextStyles.h"

// 0x10002f40 -- asks for the password of the private chat room passwordRoomName and puts it into roomPassword; an empty one when the player gives
// up
void __cdecl showRoomPasswordDialog()
{
    UISurface *image;
    UIButton *overlay;                  // drawn over the picture, in the player's language; one pixel in English. Made as a button
    UIButton *cancel;
    UIButton *ok;
    UIInputField *field;
    UIEvent *event;
    int font;
    bool done;

    dialog_push();
    surface_darken(screenSurface);   // 0x1005e1b0
    done = false;
    image = surface_load_cached(L"entrroom.bmp", 0x10);
    surface_blit(screenSurface, 0x6c, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    overlay = button_create(screenSurface, 0x6c, 0x32, 0, getLocalizedImageName(L"entrroom_overlay.bmp"),   // 0x1005e1b0
                            getLocalizedImageName(L"entrroom_overlay.bmp"), getLocalizedImageName(L"entrroom_overlay.bmp"));
    cancel = button_create_standard(screenSurface, 0x214, 0x145, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    ok = button_create_standard(screenSurface, 0x6c, 0x145, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_CANCELBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_ENTERBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(cancel, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELBUTTON], font, 0);   // 0x1007ff60
    button_text(ok, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_ENTERBUTTON], font, 0);   // 0x1007ff60
    text_draw(screenSurface, 0x9d, 0x6f, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_TAB_ENTERNAME], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0x15a, 0x6f, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_TAB_ENTERCREATOR], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0x9d, 0xaf, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_TAB_ENTERPASSWORD], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0x9d, 0x82, TEXTCOLOR_LAVENDER, passwordRoomName, TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1022b648
    text_draw(screenSurface, 0x15a, 0x82, TEXTCOLOR_LAVENDER, passwordRoomCreator, TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1022b6c8
    field = input_create(screenSurface, 0x9d, 0xc2, 0x118, 0x10, 0x11, 0, TEXTSIZE_NORMAL, TEXTCOLOR_LAVENDER, 0);   // 0x1005e1b0
    input_focus(field);
    while (!done) {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == ok || event->element == field) {
                    wcscpy(roomPassword, field->text);   // 0x10061aa4
                    done = true;
                }
                else if (event->element == cancel) {
                    wcscpy(roomPassword, emptyWideText);   // 0x10061aa4, 0x1005e12c
                    done = true;
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    done = true;
                    wcscpy(roomPassword, emptyWideText);   // 0x10061aa4, 0x1005e12c
                }
                break;
            }
            free(event);
        }
    }
    button_destroy(cancel);
    button_destroy(ok);
    input_destroy(field);
    surface_release(image);
    button_destroy(overlay);
    dialog_pop();
}
