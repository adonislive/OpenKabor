#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "UI.h"
#include "Comms.h"
#include "TextStyles.h"

// 0x100021e0 -- warns that files of Shadows of Luclin are missing, when 0x10002190 says so. Returns true when the player asked not to see it again
bool __cdecl showLuclinWarningDialog(int flags)
{
    UISurface *image;
    UIButton *ok;
    UITextBox *box;
    UICheckbox *checkbox;
    UIEvent *event;
    int font;
    bool done, dontShowAgain;

    if (needsLuclinWarning(flags)) {
        dialog_push();
        surface_darken(screenSurface);   // 0x1005e1b0
        done = false;
        image = surface_load_cached(L"dialogmedium.bmp", 0x10);
        surface_blit(screenSurface, 0x55, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
        surface_release(image);
        ok = button_create_standard(screenSurface, 0, 0x1a9, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_SMALL);   // 0x1005e1b0
        font = text_fit_font(screenSurface, 0x50, 0x22, eqText.strings[SISATEXT_OKBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
        button_text(ok, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_OKBUTTON], font, 0);   // 0x1007ff60
        box = textbox_create(screenSurface, 0x87, 0x64, 0x172, 0xc8, 0x14, TEXTCOLOR_DARK_BROWN, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
        checkbox = checkbox_create(screenSurface, 0xd2, 0x13b, L"chekbox1.bmp", L"chekbox2.bmp", 0, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                                   eqText.strings[DONT_SHOW_AGAIN], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
        memset(sisaScratchBuffer, 0, 0x20000);   // 0x101eb590; 0x20000 is its length in characters, so only the first half is cleared
        wcsncpy(sisaScratchBuffer, eqText.strings[LUCLIN_FILES_MISSING], 0x20000);   // 0x101eb590, 0x1007ff60
        textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
        while (!done) {
            event = event_get();
            if (event != 0) {
                switch (event->type) {
                case UIEVENT_CLICK:
                    if (event->element == ok)
                        done = true;
                    break;
                case UIEVENT_KEY:
                    if (event->key == UIKEY_ENTER || event->key == UIKEY_ESCAPE)
                        done = true;
                    break;
                }
                free(event);
            }
        }
        dontShowAgain = checkbox->checked != 0;
        textbox_destroy(box);
        button_destroy(ok);
        checkbox_destroy(checkbox);
        dialog_pop();
        return dontShowAgain;
    }
    return false;
}
