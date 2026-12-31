#include "Account.h"
#include "Registration.h"
#include "Login.h"

// 0x10016aa0 -- the third registration page: chat handle, account key, station name and password. FINISH checks and sends everything. For a key that
// can also upgrade an account it asks first; a key of 11 characters that begins with L gets a second L in front. Returns the next screen, negative
// when the key begins with S, one for Luclin (see Screens.h), also when the player goes back or cancels. Mistake of the DLL: a chat handle of 17
// characters, as many as the field takes, puts its end 0 onto the last name, which goes to the server empty
short __cdecl displayRegisterAccountScreen()
{
    UIButton *cancelButton;
    UIButton *finishButton;
    UIButton *backButton;
    UICheckbox *mailYesCheckbox;
    UICheckbox *mailNoCheckbox;
    UICheckbox *shareYesCheckbox;
    UICheckbox *shareNoCheckbox;
    UITextBox *box;
    UIEvent *event;
    UIInputField *fields[5];
    UICheckbox *checkboxes[16];
    char key[0x40];
    int font;
    int ticked;
    int mailNo;
    int shareNo;
    int message;
    short i;
    short next;
    bool done;
    bool sent;

    done = false;
    sent = false;
    next = SCREEN_START_MENU;
    box = 0;
    surface_background(screenSurface, L"news.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txregister.bmp"), 6, 0);   // 0x1005e1b0
    cancelButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    finishButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    backButton = button_create_standard(screenSurface, 0x186, 0, UIPLACE_BOTTOM, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_CANCELBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_FINISHBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_PREVBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(cancelButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELBUTTON], font, 0);   // 0x1007ff60
    button_text(finishButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_FINISHBUTTON], font, 0);   // 0x1007ff60
    button_text(backButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_PREVBUTTON], font, 0);   // 0x1007ff60
    memset(fields, 0, sizeof(fields));
    strcpy(stationPasswordAgain, emptyText);   // 0x1005e744, 0x1005e130
    memset(checkboxes, 0, sizeof(checkboxes));
    labelNumber = REGTEXT_GAME_TYPES;   // 0x1005e7c8
    text_draw(screenSurface, 0x37, 0x4c, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                      regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
    ticked = atoi(accountRegistration.gameTypes);   // 0x10292e18
    createCheckboxGroup(checkboxes, 0xf0, 0x4c, regStrings->getEntry(labelNumber), 0x78, 0x18, ticked);   // 0x102955a8, 0x1005e7c8
    labelNumber++;   // 0x1005e7c8
    text_draw(screenSurface, 0x37, 0x99, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                      regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
    labelNumber++;   // 0x1005e7c8
    text_draw(screenSurface, 0x37, 0xa7, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                      regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
    labelNumber = REGTEXT_SHARE_NAME;   // 0x1005e7c8
    text_draw(screenSurface, 0x37, 0xc4, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                      regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
    labelNumber++;   // 0x1005e7c8
    text_draw(screenSurface, 0x37, 0xd2, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                      regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
    mailNo = accountRegistration.mailChoices[0] == 'N';   // 0x10292e18
    shareNo = accountRegistration.mailChoices[1] != 'Y';   // 0x10292e18
    mailYesCheckbox = checkbox_create(screenSurface, 0x172, 0xa7, L"chekbox1.bmp", L"chekbox2.bmp", !mailNo, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                                   eqText.strings[SISATEXT_YES], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    mailNoCheckbox = checkbox_create(screenSurface, 0x1cc, 0xa7, L"chekbox1.bmp", L"chekbox2.bmp", mailNo, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                                  eqText.strings[SISATEXT_NO], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    shareYesCheckbox = checkbox_create(screenSurface, 0x172, 0xd2, L"chekbox1.bmp", L"chekbox2.bmp", !shareNo, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                                   eqText.strings[SISATEXT_YES], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    shareNoCheckbox = checkbox_create(screenSurface, 0x1cc, 0xd2, L"chekbox1.bmp", L"chekbox2.bmp", shareNo, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                                  eqText.strings[SISATEXT_NO], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    labelNumber = REGTEXT_CHAT_HANDLE;   // 0x1005e7c8
    if (!editingRegistration) {   // 0x101c06bc
        createFormInputField(0xf0, 0xf4, regStrings->getEntry(labelNumber)->getName(), &fields[0],   // 0x102955a8, 0x1005e7c8
            0x13, IncommingConvert(accountRegistration.handle));   // 0x10292e18
        labelNumber++;   // 0x1005e7c8
        input_focus(fields[0]);
        createFormInputField(0xf0, 0x10c, regStrings->getEntry(labelNumber)->getName(), &fields[1],   // 0x102955a8, 0x1005e7c8
            0x1a, IncommingConvert(accountRegistration.accountKey));   // 0x10292e18
        labelNumber++;   // 0x1005e7c8
        box = textbox_create(screenSurface, 0x37, 0x124, 0x208, 0x3c, 0xa, TEXTCOLOR_BLUE, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
        wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_SONY_STATION]);   // 0x101eb590, 0x1007ff60
        textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
        textbox_draw(box);
        labelNumber = REGTEXT_STATION_NAME;   // 0x1005e7c8
        createFormInputField(0xf0, 0x154, regStrings->getEntry(labelNumber)->getName(), &fields[2],   // 0x102955a8, 0x1005e7c8
            0x10, IncommingConvert(accountRegistration.stationName));   // 0x10292e18
        labelNumber++;   // 0x1005e7c8
        createFormInputField(0xf0, 0x16c, regStrings->getEntry(labelNumber)->getName(), &fields[3],   // 0x102955a8, 0x1005e7c8
            0x10, IncommingConvert(accountRegistration.stationPassword));   // 0x10292e18
        input_make_password(fields[3]);
        createFormInputField(0xf0, 0x184, eqText.strings[REENTER_PASSWORD], &fields[4], 0x10,   // 0x1007ff60
            IncommingConvert(accountRegistration.stationPassword));   // 0x10292e18
        input_make_password(fields[4]);
        labelNumber++;   // 0x1005e7c8
    } else {
        text_draw(screenSurface, 0x37, 0x10c, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                          regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
        text_draw(screenSurface, 0xf0, 0x10c, TEXTCOLOR_LIGHT_BROWN,   // 0x1005e1b0
            IncommingConvert(accountRegistration.handle), TEXTSIZE_NORMAL, 0);   // 0x10292e18
        labelNumber = REGTEXT_STATION_NAME;   // 0x1005e7c8
        text_draw(screenSurface, 0x37, 0x124, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                          regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
        text_draw(screenSurface, 0xf0, 0x124, TEXTCOLOR_LIGHT_BROWN,   // 0x1005e1b0
            IncommingConvert(accountRegistration.stationName), TEXTSIZE_NORMAL, 0);   // 0x10292e18
        labelNumber++;   // 0x1005e7c8
    }
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    while (!done) {
        message = processAccountMessages();
        if (message != 0)
            sent = false;
        switch (message) {
        case SISAMSG_REGISTRATION_DONE_TEXT:
            if (waitDialogOpen) {   // 0x1005e7b4
                waitDialogOpen = false;   // 0x1005e7b4
                closeWaitDialog();
            }
            next = SCREEN_LOGIN;
            closeNetworkLibrary();
            editingRegistration = false;   // 0x101c06bc
            done = true;
            break;
        case SISAMSG_REGISTRATION_DONE:
            if (waitDialogOpen) {   // 0x1005e7b4
                waitDialogOpen = false;   // 0x1005e7b4
                closeWaitDialog();
            }
            if (!editingRegistration) {   // 0x101c06bc
                wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_PASSWORD_EMAILED]);   // 0x101eb590, 0x1007ff60
                showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            }
            next = SCREEN_START_MENU;
            editingRegistration = false;   // 0x101c06bc
            done = true;
            break;
        }
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_PREVIOUS_FIELD:
                if (event->element == fields[0])
                    input_focus(fields[4]);
                else if (event->element == fields[4])
                    input_focus(fields[3]);
                else if (event->element == fields[3])
                    input_focus(fields[2]);
                else if (event->element == fields[2])
                    input_focus(fields[1]);
                else if (event->element == fields[1])
                    input_focus(fields[0]);
                break;
            case UIEVENT_CLICK:
            case UIEVENT_NEXT_FIELD:
                if (event->element == fields[0]) {
                    input_focus(fields[1]);
                } else if (event->element == fields[1]) {
                    input_focus(fields[2]);
                } else if (event->element == fields[2]) {
                    input_focus(fields[3]);
                } else if (event->element == fields[3]) {
                    input_focus(fields[4]);
                } else if (event->element == fields[4]) {
                    input_focus(fields[0]);
                } else if (event->element == backButton) {
                    if (!editingRegistration) {   // 0x101c06bc
                        strcpy(accountRegistration.handle, OutgoingConvert(fields[0]->text));   // 0x10292e18
                        strcpy(accountRegistration.accountKey, OutgoingConvert(fields[1]->text));   // 0x10292e18
                        strcpy(accountRegistration.stationName, OutgoingConvert(fields[2]->text));   // 0x10292e18
                        strcpy(accountRegistration.stationPassword, OutgoingConvert(fields[3]->text));   // 0x10292e18
                        strcpy(stationPasswordAgain, OutgoingConvert(fields[4]->text));   // 0x1005e744
                    }
                    next = SCREEN_REGISTER_COMPUTER;
                    done = true;
                } else if (event->element == cancelButton) {
                    freeRegStrings();
                    editingRegistration = false;   // 0x101c06bc
                    next = SCREEN_START_MENU;
                    done = true;
                } else if (event->element == finishButton && !sent) {
                    if (!editingRegistration) {   // 0x101c06bc
                        strcpy(accountRegistration.handle, OutgoingConvert(fields[0]->text));   // 0x10292e18
                        strcpy(accountRegistration.handleAgain, OutgoingConvert(fields[0]->text));   // 0x10292e18
                        strcpy(accountRegistration.accountKey, OutgoingConvert(fields[1]->text));   // 0x10292e18
                        strcpy(accountRegistration.stationName, OutgoingConvert(fields[2]->text));   // 0x10292e18
                        strcpy(accountRegistration.stationPassword, OutgoingConvert(fields[3]->text));   // 0x10292e18
                        strcpy(stationPasswordAgain, OutgoingConvert(fields[4]->text));   // 0x1005e744
                        if (mailNoCheckbox->checked) {
                            if (shareYesCheckbox->checked)
                                strcpy(accountRegistration.mailChoices, "NY");   // 0x10292e18
                            else
                                strcpy(accountRegistration.mailChoices, "NN");   // 0x10292e18
                        } else {
                            if (shareYesCheckbox->checked)
                                strcpy(accountRegistration.mailChoices, "YY");   // 0x10292e18
                            else
                                strcpy(accountRegistration.mailChoices, "YN");   // 0x10292e18
                        }
                        if (strlen(accountRegistration.accountKey) == 0) {   // 0x10292e18
                            showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_REG_KEY_ERROR],   // 0x1005e1b0, 0x1007ff60
                                                   eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                            break;
                        }
                        if (strlen(accountRegistration.accountKey) > 10   // 0x10292e18
                            && (accountRegistration.accountKey[0] == 'K' || accountRegistration.accountKey[0] == 'k')) {   // 0x10292e18
                            if (!showConfirmationDialog(screenSurface, eqText.strings[KUNARK_KEY_TEXT],   // 0x1005e1b0, 0x1007ff60
                                eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                        }
                        if (strlen(accountRegistration.accountKey) > 10   // 0x10292e18
                            && (accountRegistration.accountKey[0] == 'C' || accountRegistration.accountKey[0] == 'c')) {   // 0x10292e18
                            if (!showConfirmationDialog(screenSurface, eqText.strings[KUNARK_KEY_TEXT],   // 0x1005e1b0, 0x1007ff60
                                eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                        }
                        if (strlen(accountRegistration.accountKey) > 10   // 0x10292e18
                            && (accountRegistration.accountKey[0] == 'S' || accountRegistration.accountKey[0] == 's')) {   // 0x10292e18
                            if (!showConfirmationDialog(screenSurface, eqText.strings[LUCLIN_KEY_TEXT],   // 0x1005e1b0, 0x1007ff60
                                eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                        }
                        if (strlen(accountRegistration.accountKey) > 10   // 0x10292e18
                            && (accountRegistration.accountKey[0] == 'P' || accountRegistration.accountKey[0] == 'p')) {   // 0x10292e18
                            if (!showConfirmationDialog(screenSurface, eqText.strings[KUNARK_KEY_TEXT],   // 0x1005e1b0, 0x1007ff60
                                eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                        }
                        if (strlen(accountRegistration.accountKey) > 10   // 0x10292e18
                            && (accountRegistration.accountKey[0] == 'G' || accountRegistration.accountKey[0] == 'g')) {   // 0x10292e18
                            if (!showConfirmationDialog(screenSurface, eqText.strings[KUNARK_KEY_TEXT],   // 0x1005e1b0, 0x1007ff60
                                eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                        }
                        if ((accountRegistration.accountKey[0] == 'L' || accountRegistration.accountKey[0] == 'l')   // 0x10292e18
                            && strlen(accountRegistration.accountKey) == 11) {   // 0x10292e18
                            if (!showConfirmationDialog(screenSurface, eqText.strings[KUNARK_KEY_TEXT],   // 0x1005e1b0, 0x1007ff60
                                eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                            strcpy(key, accountRegistration.accountKey);   // 0x10292e18
                            sprintf(accountRegistration.accountKey, "L%s", key);   // 0x10292e18
                        }
                    } else {
                        strcpy(accountRegistration.handle, OutgoingConvert(sisa_current_handle));   // 0x10292e18, 0x1022b714
                        strcpy(accountRegistration.handleAgain, OutgoingConvert(sisa_current_handle));   // 0x10292e18, 0x1022b714
                        strcpy(accountRegistration.stationName, OutgoingConvert(sisa_current_handle));   // 0x10292e18, 0x1022b714
                        strcpy(accountRegistration.stationPassword, OutgoingConvert(accountPassword));   // 0x10292e18, 0x1022c96c
                        if (mailNoCheckbox->checked) {
                            if (shareYesCheckbox->checked)
                                strcpy(accountRegistration.mailChoices, "NY");   // 0x10292e18
                            else
                                strcpy(accountRegistration.mailChoices, "NN");   // 0x10292e18
                        } else {
                            if (shareYesCheckbox->checked)
                                strcpy(accountRegistration.mailChoices, "YY");   // 0x10292e18
                            else
                                strcpy(accountRegistration.mailChoices, "YN");   // 0x10292e18
                        }
                    }
                    if (!checkRegisterAccountInput()) {
                        showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                        break;
                    }
                    sent = true;
                    if (!sendRegistration()) {
                        showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                        sent = false;
                    } else {
                        waitDialogOpen = true;   // 0x1005e7b4
                        wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_VALIDATING_REG]);   // 0x101eb590, 0x1007ff60
                        showWaitDialog(sisaScratchBuffer);   // 0x101eb590
                    }
                }
                break;
            case UIEVENT_PRESS:
                if (event->element == mailYesCheckbox || event->element == mailNoCheckbox)
                    checkbox_set_other(mailYesCheckbox, mailNoCheckbox, (UICheckbox *)event->element);
                if (event->element == shareYesCheckbox || event->element == shareNoCheckbox)
                    checkbox_set_other(shareYesCheckbox, shareNoCheckbox, (UICheckbox *)event->element);
                for (i = 0; i < 16; i++) {
                    if (event->element == checkboxes[i]) {
                        if (ticked & (1 << i))
                            ticked &= ~(1 << i);
                        else
                            ticked |= 1 << i;
                        _itoa(ticked, accountRegistration.gameTypes, 10);   // 0x10292e18
                        break;
                    }
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    freeRegStrings();
                    next = SCREEN_START_MENU;
                    done = true;
                }
                break;
            }
            free(event);
        }
    }
    if (waitDialogOpen) {   // 0x1005e7b4
        waitDialogOpen = false;   // 0x1005e7b4
        closeWaitDialog();
        next = SCREEN_START_MENU;
    }
    cursorVisible = false;   // 0x1005e174
    button_destroy(cancelButton);
    button_destroy(backButton);
    button_destroy(finishButton);
    checkbox_destroy(mailYesCheckbox);
    checkbox_destroy(mailNoCheckbox);
    checkbox_destroy(shareYesCheckbox);
    checkbox_destroy(shareNoCheckbox);
    if (box != 0)
        textbox_destroy(box);
    for (i = 0; i < 16; i++) {
        if (checkboxes[i] != 0)
            checkbox_destroy(checkboxes[i]);
    }
    for (i = 0; i < 5; i++) {
        if (fields[i] != 0)
            input_destroy(fields[i]);
    }
    event_clear(0);
    if (accountRegistration.accountKey[0] == 'S' || accountRegistration.accountKey[0] == 's')   // 0x10292e18
        return -next;
    return next;
}
