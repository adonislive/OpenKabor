#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "Expansion.h"

// 0x1002a010 -- the screen for a Luclin key, which begins with L or S; an S key can also make a new account, so the screen asks first. Returns the
// next screen, negative when the key was good (see Screens.h)
short __cdecl displayLuclinUpgradeScreen()
{
    bool waitOpen = false;
    bool waitingForAnswer = false;
    short next = returnScreen;   // 0x1005877e
    bool done = false;
    bool quit = false;
    bool enabled = false;

    surface_background(screenSurface, L"news.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"eq_luclin_upgrad.bmp"), 0, 0);   // 0x1005e1b0
    UIButton *backButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    UIButton *nextButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    int font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_PREVBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_NEXTBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(backButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_PREVBUTTON], font, 0);   // 0x1007ff60
    button_text(nextButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_NEXTBUTTON], font, 0);   // 0x1007ff60
    UITextBox *box = textbox_create(screenSurface, 0x34, 0x4d, 0x208, 0x12c, 0xf, TEXTCOLOR_BLUE, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    wcscpy(sisaScratchBuffer, eqText.strings[LUCLIN_UPGRADE1]);   // 0x101eb590, 0x1007ff60
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    textbox_add_lines(box, L"\n");
    wcscpy(sisaScratchBuffer, eqText.strings[LUCLIN_UPGRADE2]);   // 0x101eb590, 0x1007ff60
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    textbox_add_lines(box, L"\n");
    wcscpy(sisaScratchBuffer, eqText.strings[LUCLIN_UPGRADE3]);   // 0x101eb590, 0x1007ff60
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    expansionKeyField = 0;   // 0x101e8908
    createFormInputField(0xb8, 0x132, eqText.strings[ACCOUNT_KEY], &expansionKeyField, 0x1a, 0);   // 0x1007ff60, 0x101e8908
    cursorVisible = true;   // 0x1005e174
    gfx_update();

    do {
        int message = SisaServerMsgLoop();
        if (message != 0)
            waitingForAnswer = false;
        switch (message) {
        case SISAMSG_QUIT:
            quit = true;
            done = true;
            break;
        case SISAMSG_VELIOUS_ENABLED:
            if (waitOpen) {
                waitOpen = false;
                closeWaitDialog();
            }
            swprintf(sisaScratchBuffer, eqText.strings[EXPANSION_ENABLED], eqText.strings[SISATEXT_VELIOUS],   // 0x101eb590, 0x1007ff60
                eqText.strings[SISATEXT_VELIOUS]);   // 0x1007ff60
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            done = true;
            break;
        case SISAMSG_KUNARK_ENABLED:
            if (waitOpen) {
                waitOpen = false;
                closeWaitDialog();
            }
            swprintf(sisaScratchBuffer, eqText.strings[EXPANSION_ENABLED], eqText.strings[SISATEXT_KUNARK],   // 0x101eb590, 0x1007ff60
                eqText.strings[SISATEXT_KUNARK]);   // 0x1007ff60
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            done = true;
            break;
        case SISAMSG_EXPANSION_KEY:
        case SISAMSG_LUCLIN_ENABLED:
        case SISAMSG_TRILOGY_ENABLED:
            if (waitOpen) {
                waitOpen = false;
                closeWaitDialog();
            }
            swprintf(sisaScratchBuffer, eqText.strings[EXPANSION_ENABLED], eqText.strings[LUCLIN_LABEL],   // 0x101eb590, 0x1007ff60
                eqText.strings[LUCLIN_LABEL]);   // 0x1007ff60
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            done = true;
            enabled = true;
            break;
        case SISAMSG_ERROR:
            if (waitOpen) {
                waitOpen = false;
                closeWaitDialog();
            }
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            break;
        }

        UIEvent *event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == backButton) {
                    event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                } else if (event->element == nextButton && !waitingForAnswer) {
                    if (wcslen(expansionKeyField->text) == 0) {   // 0x101e8908
                        showConfirmationDialog(screenSurface, eqText.strings[ERROR_MUST_ENTER_KEY],   // 0x1005e1b0, 0x1007ff60
                                               eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    } else if (wcslen(expansionKeyField->text) < 10) {   // 0x101e8908
                        showConfirmationDialog(screenSurface, eqText.strings[ERROR_KEY_SHORT],   // 0x1005e1b0, 0x1007ff60
                                               eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    } else {
                        if ((expansionKeyField->text[0] == L'S' || expansionKeyField->text[0] == L's')   // 0x101e8908
                            && !showConfirmationDialog(screenSurface, eqText.strings[LUCLIN_UPGRADE_OR_CREATE],   // 0x1005e1b0, 0x1007ff60
                                    eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60; NO: nothing is sent
                            break;
                        if (expansionKeyField->text[0] != L'L' && expansionKeyField->text[0] != L'l'   // 0x101e8908
                            && expansionKeyField->text[0] != L'S' && expansionKeyField->text[0] != L's') {   // 0x101e8908
                            showConfirmationDialog(screenSurface, eqText.strings[NOT_LUCLIN_KEY],   // 0x1005e1b0, 0x1007ff60
                                                   eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                            break;
                        }
                        waitingForAnswer = true;
                        pack_begin(SISAMSG_EXPANSION_KEY);
                        pack_string(OutgoingConvert(expansionKeyField->text));   // 0x101e8908
                        sendPackedMessage();
                        wcscpy(sisaScratchBuffer, eqText.strings[SUBMIT_KEY]);   // 0x101eb590, 0x1007ff60
                        showWaitDialog(sisaScratchBuffer);   // 0x101eb590
                        waitOpen = true;
                    }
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

    if (waitOpen)
        closeWaitDialog();
    cursorVisible = false;   // 0x1005e174
    textbox_destroy(box);
    element_destroy_all(screenSurface);   // 0x1005e1b0
    event_clear(0);
    if (quit)
        next = SCREEN_QUIT;
    if (enabled)
        return -next;
    return next;
}