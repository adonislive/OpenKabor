#include <stdlib.h>
#include <wchar.h>
#include "UI.h"
#include "Comms.h"
#include "TextStyles.h"

// 0x10003210 -- the dialog for a new account password: the old one, then the new one twice. Returns true with the new one in the argument password. It
// needs at least four characters and no space or apostrophe. Small and capital letters count as equal in both comparisons
bool __cdecl showChangePasswordDialog(wchar_t *password)
{
    UISurface *image;
    UIButton *overlay;                  // drawn over the picture, in the player's language; one pixel in English. Made as a button
    UIButton *cancel;
    UIButton *ok;
    UIInputField *current;
    UIInputField *newPassword;
    UIInputField *again;
    UIEvent *event;
    int font;
    bool done, result;

    dialog_push();
    surface_darken(screenSurface);   // 0x1005e1b0
    done = false;
    result = false;
    image = surface_load_cached(L"chpass.bmp", 0x10);
    surface_blit(screenSurface, 0x6c, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    overlay = button_create(screenSurface, 0x6c, 0x32, 0, getLocalizedImageName(L"chpass_overlay.bmp"),   // 0x1005e1b0
                            getLocalizedImageName(L"chpass_overlay.bmp"), getLocalizedImageName(L"chpass_overlay.bmp"));
    cancel = button_create_standard(screenSurface, 0x214, 0x15e, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    ok = button_create_standard(screenSurface, 0x6c, 0x15e, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_CANCELBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_OKBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(cancel, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELBUTTON], font, 0);   // 0x1007ff60
    button_text(ok, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_OKBUTTON], font, 0);   // 0x1007ff60
    text_draw(screenSurface, 0xa1, 0x6f, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_TAB_ENTEROLDPASSWORD], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0xa1, 0xaf, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_TAB_ENTERPASSWORD], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0xa1, 0xef, TEXTCOLOR_WHITE, eqText.strings[SISATEXT_TAB_ENTERPASSWORD1], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    current = input_create(screenSurface, 0xa1, 0x82, 0x118, 0x10, 0x11, 0, TEXTSIZE_NORMAL, TEXTCOLOR_LAVENDER, 0);   // 0x1005e1b0
    newPassword = input_create(screenSurface, 0xa1, 0xc2, 0x118, 0x10, 0x11, 0, TEXTSIZE_NORMAL, TEXTCOLOR_LAVENDER, 0);   // 0x1005e1b0
    again = input_create(screenSurface, 0xa1, 0x102, 0x118, 0x10, 0x11, 0, TEXTSIZE_NORMAL, TEXTCOLOR_LAVENDER, 0);   // 0x1005e1b0
    input_make_password(current);
    input_make_password(newPassword);
    input_make_password(again);
    input_focus(current);
    while (!done) {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    done = true;
                    result = false;
                }
                break;
            case UIEVENT_NEXT_FIELD:
                if (event->element == current)
                    input_focus(newPassword);
                else if (event->element == newPassword)
                    input_focus(again);
                else if (event->element == again)
                    input_focus(current);
                break;
            case UIEVENT_PREVIOUS_FIELD:
                if (event->element == again)
                    input_focus(newPassword);
                else if (event->element == newPassword)
                    input_focus(current);
                else if (event->element == current)
                    input_focus(again);
                break;
            case UIEVENT_CLICK:
                if (event->element == ok || event->element == again) {
                    if (wcsicmp(accountPassword, current->text) != 0)   // 0x1022c96c
                        showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_OLDPASS_ERROR],   // 0x1005e1b0, 0x1007ff60
                                               eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    else {
                        clearIfOnlySpaces(newPassword->text);
                        clearIfOnlySpaces(again->text);
                        if (wcslen(newPassword->text) >= 4 && wcslen(again->text) >= 4 && wcsicmp(newPassword->text, again->text) == 0 &&
                            wcschr(newPassword->text, L'\'') == 0 && wcschr(newPassword->text, L' ') == 0 &&
                            wcschr(again->text, L'\'') == 0 && wcschr(again->text, L' ') == 0) {
                            wcscpy(password, newPassword->text);
                            done = true;
                            result = true;
                        }
                        else
                            showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_CHPASS_ERROR],   // 0x1005e1b0, 0x1007ff60
                                                   eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    }
                }
                else if (event->element == newPassword)
                    input_focus(again);
                else if (event->element == current)
                    input_focus(newPassword);
                else if (event->element == cancel) {
                    result = false;
                    done = true;
                }
                break;
            }
            free(event);
        }
    }
    button_destroy(cancel);
    button_destroy(ok);
    input_destroy(current);
    input_destroy(newPassword);
    input_destroy(again);
    surface_release(image);
    button_destroy(overlay);
    dialog_pop();
    return result;
}
