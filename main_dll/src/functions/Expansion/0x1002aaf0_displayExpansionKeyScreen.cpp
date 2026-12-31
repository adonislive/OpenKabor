#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "Expansion.h"

// 0x1002aaf0 -- the screen for the key of any expansion; the key's first letter says which one. Returns the next screen. Mistakes of the DLL: a NO to
// the question doesn't stop it: the key is sent with a message number that was never set; and ownedBox is never freed
short __cdecl displayExpansionKeyScreen()
{
    bool waitOpen = false;
    bool waitingForAnswer = false;
    short next = returnScreen;   // 0x1005877e
    bool done = false;
    bool quit = false;
    bool listed = false;

    surface_background(screenSurface, L"news.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txeq_upgrd.bmp"), 0, 0);   // 0x1005e1b0
    UIButton *backButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    UIButton *nextButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    int font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_PREVBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_NEXTBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(backButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_PREVBUTTON], font, 0);   // 0x1007ff60
    button_text(nextButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_NEXTBUTTON], font, 0);   // 0x1007ff60
    UITextBox *box = textbox_create(screenSurface, 0x34, 0x4d, 0x208, 0x12c, 0xf, TEXTCOLOR_BLUE, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    wcscpy(sisaScratchBuffer, eqText.strings[ANY_UPGRADE1]);   // 0x101eb590, 0x1007ff60
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    textbox_add_lines(box, L"\n");
    wcscpy(sisaScratchBuffer, eqText.strings[ANY_UPGRADE2]);   // 0x101eb590, 0x1007ff60
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    textbox_add_lines(box, L"\n");
    wcscpy(sisaScratchBuffer, eqText.strings[ANY_UPGRADE3]);   // 0x101eb590, 0x1007ff60
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    textbox_add_lines(box, L"\n");
    wcscpy(sisaScratchBuffer, eqText.strings[ANY_UPGRADE4]);   // 0x101eb590, 0x1007ff60
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    expansionKeyField = 0;   // 0x101e8908
    createFormInputField(0xb8, 0x132, eqText.strings[ACCOUNT_KEY], &expansionKeyField, 0x1a, 0);   // 0x1007ff60, 0x101e8908
    UITextBox *ownedBox = textbox_create(screenSurface, 0x34, 0x158, 0x208, 0x32, 4, TEXTCOLOR_BLUE, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    wcscpy(sisaScratchBuffer, eqText.strings[EXPANSIONS_LABEL]);   // 0x101eb590, 0x1007ff60
    textbox_add_lines(ownedBox, sisaScratchBuffer);   // 0x101eb590
    wcscpy(sisaScratchBuffer, emptyWideText);   // 0x101eb590, 0x1005e12c
    if (accountExpansions & EXPANSION_KUNARK) {   // 0x101e6e20
        wcscat(sisaScratchBuffer, eqText.strings[KUNARK_LABEL_LONG]);   // 0x101eb590, 0x1007ff60
        listed = true;
    }
    if (accountExpansions & EXPANSION_VELIOUS) {   // 0x101e6e20
        if (listed)
            wcscat(sisaScratchBuffer, L", ");   // 0x101eb590
        wcscat(sisaScratchBuffer, eqText.strings[VELIOUS_LABEL_LONG]);   // 0x101eb590, 0x1007ff60
        listed = true;
    }
    if (accountExpansions & EXPANSION_LUCLIN) {   // 0x101e6e20
        if (listed)
            wcscat(sisaScratchBuffer, L", ");   // 0x101eb590
        wcscat(sisaScratchBuffer, eqText.strings[LUCLIN_LABEL_LONG]);   // 0x101eb590, 0x1007ff60
        listed = true;
    }
    if (accountExpansions & EXPANSION_POP) {   // 0x101e6e20
        if (listed)
            wcscat(sisaScratchBuffer, L", ");   // 0x101eb590
        wcscat(sisaScratchBuffer, eqText.strings[POP_LABEL_LONG]);   // 0x101eb590, 0x1007ff60
    } else if (!listed) {
        wcscat(sisaScratchBuffer, eqText.strings[NONE_LABEL]);   // 0x101eb590, 0x1007ff60
    }
    textbox_add_lines(ownedBox, sisaScratchBuffer);   // 0x101eb590
    cursorVisible = true;   // 0x1005e174
    gfx_update();

    do {
        int message = SisaServerMsgLoop();
        if (message != 0)
            waitingForAnswer = false;
        const wchar_t *name = 0;
        switch (message) {
        case SISAMSG_QUIT:
            quit = true;
            done = true;
            break;
        // each case goes on to the next; only a missing text would let the next one set the name
        case SISAMSG_LUCLIN_ENABLED:
            name = eqText.strings[LUCLIN_LABEL_LONG];   // 0x1007ff60
        case SISAMSG_TRILOGY_ENABLED:
            if (name == 0)
                name = eqText.strings[TRILOGY_LABEL_LONG];   // 0x1007ff60
        case SISAMSG_VELIOUS_ENABLED:
            if (name == 0)
                name = eqText.strings[VELIOUS_LABEL_LONG];   // 0x1007ff60
        case SISAMSG_KUNARK_ENABLED:
            if (name == 0)
                name = eqText.strings[KUNARK_LABEL_LONG];   // 0x1007ff60
        case SISAMSG_POP_ENABLED:
            if (name == 0)
                name = eqText.strings[POP_LABEL_LONG];   // 0x1007ff60
            if (waitOpen) {
                waitOpen = false;
                closeWaitDialog();
            }
            swprintf(sisaScratchBuffer, eqText.strings[EXPANSION_ENABLED], name, name);   // 0x101eb590, 0x1007ff60
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            done = true;
            break;
        case SISAMSG_EXPANSION_KEY:
            swprintf(sisaScratchBuffer, eqText.strings[0x18d]);   // 0x101eb590, 0x1007ff60; eqtext.txt has no text 0x18d: it is empty
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            done = true;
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
                    int length = wcslen(expansionKeyField->text);   // 0x101e8908
                    if (length == 0) {
                        showConfirmationDialog(screenSurface, eqText.strings[ERROR_MUST_ENTER_KEY],   // 0x1005e1b0, 0x1007ff60
                                               eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    } else if (length < 8) {
                        showConfirmationDialog(screenSurface, eqText.strings[ERROR_KEY_SHORT],   // 0x1005e1b0, 0x1007ff60
                                               eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    } else {
                        for (int i = 0; i < length; i++)
                            expansionKeyField->text[i] = towupper(expansionKeyField->text[i]);   // 0x101e8908

                        // the letters that ask first fall through to the ones that don't
                        int request;
                        switch (expansionKeyField->text[0]) {   // 0x101e8908
                        case L'K':
                            if (!showConfirmationDialog(screenSurface, eqText.strings[KUNARK_UPGRADE_OR_CREATE],   // 0x1005e1b0, 0x1007ff60
                                    eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                        case L'U':
                            request = SISAMSG_KUNARK_ENABLED;
                            break;
                        case L'C':
                            if (!showConfirmationDialog(screenSurface, eqText.strings[KUNARK_UPGRADE_OR_CREATE],   // 0x1005e1b0, 0x1007ff60
                                    eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                        case L'V':
                            request = SISAMSG_VELIOUS_ENABLED;
                            break;
                        case L'B':
                            if (!showConfirmationDialog(screenSurface, eqText.strings[TRILOGY_UPGRADE_OR_CREATE],   // 0x1005e1b0, 0x1007ff60
                                    eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                            request = SISAMSG_EXPANSION_KEY;
                            break;
                        case L'S':
                            if (!showConfirmationDialog(screenSurface, eqText.strings[KUNARK_UPGRADE_OR_CREATE],   // 0x1005e1b0, 0x1007ff60
                                    eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                        case L'L':
                            if (expansionKeyField->text[0] == L'L') {   // 0x101e8908
                                if (!showConfirmationDialog(screenSurface, eqText.strings[KUNARK_OR_LUCLIN_KEY],   // 0x1005e1b0, 0x1007ff60
                                                            eqText.strings[LUCLIN_LABEL],   // 0x1007ff60
                                    eqText.strings[SISATEXT_KUNARK])) {   // 0x1007ff60
                                    // a Kunark key with L gets a second L in front (0x10029510)
                                    wchar_t text[0x20];
                                    wcscpy(text, expansionKeyField->text);   // 0x101e8908
                                    wcscpy(expansionKeyField->text, L"L");   // 0x101e8908
                                    wcscat(expansionKeyField->text, text);   // 0x101e8908
                                }
                            }
                            request = SISAMSG_LUCLIN_ENABLED;
                            break;
                        case L'G':
                        case L'P':
                            if (!showConfirmationDialog(screenSurface, eqText.strings[KUNARK_UPGRADE_OR_CREATE],   // 0x1005e1b0, 0x1007ff60
                                    eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                        case L'A':
                            request = SISAMSG_POP_ENABLED;
                            break;
                        case L'O':
                            if (!showConfirmationDialog(screenSurface, eqText.strings[KUNARK_UPGRADE_OR_CREATE],   // 0x1005e1b0, 0x1007ff60
                                    eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                        case L'N':
                            request = SISAMSG_KEY_N_OR_O;
                            break;
                        default:
                            request = SISAMSG_EXPANSION_KEY;
                            break;
                        }
                        waitingForAnswer = true;
                        pack_begin(request);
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
    return next;
}