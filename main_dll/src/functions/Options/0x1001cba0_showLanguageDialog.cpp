#include <stdlib.h>
#include "Options.h"
#include "Language.h"
#include "TextStyles.h"

// 0x1001cba0 -- the dialog that asks for the language. Saves it in eqfecfg.cfg, loads its texts and fonts, and returns its LANGUAGE_ word. With one
// language only, it takes English without asking and returns 0. Escape and Enter do the same as the button. Mistake of the DLL: it waits for the
// scrollbar of the adapter list (0x100673e8) instead of its own, so its own doesn't move the list
short __cdecl showLanguageDialog()
{
    bool done;
    int count;
    int language;
    UISurface *image;
    UIButton *overlay;                  // drawn over the picture, in the player's language; one pixel in English. Made as a button
    UIButton *okButton;
    UIEvent *event;

    count = countAvailableLanguages();
    if (count == 1) {
        if (getConfigFileReader(true, "eqfecfg.cfg")->language != LANGUAGE_ENGLISH) {
            getConfigFileReader(true, "eqfecfg.cfg")->language = LANGUAGE_ENGLISH;
            getConfigFileReader(true, "eqfecfg.cfg")->updateConfigValue("[LANGUAGE]", LANGUAGE_ENGLISH);
            eqText.reloadTexts();   // 0x1007ff60
            setFontsByLanguage();
        }
        return 0;
    }
    done = false;
    dialog_push();
    surface_darken(screenSurface);   // 0x1005e1b0
    image = surface_load_cached(L"seldisplay.bmp", 0x10);
    surface_blit(screenSurface, 0x6c, 0x32, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    overlay = button_create(screenSurface, 0x6c, 0x32, 0, getLocalizedImageName(L"seldisplay_overlay.bmp"),   // 0x1005e1b0
                            getLocalizedImageName(L"seldisplay_overlay.bmp"),
                            getLocalizedImageName(L"seldisplay_overlay.bmp"));
    okButton = button_create_standard(screenSurface, 0, 0x16a, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(okButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_OKBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    languageList = listbox_create(screenSurface, 0xc0, 0x7a, 0xe0, count * 13, 0, TEXTCOLOR_LIGHT_BROWN);   // 0x10067628, 0x1005e1b0
    languageScrollbar = scrollbar_create(screenSurface, 0x8a, 0x5e, 0x10, 0xc5, 0);   // 0x100633e4, 0x1005e1b0
    languageList->selected = 0;   // 0x10067628
    fillLanguageList();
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
                    if (languageScrollbar->position < 0)   // 0x100633e4
                        languageScrollbar->position = 0;   // 0x100633e4
                    languageList->first = languageScrollbar->position;   // 0x10067628, 0x100633e4
                    listbox_draw(languageList);   // 0x10067628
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
    language = getLanguageFromName(listbox_get_row(languageList, languageList->selected)->text);   // 0x10067628
    getConfigFileReader(true, "eqfecfg.cfg")->language = language;
    // reads it back: with language itself the bytes differ
    getConfigFileReader(true, "eqfecfg.cfg")->updateConfigValue("[LANGUAGE]", getConfigFileReader(true, "eqfecfg.cfg")->language);
    eqText.reloadTexts();   // 0x1007ff60
    setFontsByLanguage();
    button_destroy(okButton);
    button_destroy(overlay);
    listbox_destroy(languageList);   // 0x10067628
    scrollbar_destroy(languageScrollbar);   // 0x100633e4
    surface_release(image);
    dialog_pop();
    return getConfigFileReader(true, "eqfecfg.cfg")->language;
}
