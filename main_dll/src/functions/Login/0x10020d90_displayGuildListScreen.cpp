#include "Login.h"
#include <stdlib.h>
#include "TextStyles.h"

// 0x10020d90 -- the guild screen: the guilds and an EDIT button. An accepted guild can't be edited. Returns the next screen. Mistake of the DLL: with
// fewer guilds than fit, the scrollbar's position can be below 0 (0x100089a0) and becomes the list's first row; then a click on a row chooses one
// above it or none
short __cdecl displayGuildListScreen()
{
    short next = SCREEN_CHAT;
    bool done = false;
    UIButton *okButton = 0;
    UIScrollbar *scrollbar = 0;
    UIScrollableList *list = 0;
    bool quit = false;                  // next alone would do, but the bytes need the flag
    UIButton *editButton;
    UISurface *image;

    image = surface_load_cached(L"news.bmp", 0x10);
    surface_blit(screenSurface, 0, 0, image, 0, 0, image->width, image->height, 0);   // 0x1005e1b0
    surface_release(image);
    title_text(screenSurface, getLocalizedImageName(L"guilds.bmp"), 0, 0);   // 0x1005e1b0
    text_draw(screenSurface, 0x34, 0x4a, TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_DATE], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0x75, 0x4a, TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_STATUS], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0xfc, 0x4a, TEXTCOLOR_DARK_BROWN, eqText.strings[GUILD_NAME], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0x34, 0x4d, TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_LINE], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    sendNetworkCommand(SISAMSG_LIST_GUILDS);
    cursorVisible = false;   // 0x1005e174
    gfx_update();
    while (!done) {
        UIEvent *event;

        switch (SisaServerMsgLoop()) {
        case SISAMSG_GUILD:
            next = SCREEN_GUILD_FORM;
            done = true;
            break;
        case SISAMSG_LIST_GUILDS:
            if (!okButton) {
                okButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_LARGE);   // 0x1005e1b0
                button_text(okButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_OKBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
                editButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_LARGE);   // 0x1005e1b0
                button_text(editButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_EDITBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
                scrollbar = scrollbar_create(screenSurface, 0x265, 0x3d, 0x10, 0x170, 0);   // 0x1005e1b0
                list = listbox_create(screenSurface, 0x34, 0x5e, 0x212, 0x139, 0, TEXTCOLOR_LIGHT_BROWN);   // 0x1005e1b0
                fillGuildList(list, scrollbar);
                cursorVisible = true;   // 0x1005e174
            }
            break;
        case SISAMSG_ERROR:
            cursorVisible = true;   // 0x1005e174
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            break;
        case SISAMSG_QUIT:
            quit = true;
            done = true;
            break;
        }
        event = event_get();
        if (event) {
            switch (event->type) {
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    done = true;
                }
                break;
            case UIEVENT_PRESS:
                if (event->element == scrollbar) {
                    list->first = scrollbar->position;
                    listbox_draw(list);
                }
                break;
            case UIEVENT_CLICK:
                if (event->element == okButton) {
                    event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                } else if (event->element == editButton) {
                    int row = list->selected;

                    if (row < guildCount && row >= 0) {   // 0x1007f714
                        if (guildRows[row].status != GUILDSTATUS_ACCEPTED) {   // 0x10069f28
                            pack_begin(SISAMSG_GUILD);
                            pack_string(guildRows[row].name);   // 0x10069f28
                            sendPackedMessage();
                            cursorVisible = false;   // 0x1005e174
                        } else {
                            showConfirmationDialog(screenSurface, eqText.strings[GUILD_APPROVE_NO_EDIT],   // 0x1005e1b0, 0x1007ff60
                                                   eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                        }
                    }
                }
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    if (okButton) {
        button_destroy(okButton);
        button_destroy(editButton);
        listbox_destroy(list);
        scrollbar_destroy(scrollbar);
    }
    event_clear(0);
    if (quit)
        next = SCREEN_QUIT;
    return next;
}
