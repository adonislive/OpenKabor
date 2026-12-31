#include "Account.h"

// 0x10019f90 -- the account's history, from the server. Always returns SCREEN_ACCOUNT. Mistake of the DLL: left with Escape before the server answers,
// it doesn't close the dialog that says to wait; no harm, because no button leads here in this version
short __cdecl displayAccountHistoryScreen()
{
    UIButton *okButton;
    UIEvent *event;
    int message;
    bool done;

    done = false;
    surface_background(screenSurface, L"news.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txaccount.bmp"), 0, 0);   // 0x1005e1b0
    okButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(okButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_OKBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    historyList = listbox_create(screenSurface, 0x32, 0x4a, 0x210, 0x150, UILIST_NO_SELECTION, TEXTCOLOR_DARK_BROWN);   // 0x1005e2b8, 0x1005e1b0
    historyScrollbar = scrollbar_create(screenSurface, 0x265, 0x3d, 0x10, 0x170, 0);   // 0x1005e25c, 0x1005e1b0
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    if (accountState != -1) {   // 0x1005e294
        historyFirst = 0;   // 0x1005e7cc
        requestAccountHistory(historyFirst, 99);   // 0x1005e7cc
    } else {
        done = true;
    }
    wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_WAITING_HISTORY]);   // 0x101eb590, 0x1007ff60
    waitDialogOpen = true;   // 0x1005e7b4
    showWaitDialog(sisaScratchBuffer);   // 0x101eb590
    while (!done) {
        message = processRegistrationMessages();
        if (message != 0 && waitDialogOpen) {   // 0x1005e7b4
            waitDialogOpen = false;   // 0x1005e7b4
            closeWaitDialog();
        }
        switch (message) {
        case SISA_CONNECTION_LOST:
            wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_LOSTCON]);   // 0x101eb590, 0x1007ff60
        case SISAMSG_ERROR:
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            break;
        }
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    done = true;
                }
                break;
            case UIEVENT_PRESS:
                if (event->element == historyScrollbar) {   // 0x1005e25c
                    historyList->first = historyScrollbar->position;   // 0x1005e2b8, 0x1005e25c
                    listbox_draw(historyList);   // 0x1005e2b8
                }
                break;
            case UIEVENT_CLICK:
                if (event->element == okButton)
                    event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    button_destroy(okButton);
    listbox_destroy(historyList);   // 0x1005e2b8
    scrollbar_destroy(historyScrollbar);   // 0x1005e25c
    event_clear(0);
    return SCREEN_ACCOUNT;
}
