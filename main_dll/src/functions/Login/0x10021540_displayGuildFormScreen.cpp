#include "Login.h"
#include <stdlib.h>
#include "TextStyles.h"

// 0x10021540 -- the guild form. Asks before a guild is accepted for good. Returns the next screen: SCREEN_GUILDS, or SCREEN_QUIT when the server says
// to quit
short __cdecl displayGuildFormScreen()
{
    bool done = false;
    bool quit = false;
    UISurface *image;
    UIButton *finishButton;
    UIButton *cancelButton;
    int i;
    short next = SCREEN_GUILDS;

    image = surface_load_cached(L"news.bmp", 0x10);
    surface_blit(screenSurface, 0, 0, image, 0, 0, image->width, image->height, 0);   // 0x1005e1b0
    surface_release(image);
    title_text(screenSurface, getLocalizedImageName(L"guilds.bmp"), 0, 0);   // 0x1005e1b0
    finishButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(finishButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_FINISHBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    cancelButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(cancelButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    createGuildForm();
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    while (!done) {
        UIEvent *event;

        switch (SisaServerMsgLoop()) {
        case SISAMSG_SAVE_GUILD:
            done = true;
            break;
        case SISAMSG_QUIT:
            quit = true;
            done = true;
            break;
        case SISAMSG_ERROR:
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            break;
        }
        event = event_get();
        if (event) {
            switch (event->type) {
            case UIEVENT_PREVIOUS_FIELD:
                if (event->element == focusedField) {   // 0x1005e1bc
                    for (i = 0; i < 3; i++) {
                        if (focusedField == guildFields[i])   // 0x1005e1bc, 0x1007f6e8
                            break;
                    }
                    i--;
                    if (i >= 0)
                        input_focus(guildFields[i]);   // 0x1007f6e8
                }
                break;
            case UIEVENT_NEXT_FIELD:
                if (event->element == focusedField) {   // 0x1005e1bc
                    for (i = 0; i < 3; i++) {
                        if (focusedField == guildFields[i])   // 0x1005e1bc, 0x1007f6e8
                            break;
                    }
                    i++;
                    if (i < 3)
                        input_focus(guildFields[i]);   // 0x1007f6e8
                    else
                        input_focus(guildFields[0]);   // 0x1007f6e8
                }
                break;
            case UIEVENT_CLICK:
                if (event->element == finishButton) {
                    if (!guildStatusRollout || guildStatusRollout->selected - 1 < GUILDSTATUS_ACCEPTED   // 0x10067d00
                        || showConfirmationDialog(screenSurface, eqText.strings[GUILD_APPROVE], eqText.strings[SISATEXT_YESBUTTON],   // 0x1005e1b0, 0x1007ff60
                            eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                        sendGuildForm();
                } else if (event->element == cancelButton) {
                    event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                } else if (event->element == focusedField) {   // 0x1005e1bc
                    for (i = 0; i < 3; i++) {
                        if (focusedField == guildFields[i])   // 0x1005e1bc, 0x1007f6e8
                            break;
                    }
                    i++;
                    if (i < 3)
                        input_focus(guildFields[i]);   // 0x1007f6e8
                    else
                        input_focus(guildFields[0]);   // 0x1007f6e8
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    next = SCREEN_GUILDS;
                    done = true;
                }
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    destroyGuildForm();
    button_destroy(finishButton);
    button_destroy(cancelButton);
    event_clear(0);
    if (quit)
        next = SCREEN_QUIT;
    return next;
}
