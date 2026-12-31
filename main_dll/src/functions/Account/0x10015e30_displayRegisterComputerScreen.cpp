#include "Account.h"
#include "Login.h"
#include "Hardware.h"

// 0x10015e30 -- the second registration page: the computer. Processor and memory start with what was found in this one. Returns the next screen.
// Mistake of the DLL, if its own s989reg.txt had the choices that we know (ItemList.h): CPUMAKER_AMD is 2, and line 2 of the list is Intel Celeron,
// so an AMD processor starts as that
short __cdecl displayRegisterComputerScreen()
{
    UIButton *cancelButton;
    UIButton *nextButton;
    UIButton *backButton;
    UIRollout *cpuSpeedRollout;
    UIRollout *cpuMakerRollout;
    UIRollout *memoryRollout;
    UIRollout *chipsetRollout;
    UIRollout *cardMemoryRollout;
    UIRollout *soundCardRollout;
    UIRollout *connectionRollout;
    UIInputField *fields[3];            // from the top of the page: 0, 2, 1
    UICheckbox *checkboxes[16];
    UIEvent *event;
    int font;
    int ticked;
    short i;
    short next;
    bool done;

    done = false;
    next = SCREEN_ACCOUNT;
    surface_background(screenSurface, L"news.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txregister.bmp"), 6, 0);   // 0x1005e1b0
    cancelButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    nextButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    backButton = button_create_standard(screenSurface, 0x186, 0, UIPLACE_BOTTOM, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_CANCELBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_NEXTBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_PREVBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(cancelButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELBUTTON], font, 0);   // 0x1007ff60
    button_text(nextButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_NEXTBUTTON], font, 0);   // 0x1007ff60
    button_text(backButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_PREVBUTTON], font, 0);   // 0x1007ff60
    createFormInputField(0xf0, 0x4c, regStrings->getEntry(REGTEXT_HEARD_WHERE)->getName(), &fields[0], 0x40,   // 0x102955a8
        IncommingConvert(accountRegistration.heardWhere));   // 0x10292e18
    input_focus(fields[0]);
    cpuSpeedRollout = rollout_create(screenSurface, 0xf0, 0x7c, 0, emptyWideText,   // 0x1005e1b0, 0x1005e12c
                                     regStrings->getEntry(REGTEXT_CPU_SPEED), false, false);   // 0x102955a8
    if (strlen(accountRegistration.cpuSpeed) == 0)   // 0x10292e18
        rollout_select(cpuSpeedRollout, getCpuSpeedChoice());
    else
        rollout_select_text(cpuSpeedRollout, IncommingConvert(accountRegistration.cpuSpeed));   // 0x10292e18
    text_draw(screenSurface, 0x37, 0x7c, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
        regStrings->getEntry(REGTEXT_CPU_SPEED)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8
    cpuMakerRollout = rollout_create(screenSurface, 0xf0, 0x64, 0, emptyWideText,   // 0x1005e1b0, 0x1005e12c
                                     regStrings->getEntry(REGTEXT_CPU_MAKER), false, false);   // 0x102955a8
    if (strlen(accountRegistration.cpuMaker) == 0)   // 0x10292e18
        rollout_select(cpuMakerRollout, cpuMaker);   // 0x1028cda4
    else
        rollout_select_text(cpuMakerRollout, IncommingConvert(accountRegistration.cpuMaker));   // 0x10292e18
    text_draw(screenSurface, 0x37, 0x64, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
        regStrings->getEntry(REGTEXT_CPU_MAKER)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8
    memoryRollout = rollout_create(screenSurface, 0xf0, 0x94, 0, emptyWideText,   // 0x1005e1b0, 0x1005e12c
                                   regStrings->getEntry(REGTEXT_MEMORY), false, false);   // 0x102955a8
    if (strlen(accountRegistration.memory) == 0)   // 0x10292e18
        rollout_select(memoryRollout, getMemoryChoice());
    else
        rollout_select_text(memoryRollout, IncommingConvert(accountRegistration.memory));   // 0x10292e18
    text_draw(screenSurface, 0x37, 0x94, TEXTCOLOR_DARK_BROWN, regStrings->getEntry(REGTEXT_MEMORY)->getName(), TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x102955a8
    createFormInputField(0xf0, 0x124, regStrings->getEntry(REGTEXT_VIDEO_CARD)->getName(), &fields[1], 0x20,   // 0x102955a8
        IncommingConvert(accountRegistration.videoCard));   // 0x10292e18
    text_draw(screenSurface, 0x37, 0xac, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
        regStrings->getEntry(REGTEXT_CHIPSET_3D)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8
    chipsetRollout = rollout_create(screenSurface, 0xf0, 0xac, 0, emptyWideText,   // 0x1005e1b0, 0x1005e12c
                              regStrings->getEntry(REGTEXT_CHIPSET_3D), true, false);   // 0x102955a8
    rollout_set_rows(chipsetRollout, 0xe, rollout_find(chipsetRollout, IncommingConvert(accountRegistration.chipset3D)));   // 0x10292e18
    text_draw(screenSurface, 0x37, 0xc4, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
        regStrings->getEntry(REGTEXT_CARD_MEMORY_3D)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8
    cardMemoryRollout = rollout_create(screenSurface, 0xf0, 0xc4, 0, IncommingConvert(accountRegistration.cardMemory3D),   // 0x1005e1b0, 0x10292e18
        regStrings->getEntry(REGTEXT_CARD_MEMORY_3D), false, false);   // 0x102955a8
    text_draw(screenSurface, 0x37, 0xdc, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
        regStrings->getEntry(REGTEXT_SOUND_CARD)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8
    soundCardRollout = rollout_create(screenSurface, 0xf0, 0xdc, 0, emptyWideText,   // 0x1005e1b0, 0x1005e12c
                              regStrings->getEntry(REGTEXT_SOUND_CARD), true, false);   // 0x102955a8
    rollout_set_rows(soundCardRollout, 0xe, rollout_find(soundCardRollout, IncommingConvert(accountRegistration.soundCard)));   // 0x10292e18
    text_draw(screenSurface, 0x37, 0xf4, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
        regStrings->getEntry(REGTEXT_CONNECTION_SPEED)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8
    connectionRollout = rollout_create(screenSurface, 0xf0, 0xf4, 0, IncommingConvert(accountRegistration.connectionSpeed),   // 0x1005e1b0, 0x10292e18
        regStrings->getEntry(REGTEXT_CONNECTION_SPEED), false, false);   // 0x102955a8
    createFormInputField(0xf0, 0x10c, regStrings->getEntry(REGTEXT_PROVIDER)->getName(), &fields[2], 0x40,   // 0x102955a8
        IncommingConvert(accountRegistration.provider));   // 0x10292e18
    memset(checkboxes, 0, sizeof(checkboxes));
    text_draw(screenSurface, 0x37, 0x13c, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
        regStrings->getEntry(REGTEXT_GAME_SYSTEMS)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8
    ticked = atoi(accountRegistration.gameSystems);   // 0x10292e18
    createCheckboxGroup(checkboxes, 0xf0, 0x13c, regStrings->getEntry(REGTEXT_GAME_SYSTEMS), 0x78, 0x18, ticked);   // 0x102955a8
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    while (!done) {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_PREVIOUS_FIELD:
                if (event->element == fields[0])
                    input_focus(fields[1]);
                else if (event->element == fields[1])
                    input_focus(fields[2]);
                else if (event->element == fields[2])
                    input_focus(fields[0]);
                break;
            case UIEVENT_CLICK:
            case UIEVENT_NEXT_FIELD:
                if (event->element == fields[0]) {
                    input_focus(fields[2]);
                } else if (event->element == fields[1]) {
                    input_focus(fields[0]);
                } else if (event->element == fields[2]) {
                    input_focus(fields[1]);
                } else if (event->element == nextButton) {
                    strcpy(accountRegistration.heardWhere, OutgoingConvert(fields[0]->text));   // 0x10292e18
                    strcpy(accountRegistration.videoCard, OutgoingConvert(fields[1]->text));   // 0x10292e18
                    strcpy(accountRegistration.provider, OutgoingConvert(fields[2]->text));   // 0x10292e18
                    strcpy(accountRegistration.cpuSpeed, OutgoingConvert(rollout_get_value(cpuSpeedRollout, cpuSpeedRollout->selected)));   // 0x10292e18
                    strcpy(accountRegistration.cpuMaker, OutgoingConvert(rollout_get_value(cpuMakerRollout, cpuMakerRollout->selected)));   // 0x10292e18
                    strcpy(accountRegistration.memory, OutgoingConvert(rollout_get_value(memoryRollout, memoryRollout->selected)));   // 0x10292e18
                    strcpy(accountRegistration.chipset3D, OutgoingConvert(rollout_get_value(chipsetRollout, chipsetRollout->selected)));   // 0x10292e18
                    strcpy(accountRegistration.cardMemory3D,   // 0x10292e18
                           OutgoingConvert(rollout_get_value(cardMemoryRollout, cardMemoryRollout->selected)));
                    strcpy(accountRegistration.soundCard, OutgoingConvert(rollout_get_value(soundCardRollout, soundCardRollout->selected)));   // 0x10292e18
                    strcpy(accountRegistration.connectionSpeed,   // 0x10292e18
                           OutgoingConvert(rollout_get_value(connectionRollout, connectionRollout->selected)));
                    next = SCREEN_REGISTER_ACCOUNT;
                    done = true;
                } else if (event->element == backButton) {
                    strcpy(accountRegistration.heardWhere, OutgoingConvert(fields[0]->text));   // 0x10292e18
                    strcpy(accountRegistration.videoCard, OutgoingConvert(fields[1]->text));   // 0x10292e18
                    strcpy(accountRegistration.provider, OutgoingConvert(fields[2]->text));   // 0x10292e18
                    strcpy(accountRegistration.cpuSpeed, OutgoingConvert(rollout_get_value(cpuSpeedRollout, cpuSpeedRollout->selected)));   // 0x10292e18
                    strcpy(accountRegistration.cpuMaker, OutgoingConvert(rollout_get_value(cpuMakerRollout, cpuMakerRollout->selected)));   // 0x10292e18
                    strcpy(accountRegistration.memory, OutgoingConvert(rollout_get_value(memoryRollout, memoryRollout->selected)));   // 0x10292e18
                    strcpy(accountRegistration.chipset3D, OutgoingConvert(rollout_get_value(chipsetRollout, chipsetRollout->selected)));   // 0x10292e18
                    strcpy(accountRegistration.cardMemory3D,   // 0x10292e18
                           OutgoingConvert(rollout_get_value(cardMemoryRollout, cardMemoryRollout->selected)));
                    strcpy(accountRegistration.soundCard, OutgoingConvert(rollout_get_value(soundCardRollout, soundCardRollout->selected)));   // 0x10292e18
                    strcpy(accountRegistration.connectionSpeed,   // 0x10292e18
                           OutgoingConvert(rollout_get_value(connectionRollout, connectionRollout->selected)));
                    next = SCREEN_REGISTER_PERSON;
                    done = true;
                } else if (event->element == cancelButton) {
                    freeRegStrings();
                    next = SCREEN_ACCOUNT;
                    done = true;
                }
                break;
            case UIEVENT_PRESS:
                for (i = 0; i < 16; i++) {
                    if (event->element == checkboxes[i]) {
                        if (ticked & (1 << i))
                            ticked &= ~(1 << i);
                        else
                            ticked |= 1 << i;
                        _itoa(ticked, accountRegistration.gameSystems, 10);   // 0x10292e18
                        break;
                    }
                }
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
    button_destroy(backButton);
    rollout_destroy(cpuSpeedRollout);
    rollout_destroy(cpuMakerRollout);
    rollout_destroy(memoryRollout);
    rollout_destroy(chipsetRollout);
    rollout_destroy(cardMemoryRollout);
    rollout_destroy(soundCardRollout);
    rollout_destroy(connectionRollout);
    for (i = 0; i < 16; i++) {
        if (checkboxes[i] != 0)
            checkbox_destroy(checkboxes[i]);
    }
    input_destroy(fields[0]);
    input_destroy(fields[1]);
    input_destroy(fields[2]);
    event_clear(0);
    return next;
}
