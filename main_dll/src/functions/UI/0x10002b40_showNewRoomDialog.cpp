#include <stdlib.h>
#include <wchar.h>
#include "UI.h"
#include "Comms.h"
#include "TextStyles.h"

// 0x10002b40 -- the dialog for a new chat room, or for a guild's. The argument name is what its field begins with. Mistake of the DLL: a missing name or
// password is reported, but the dialog closes all the same
void __cdecl showNewRoomDialog(UISurface *surface, const wchar_t *name, bool guild)
{
    UISurface *image;
    UIButton *overlay;                  // drawn over the picture, in the player's language; one pixel in English. Made as a button
    UIButton *cancel;
    UIButton *create;
    UIEvent *event;
    int font;
    bool done;

    dialog_push();
    surface_darken(surface);
    done = false;
    image = surface_load_cached(L"cretchat.bmp", 0x10);
    surface_blit(surface, 0x7e, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);
    overlay = button_create(surface, 0x7e, 0x32, 0, getLocalizedImageName(L"cretchat_overlay.bmp"),
                            getLocalizedImageName(L"cretchat_overlay.bmp"), getLocalizedImageName(L"cretchat_overlay.bmp"));
    resetNewRoomKind();
    cancel = button_create_standard(surface, 0x171, 0xf4, 0, UISTANDARD_MEDIUM);
    create = button_create_standard(surface, 0x171, 0xc1, 0, UISTANDARD_MEDIUM);
    font = text_fit_font(surface, 0x64, 0x22, eqText.strings[SISATEXT_CANCELBUTTON], 0x19, 0);   // 0x1007ff60
    font = text_fit_font(surface, 0x64, 0x22, eqText.strings[SISATEXT_CREATEBUTTON], font, 0);   // 0x1007ff60
    button_text(cancel, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELBUTTON], font, 0);   // 0x1007ff60
    button_text(create, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CREATEBUTTON], font, 0);   // 0x1007ff60
    text_draw(surface, 0xb3, 0x60, TEXTCOLOR_WHITE,
              guild ? eqText.strings[SISATEXT_TAB_GUILDNAME] : eqText.strings[SISATEXT_TAB_CHANNELNAME], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    roomNameField = input_create(surface, 0xb2, 0x71, 0x118, 0x10, 0x3f, 0, TEXTSIZE_NORMAL, TEXTCOLOR_LAVENDER, 0);   // 0x1005e118
    input_insert(roomNameField, name, 1);   // 0x1005e118
    input_focus(roomNameField);   // 0x1005e118
    passwordFieldImage = surface_load_cached(L"password.bmp", 0x10);   // 0x1005e120
    passwordFieldBackground = surface_create(passwordFieldImage->width, passwordFieldImage->height + 0x10, 0x10);   // 0x1005e124, 0x1005e120
    surface_blit(passwordFieldBackground, 0, 0, surface, 0xad, 0x80, passwordFieldBackground->width,   // 0x1005e124
                 passwordFieldBackground->height, 0);   // 0x1005e124
    roomPasswordField = 0;   // 0x1005e128
    if (guild) {
        newRoomKind = CHATROOM_GUILD;   // 0x101eb40c
        showRoomPasswordField();
        privateRoomCheckbox = 0;   // 0x1005e0e0
        if (wcslen(name) != 0)
            input_focus(roomPasswordField);   // 0x1005e128
        else
            input_focus(roomNameField);   // 0x1005e118
    }
    else
        privateRoomCheckbox = checkbox_create(surface, 0xae, 0xd6, L"chekbox1.bmp", L"chekbox2.bmp", newRoomKind, TEXTCOLOR_WHITE,   // 0x1005e0e0, 0x101eb40c
            eqText.strings[SISATEXT_ROOM_ACCESS_PRIVATE], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    while (!done) {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE)
                    done = true;
                break;
            case UIEVENT_PREVIOUS_FIELD:
            case UIEVENT_NEXT_FIELD:
                if (event->element == roomNameField) {   // 0x1005e118
                    if (roomPasswordField != 0)   // 0x1005e128
                        input_focus(roomPasswordField);   // 0x1005e128
                }
                else if (event->element == roomPasswordField)   // 0x1005e128
                    input_focus(roomNameField);   // 0x1005e118
                break;
            case UIEVENT_CLICK:
                if (event->element == create) {
                    requestNewRoom(guild);
                    done = true;
                }
                else if (event->element == cancel)
                    done = true;
                else if (event->element == roomNameField) {   // 0x1005e118
                    if (roomPasswordField != 0)   // 0x1005e128
                        input_focus(roomPasswordField);   // 0x1005e128
                    else {
                        requestNewRoom(guild);
                        done = true;
                    }
                }
                else if (event->element == roomPasswordField) {   // 0x1005e128
                    requestNewRoom(guild);
                    done = true;
                }
                break;
            case UIEVENT_PRESS:
                if (!guild && event->element == privateRoomCheckbox) {   // 0x1005e0e0
                    if (privateRoomCheckbox->checked == 1)   // 0x1005e0e0
                        showRoomPasswordField();
                    else
                        hideRoomPasswordField();
                }
                break;
            }
            free(event);
        }
    }
    button_destroy(cancel);
    button_destroy(create);
    input_destroy(roomNameField);   // 0x1005e118
    if (roomPasswordField != 0)   // 0x1005e128
        input_destroy(roomPasswordField);   // 0x1005e128
    if (privateRoomCheckbox != 0)   // 0x1005e0e0
        checkbox_destroy(privateRoomCheckbox);   // 0x1005e0e0
    surface_release(image);
    surface_release(passwordFieldImage);   // 0x1005e120
    surface_release(passwordFieldBackground);   // 0x1005e124
    button_destroy(overlay);
    dialog_pop();
}
