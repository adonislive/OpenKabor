#include <stdlib.h>
#include <wchar.h>
#include "UI.h"
#include "Comms.h"
#include "SisaMsg.h"
#include "TextStyles.h"

// 0x10003790 -- asks whether the billing shall end; yes needs the account's password. After the right one it stays open until the server answers.
// Returns true then, false when the player says no
bool __cdecl showEndBillingDialog()
{
    UISurface *image;
    UIButton *overlay;                  // drawn over the picture, in the player's language; one pixel in English. Made as a button
    UIButton *no;
    UIButton *yes;
    UIInputField *field;
    UITextBox *box;
    UIEvent *event;
    int font;
    bool done, result;

    dialog_push();
    surface_darken(screenSurface);   // 0x1005e1b0
    done = false;
    result = false;
    image = surface_load_cached(L"cancel.bmp", 0x10);
    surface_blit(screenSurface, 0x6c, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    overlay = button_create(screenSurface, 0x6c, 0x32, 0, getLocalizedImageName(L"cancel_overlay.bmp"),   // 0x1005e1b0
                            getLocalizedImageName(L"cancel_overlay.bmp"), getLocalizedImageName(L"cancel_overlay.bmp"));
    no = button_create_standard(screenSurface, 0x214, 0x15e, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    yes = button_create_standard(screenSurface, 0x6c, 0x15e, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_NOBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_YESBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(no, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_NOBUTTON], font, 0);   // 0x1007ff60
    button_text(yes, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_YESBUTTON], font, 0);   // 0x1007ff60
    text_draw(screenSurface, 0xa1, 0xf2, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_TAB_ENTEROLDPASSWORD], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    field = input_create(screenSurface, 0xa1, 0x104, 0x118, 0x10, 0x11, 0, TEXTSIZE_NORMAL, TEXTCOLOR_LAVENDER, 0);   // 0x1005e1b0
    input_make_password(field);
    input_focus(field);
    box = textbox_create(screenSurface, 0x9d, 0x6f, 0x14a, 0x86, 0x14, TEXTCOLOR_WHITE, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_CANCELACCOUNT_PROMPT]);   // 0x101eb590, 0x1007ff60
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    while (!done) {
        if (processLoginMessages() == SISAMSG_POLL)
            done = true;
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == yes) {
                    if (wcsicmp(accountPassword, field->text) != 0)   // 0x1022c96c
                        showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_OLDPASS_ERROR],   // 0x1005e1b0, 0x1007ff60
                                               eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    else {
                        sendNetworkCommand(SISAMSG_PASSWORD_MATCHED);
                        result = true;
                    }
                }
                else if (event->element == no) {
                    result = false;
                    done = true;
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    done = true;
                    result = false;
                }
                break;
            }
            free(event);
        }
    }
    button_destroy(no);
    button_destroy(yes);
    input_destroy(field);
    surface_release(image);
    textbox_destroy(box);
    button_destroy(overlay);
    dialog_pop();
    return result;
}
