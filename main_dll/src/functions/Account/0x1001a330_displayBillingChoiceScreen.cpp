#include "Account.h"

// 0x1001a330 -- asks for which game to pay, EverQuest or Legends. The argument state isn't used. Returns the next screen.
// Mistake of the DLL: by their names, two pictures of each button change places: button_create takes the pressed one before the one for the mouse on it
short __cdecl displayBillingChoiceScreen(int state)
{
    UIButton *legendsButton;
    UIButton *normalButton;
    UIButton *backButton;
    UITextBox *legendsText;
    UITextBox *normalText;
    UIEvent *event;
    int width;
    int height;
    int font;
    int next;
    bool done;

    next = SCREEN_ACCOUNT;
    done = false;
    surface_background(screenSurface, L"news.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txbilling.bmp"), 0, 0);   // 0x1005e1b0
    legendsButton = button_create(screenSurface, 0x14f, 0x64, 0, L"legends_billing.bmp", L"legends_billing_over.bmp",   // 0x1005e1b0
                                  L"legends_billing_down.bmp");
    normalButton = button_create(screenSurface, 0x50, 0x6e, 0, L"eq_billing.bmp", L"eq_billing_over.bmp", L"eq_billing_down.bmp");   // 0x1005e1b0
    width = legendsButton->area.right - legendsButton->area.left;
    height = legendsButton->area.bottom - legendsButton->area.top;
    backButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_PREVBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(backButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_PREVBUTTON], font, 0);   // 0x1007ff60
    legendsText = textbox_create(screenSurface, 0x140, height + 0x64, width + 0x1e, 0xc8, 0x14, TEXTCOLOR_BLACK, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    normalText = textbox_create(screenSurface, 0x41, height + 0x64, width + 0x1e, 0xc8, 0x14, TEXTCOLOR_BLACK, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    // stays empty: the line of text goes there without it
    textbox_create(screenSurface, 0, 0x4b, 0x280, 0x19, 1, TEXTCOLOR_BLACK, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    wcsncpy(sisaScratchBuffer, eqText.strings[PREMIUM_BILLING_BLURB], 0x20000);   // 0x101eb590, 0x1007ff60
    sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
    textbox_add_lines(legendsText, sisaScratchBuffer);   // 0x101eb590
    wcsncpy(sisaScratchBuffer, eqText.strings[EQ_BILLING_BLURB], 0x20000);   // 0x101eb590, 0x1007ff60
    sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
    textbox_add_lines(normalText, sisaScratchBuffer);   // 0x101eb590
    text_draw_centered(screenSurface, 0x140, 0x4b, TEXTCOLOR_BLACK, eqText.strings[EQ_BILLING_DIRECTIONS], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    while (!done) {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    done = true;
                }
                break;
            case UIEVENT_CLICK:
                if (event->element == backButton) {
                    event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                } else if (event->element == legendsButton) {
                    next = SCREEN_BILLING_LEGENDS;
                    done = true;
                } else if (event->element == normalButton) {
                    next = SCREEN_BILLING_EQ;
                    done = true;
                }
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    element_destroy_all(screenSurface);   // 0x1005e1b0
    event_clear(0);
    return next;
}
