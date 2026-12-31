#include "Expansion.h"

// 0x10029350 -- the screen to choose the expansion to register. Returns the next screen. In this version only a button that is never made
// (0x10019990) leads here; 0x1002aaf0 took this screen's place
short __cdecl displayExpansionChoiceScreen()
{
    UIButton *velious = 0;
    UIButton *kunark = 0;
    UIButton *luclin = 0;
    UIButton *trilogy = 0;
    UIButton *unused1 = 0;
    UIButton *unused2 = 0;
    short next = returnScreen;   // 0x1005877e
    bool done = false;
    int count = 0;

    surface_background(screenSurface, L"news.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txeq_upgrd.bmp"), 0, 0);   // 0x1005e1b0
    UIButton *backButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    int font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_PREVBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(backButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_PREVBUTTON], font, 0);   // 0x1007ff60
    text_draw_centered(screenSurface, 0x140, 0x4d, TEXTCOLOR_BLACK, eqText.strings[REGISTER_DIRECTIONS], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    countExpansions(&count, 3);
    createExpansionUpgradeButtons(&kunark, &velious, &luclin, &trilogy, &unused1, &unused2, count);
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    do {
        UIEvent *event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == backButton) {
                    event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                } else if (event->element == kunark) {
                    next = SCREEN_KUNARK;
                    done = true;
                } else if (event->element == velious) {
                    next = SCREEN_VELIOUS;
                    done = true;
                } else if (event->element == luclin) {
                    next = SCREEN_LUCLIN;
                    done = true;
                } else if (event->element == trilogy) {
                    next = SCREEN_TRILOGY;
                    done = true;
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    done = true;
                }
                break;
            }
            free(event);
        }
    } while (!done);
    cursorVisible = false;   // 0x1005e174
    element_destroy_all(screenSurface);   // 0x1005e1b0
    event_clear(0);
    return next;
}
