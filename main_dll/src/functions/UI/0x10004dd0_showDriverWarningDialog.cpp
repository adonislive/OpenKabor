#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "UI.h"
#include "Comms.h"
#include "TextStyles.h"

// 0x10004dd0 -- warns when isDriverAccepted finds another driver than the ones in drivers.txt. With "don't show again" it keeps the
// two drivers and the version, one after the other, in eqclient.ini as DriverScreenIgnore. Mistake of the DLL: it has a text for one driver only, but
// shows it when the second one is a space. drivers.txt has none like that, and without a second one there is no warning at all
void __cdecl showDriverWarningDialog()
{
    wchar_t driver1[0x200];
    wchar_t text[0x400];
    wchar_t driver2[0x200];
    wchar_t version[0x200];
    wchar_t description[0x200];
    UISurface *image;
    UIButton *ok;
    UITextBox *box;
    UICheckbox *ignore;
    UIEvent *event;
    int font;
    bool done;

    if (!isDriverAccepted(driver1, driver2, version, description)) {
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
        ignore = checkbox_create(screenSurface, 0xd2, 0x13b, L"chekbox1.bmp", L"chekbox2.bmp", 0, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                                 eqText.strings[DONT_SHOW_AGAIN], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
        memset(sisaScratchBuffer, 0, 0x20000);   // 0x101eb590; 0x20000 is its length in characters, so only the first half is cleared
        swprintf(text, eqText.strings[VIDEO_DRIVER_INSTALLED], description, version);   // 0x1007ff60
        wcscpy(sisaScratchBuffer, text);   // 0x101eb590
        if (driver2[0] == L' ') {                // both branches end with the same wcscat; the DLL has it twice
            swprintf(text, eqText.strings[VIDEO_DRIVER_WARNING], driver1);   // 0x1007ff60
            wcscat(sisaScratchBuffer, text);   // 0x101eb590
        }
        else {
            swprintf(text, eqText.strings[VIDEO_TWO_DRIVERS_WARNING], driver1, driver2);   // 0x1007ff60
            wcscat(sisaScratchBuffer, text);   // 0x101eb590
        }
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
                    switch (event->key) {
                    case UIKEY_ENTER:
                    case UIKEY_ESCAPE:
                        done = true;
                        break;
                    }
                    break;
                }
                free(event);
            }
        }
        if (ignore->checked) {
            swprintf(text, L"%s%s%s", driver1, driver2, version);
            WritePrivateProfileStringA("Defaults", "DriverScreenIgnore", OutgoingConvert(text), ".\\eqclient.ini");
        }
        textbox_destroy(box);
        button_destroy(ok);
        checkbox_destroy(ignore);
        dialog_pop();
    }
}
