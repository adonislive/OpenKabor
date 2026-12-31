#include "Account.h"
#include "Login.h"

// 0x10014f90 -- the first registration page: the person. Returns the next screen
short __cdecl displayRegisterPersonScreen()
{
    UIButton *cancelButton;
    UIButton *nextButton;
    UICheckbox *maleCheckbox;
    UICheckbox *femaleCheckbox;
    UICheckbox *pressNoCheckbox;
    UICheckbox *pressYesCheckbox;
    UICheckbox *developerNoCheckbox;
    UICheckbox *developerYesCheckbox;
    UIInputField *fields[13];           // 5 and 7 stay empty: the state and the country have controls of their own
    UIEvent *event;
    int font;
    int checked;
    int controlBefore;
    short i;
    short next;
    bool done;

    done = false;
    next = SCREEN_START_MENU;
    surface_background(screenSurface, L"news.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txregister.bmp"), 6, 0);   // 0x1005e1b0
    cancelButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    nextButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_CANCELBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_NEXTBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(cancelButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELBUTTON], font, 0);   // 0x1007ff60
    button_text(nextButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_NEXTBUTTON], font, 0);   // 0x1007ff60
    memset(fields, 0, sizeof(fields));
    saveStateBackground(0xf0, 0x92);
    createLabeledInputField(0x37, 0x4c, 0xf0, 0x4c, 0x64, regStrings->getEntry(REGTEXT_LAST_NAME)->getName(),   // 0x102955a8
        &fields[0], 0x20, IncommingConvert(accountRegistration.lastName));   // 0x10292e18
    createLabeledInputField(0x15e, 0x4c, 0x19a, 0x4c, 0x64, regStrings->getEntry(REGTEXT_FIRST_NAME)->getName(),   // 0x102955a8
        &fields[1], 0x20, IncommingConvert(accountRegistration.firstName));   // 0x10292e18
    if (IncommingConvert(accountRegistration.middleInitial) != 0)   // 0x10292e18
        createLabeledInputField(0x204, 0x4c, 0x218, 0x4c, 0x16, regStrings->getEntry(REGTEXT_MIDDLE_INITIAL)->getName(),   // 0x102955a8
            &fields[2], 3, IncommingConvert(accountRegistration.middleInitial));   // 0x10292e18
    createFormInputField(0xf0, 0x64, regStrings->getEntry(REGTEXT_ADDRESS)->getName(), &fields[3], 0x80,   // 0x102955a8
        IncommingConvert(accountRegistration.address));   // 0x10292e18
    createFormInputField(0xf0, 0x7c, regStrings->getEntry(REGTEXT_CITY)->getName(), &fields[4], 0x40,   // 0x102955a8
        IncommingConvert(accountRegistration.city));   // 0x10292e18
    text_draw(screenSurface, 0x37, 0x94, TEXTCOLOR_DARK_BROWN, regStrings->getEntry(REGTEXT_STATE)->getName(), TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x102955a8
    createFormInputField(0xf0, 0xac, regStrings->getEntry(REGTEXT_ZIP)->getName(), &fields[6], 0x20,   // 0x102955a8
        IncommingConvert(accountRegistration.zip));   // 0x10292e18
    text_draw(screenSurface, 0x37, 0xc4, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
        regStrings->getEntry(REGTEXT_COUNTRY)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8
    createFormInputField(0xf0, 0xdc, regStrings->getEntry(REGTEXT_DAY_PHONE)->getName(), &fields[8], 0x28,   // 0x102955a8
        IncommingConvert(accountRegistration.dayPhone));   // 0x10292e18
    createFormInputField(0xf0, 0xf4, regStrings->getEntry(REGTEXT_EVENING_PHONE)->getName(), &fields[9], 0x28,   // 0x102955a8
        IncommingConvert(accountRegistration.eveningPhone));   // 0x10292e18
    createFormInputField(0xf0, 0x10c, regStrings->getEntry(REGTEXT_EMAIL)->getName(), &fields[10], 0x80,   // 0x102955a8
        IncommingConvert(accountRegistration.email));   // 0x10292e18
    input_focus(fields[0]);
    createFormInputField(0xf0, 0x13c, regStrings->getEntry(REGTEXT_BIRTH_DATE)->getName(), &fields[12], 0xc,   // 0x102955a8
        IncommingConvert(accountRegistration.birthDate));   // 0x10292e18
    text_draw(screenSurface, 0x37, 0x154, TEXTCOLOR_DARK_BROWN, regStrings->getEntry(REGTEXT_SEX)->getName(), TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x102955a8
    checked = !editingRegistration;   // 0x101c06bc
    maleCheckbox = checkbox_create(screenSurface, 0xf0, 0x154, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        checked, TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_SEX_MALE], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    femaleCheckbox = checkbox_create(screenSurface, 0x154, 0x154, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        0, TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_SEX_FEMALE], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    createFormInputField(0xf0, 0x124, regStrings->getEntry(REGTEXT_WORK_OR_SCHOOL)->getName(), &fields[11], 0x40,   // 0x102955a8
        IncommingConvert(accountRegistration.workOrSchool));   // 0x10292e18
    text_draw(screenSurface, 0x37, 0x16c, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
        regStrings->getEntry(REGTEXT_PRESS_MEMBER)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8
    checked = 0;
    if (strcmpi(accountRegistration.pressMember, "Y") == 0)   // 0x10292e18
        checked = 1;
    pressNoCheckbox = checkbox_create(screenSurface, 0xf0, 0x16c, L"chekbox1.bmp", L"chekbox2.bmp", !checked, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                                  eqText.strings[SISATEXT_NO], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    pressYesCheckbox = checkbox_create(screenSurface, 0x154, 0x16c, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        checked, TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_YES], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    text_draw(screenSurface, 0x37, 0x184, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
        regStrings->getEntry(REGTEXT_GAME_DEVELOPER)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8
    checked = 0;
    if (strcmpi(accountRegistration.gameDeveloper, "Y") == 0)   // 0x10292e18
        checked = 1;
    developerNoCheckbox = checkbox_create(screenSurface, 0xf0, 0x184, L"chekbox1.bmp", L"chekbox2.bmp", !checked, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                                  eqText.strings[SISATEXT_NO], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    developerYesCheckbox = checkbox_create(screenSurface, 0x154, 0x184, L"chekbox1.bmp",   // 0x1005e1b0
        L"chekbox2.bmp", checked, TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_YES], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    countryRollout = rollout_create(screenSurface, 0xf0, 0xc4, 0, IncommingConvert(accountRegistration.country),   // 0x1005e7bc, 0x1005e1b0, 0x10292e18
        regStrings->getEntry(REGTEXT_COUNTRIES), true, false);   // 0x102955a8
    if (strlen(accountRegistration.country) != 0)   // 0x10292e18
        rollout_set_rows(countryRollout, 0x10, rollout_find(countryRollout, IncommingConvert(accountRegistration.country)));   // 0x1005e7bc, 0x10292e18
    else if (editingRegistration)   // 0x101c06bc
        rollout_set_rows(countryRollout, 0x10, 0);   // 0x1005e7bc
    else
        rollout_set_rows(countryRollout, 0x10, rollout_find(countryRollout, eqText.strings[SISATEXT_USA]));   // 0x1005e7bc, 0x1007ff60
    createStateControl(0x10, 0xf0, 0x94, IncommingConvert(accountRegistration.state));   // 0x10292e18
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    if (editingRegistration)   // 0x101c06bc
        showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_SECURITY_BLANK], eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1007ff60
    while (!done) {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_PREVIOUS_FIELD:
                if (event->element == stateField) {   // 0x1005e7c4
                    input_focus(fields[4]);
                    break;
                }
                for (i = 0; i < 13; i++) {
                    if (event->element == fields[i]) {
                        if (i > 0) {
                            if (i == 6 && stateControl == STATECONTROL_TEXT) {   // 0x1005e75c
                                input_focus(stateField);   // 0x1005e7c4
                            } else {
                                if (i == 6 || i == 8)
                                    i--;
                                input_focus(fields[i - 1]);
                            }
                        } else {
                            input_focus(fields[12]);
                        }
                        break;
                    }
                }
                break;
            case UIEVENT_CLICK:
            case UIEVENT_NEXT_FIELD:
                if (event->element == stateField) {   // 0x1005e7c4
                    input_focus(fields[6]);
                    break;
                }
                for (i = 0; i < 13; i++) {
                    if (event->element == fields[i]) {
                        if (i < 12) {
                            if (i == 4 && stateControl == STATECONTROL_TEXT) {   // 0x1005e75c
                                input_focus(stateField);   // 0x1005e7c4
                            } else {
                                if (i == 4 || i == 6)
                                    i++;
                                input_focus(fields[i + 1]);
                            }
                        } else {
                            input_focus(fields[0]);
                        }
                        break;
                    }
                }
                if (event->element == nextButton) {
                    strcpy(accountRegistration.state, OutgoingConvert(getStateControlText()));   // 0x10292e18
                    if (strcmpi(accountRegistration.state, "XX") == 0 && !editingRegistration) {   // 0x10292e18, 0x101c06bc
                        wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_CHOOSE_STATE]);   // 0x101eb590, 0x1007ff60
                        showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                        break;
                    }
                    strcpy(accountRegistration.lastName, OutgoingConvert(fields[0]->text));   // 0x10292e18
                    strcpy(accountRegistration.firstName, OutgoingConvert(fields[1]->text));   // 0x10292e18
                    strcpy(accountRegistration.middleInitial, OutgoingConvert(fields[2]->text));   // 0x10292e18
                    strcpy(accountRegistration.address, OutgoingConvert(fields[3]->text));   // 0x10292e18
                    strcpy(accountRegistration.city, OutgoingConvert(fields[4]->text));   // 0x10292e18
                    strcpy(accountRegistration.zip, OutgoingConvert(fields[6]->text));   // 0x10292e18
                    strcpy(accountRegistration.country,   // 0x10292e18
                           OutgoingConvert(rollout_get_value(countryRollout, countryRollout->selected)));   // 0x1005e7bc
                    strcpy(accountRegistration.dayPhone, OutgoingConvert(fields[8]->text));   // 0x10292e18
                    strcpy(accountRegistration.eveningPhone, OutgoingConvert(fields[9]->text));   // 0x10292e18
                    strcpy(accountRegistration.email, OutgoingConvert(fields[10]->text));   // 0x10292e18
                    strcpy(accountRegistration.workOrSchool, OutgoingConvert(fields[11]->text));   // 0x10292e18
                    strcpy(accountRegistration.birthDate, OutgoingConvert(fields[12]->text));   // 0x10292e18
                    if (maleCheckbox->checked)
                        strcpy(accountRegistration.sex, "M");   // 0x10292e18
                    else if (femaleCheckbox->checked)
                        strcpy(accountRegistration.sex, "F");   // 0x10292e18
                    else
                        strcpy(accountRegistration.sex, emptyText);   // 0x10292e18, 0x1005e130
                    strcpy(accountRegistration.pressMember, "N");   // 0x10292e18
                    if (pressYesCheckbox->checked)
                        strcpy(accountRegistration.pressMember, "Y");   // 0x10292e18
                    strcpy(accountRegistration.gameDeveloper, "N");   // 0x10292e18
                    if (developerYesCheckbox->checked)
                        strcpy(accountRegistration.gameDeveloper, "Y");   // 0x10292e18
                    if (checkRegisterPersonInput()) {
                        if (!editingRegistration) {   // 0x101c06bc
                            swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_EMAIL_VERIFY],   // 0x101eb590, 0x1007ff60
                                IncommingConvert(accountRegistration.email));   // 0x10292e18
                            if (!showConfirmationDialog(screenSurface, sisaScratchBuffer,   // 0x1005e1b0, 0x101eb590
                                eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]))   // 0x1007ff60
                                break;
                        }
                        next = SCREEN_REGISTER_COMPUTER;
                        done = true;
                    } else {
                        showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                    }
                } else if (event->element == cancelButton) {
                    freeRegStrings();
                    next = SCREEN_ACCOUNT;
                    done = true;
                }
                break;
            case UIEVENT_PRESS:
                if (event->element == countryRollout && countryRollout->open == 0) {   // 0x1005e7bc
                    controlBefore = stateControl;   // 0x1005e75c
                    chooseStateControl();
                    if (stateControl != controlBefore) {   // 0x1005e75c
                        destroyStateControl();
                        strcpy(accountRegistration.state, emptyText);   // 0x10292e18, 0x1005e130
                        createStateControl(0x10, 0xf0, 0x94, IncommingConvert(accountRegistration.state));   // 0x10292e18
                    }
                    break;
                }
                if (event->element == maleCheckbox || event->element == femaleCheckbox)
                    checkbox_set_other(maleCheckbox, femaleCheckbox, (UICheckbox *)event->element);
                if (event->element == pressNoCheckbox || event->element == pressYesCheckbox)
                    checkbox_set_other(pressNoCheckbox, pressYesCheckbox, (UICheckbox *)event->element);
                if (event->element == developerNoCheckbox || event->element == developerYesCheckbox)
                    checkbox_set_other(developerNoCheckbox, developerYesCheckbox, (UICheckbox *)event->element);
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    freeRegStrings();
                    next = SCREEN_ACCOUNT;
                    done = true;
                }
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    button_destroy(cancelButton);
    button_destroy(nextButton);
    checkbox_destroy(maleCheckbox);
    checkbox_destroy(femaleCheckbox);
    checkbox_destroy(pressNoCheckbox);
    checkbox_destroy(pressYesCheckbox);
    checkbox_destroy(developerNoCheckbox);
    checkbox_destroy(developerYesCheckbox);
    destroyStateControl();
    surface_release(stateBackground);   // 0x1005e260
    stateBackground = 0;   // 0x1005e260
    if (countryRollout != 0) {   // 0x1005e7bc
        rollout_destroy(countryRollout);   // 0x1005e7bc
        countryRollout = 0;   // 0x1005e7bc
    }
    for (i = 0; i < 13; i++) {
        if (fields[i] != 0)
            input_destroy(fields[i]);
    }
    event_clear(0);
    return next;
}
