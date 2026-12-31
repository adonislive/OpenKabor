#include "Account.h"
#include "Registration.h"
#include "Login.h"

// This one was not the first function in its file. The first is compiled a little differently: there the message dialogs
// share more of their code than in the DLL. Which "break" each message leaves by matters for the same reason.
void notFirstBillingForm() { }

// 0x100188c0 -- the billing form: a plan, a way to pay, the card or a game card. state is the account's state; legends is 1 for the Legends
// subscription, which first asks the server for the account's Legends state and its discount. Returns the next screen. Mistakes of the DLL: a server's
// text about the game card of about 0x380 characters or more runs over text; when the server has no discount twice before a plan is chosen, there is no
// box yet for the words about it, and textbox_clear reads from the null pointer; and a Legends plan has the number 100 below, but the switch has 103,
// so nothing writes the text of its question. The player sees what stands in sisaScratchBuffer: at first the price from 0x10018720, later also the
// words about a missing state, the server's refusal or the question before. It ends with "Subscribe to EverQuest?"; nothing uses the text for Legends,
// SISATEXT_CREDIT_CONFIRM2_PREMIUM
short __cdecl displayBillingFormScreen(int state, int legends)
{
    UIButton *cancelButton;
    UIButton *finishButton;
    UITextBox *box;                     // what Legends costs; 0 until a plan is chosen
    UIEvent *event;
    wchar_t text[0x400];
    float discount;
    int cents;
    time_t when;                        // the day the billing starts
    int tries;                          // how often the server had no discount
    int font;
    int planNumber;                     // 100 more for a Legends plan
    int controlBefore;
    short message;
    short i;
    short chosen;                       // the number of the checkbox that was clicked, -1 when it was none of them
    short next;
    bool done;
    bool sent;
    bool gotDiscount;
    bool asked;

    done = false;
    sent = false;
    next = SCREEN_ACCOUNT;
    discount = 0;
    box = 0;
    asked = false;
    gotDiscount = false;
    tries = 0;
    surface_background(screenSurface, L"news.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txbilling.bmp"), 0, 0);   // 0x1005e1b0
    paymentBackground = surface_create(0x24e, 0xc8, 0x10);   // 0x1005e73c
    surface_blit(paymentBackground, 0, 0, screenSurface, 0x18, 0xe8, 0x24e, 0xc8, 0);   // 0x1005e73c, 0x1005e1b0
    planBackground = surface_create(0x24e, 0x56, 0x10);   // 0x1005e758
    surface_blit(planBackground, 0, 0, screenSurface, 0x18, 0x92, 0x24e, 0x56, 0);   // 0x1005e758, 0x1005e1b0
    finishButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    cancelButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_FINISHBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_CANCELBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(cancelButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CANCELBUTTON], font, 0);   // 0x1007ff60
    button_text(finishButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_FINISHBUTTON], font, 0);   // 0x1007ff60
    memset(&accountBilling, 0, sizeof(accountBilling));   // 0x10293e98
    accountBilling.payment = -1;   // 0x10293e98
    accountBilling.plan = -1;   // 0x10293e98
    memset(planCheckboxes, 0, sizeof(planCheckboxes));   // 0x1005e26c
    memset(paymentCheckboxes, 0, sizeof(paymentCheckboxes));   // 0x1005e760
    memset(billingFields, 0, sizeof(billingFields));   // 0x1005e788
    wcscpy(chosenPaymentName, emptyWideText);   // 0x1005e6bc, 0x1005e12c
    couponField = 0;   // 0x1005e740
    saveStateBackground(0xb8, 0x158);
    createPlanCheckboxes(state, legends);
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    if (legends == 1) {
        premiumInfo.received = false;   // 0x10294168
        pack_begin(SISAMSG_REQUEST_PREMIUM_INFO);
        sendPackedMessage();
        waitDialogOpen = true;   // 0x1005e7b4
        showWaitDialog(eqText.strings[PREMIUM_BILLING_WAIT_FOR_SERVER]);   // 0x1007ff60
    }
    while (!done) {
        message = processAccountMessages();
        if (message != 0)
            sent = false;
        if (message == SISAMSG_BILLING_DONE) {
            if (legends == 1) {
                launchInstallerConfig();
                showConfirmationDialog(screenSurface, eqText.strings[MUST_QUIT_TO_PATCH], eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1007ff60
                next = SCREEN_QUIT;
            } else {
                showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_BILLING_FINISHED],   // 0x1005e1b0, 0x1007ff60
                                       eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                next = SCREEN_START_MENU;
            }
            closeNetworkLibrary();
            break;
        } else if (message == SISAMSG_COUPON_VALUE) {
            swprintf(text, eqText.strings[SISATEXT_COUPON_CONFIRM], sisaScratchBuffer,   // 0x1007ff60, 0x101eb590
                IncommingConvert(accountBilling.coupon));   // 0x10293e98
            if (showConfirmationDialog(screenSurface, text, eqText.strings[SISATEXT_YESBUTTON],   // 0x1005e1b0, 0x1007ff60
                                       eqText.strings[SISATEXT_NOBUTTON])) {   // 0x1007ff60
                if (!sendCouponBilling()) {
                    showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                } else {
                    sent = true;
                    waitDialogOpen = true;   // 0x1005e7b4
                    wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_VALIDATING_BILLING]);   // 0x101eb590, 0x1007ff60
                    showWaitDialog(sisaScratchBuffer);   // 0x101eb590
                }
            }
        } else if (message == SISAMSG_ERROR || message == SISA_CONNECTION_LOST) {
            freeRegStrings();
            done = true;
            next = SCREEN_ACCOUNT;
        } else if (message == SISAMSG_PREMIUM_DISCOUNT) {
            if (sisaScratchBuffer[0] == 0) {   // 0x101eb590
                tries++;
                if (tries < 2) {
                    sendNetworkCommand(SISAMSG_PREMIUM_DISCOUNT);
                } else {
                    wcsncpy(sisaScratchBuffer, eqText.strings[PREMIUM_BILLING_RETRIEVE_DISCOUNT_FAILED], 0x20000);   // 0x101eb590, 0x1007ff60
                    sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
                    textbox_clear(box);
                    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
                }
            } else {
                gotDiscount = true;
                swscanf(sisaScratchBuffer, L"%d %d", &cents, &when);   // 0x101eb590
                discount = cents * 0.01f;
                showLegendsPrice(discount, when, box);
            }
        }
        if (legends == 1 && premiumInfo.received) {   // 0x10294168
            if (premiumInfo.status != PREMIUMSTATUS_INVITED && premiumInfo.checkStatus   // 0x10294168
                && premiumInfo.status != PREMIUMSTATUS_ALLOWED) {   // 0x10294168
                done = true;
                freeRegStrings();
                switch (premiumInfo.status) {   // 0x10294168
                case PREMIUMSTATUS_NOT_LISTED:
                    // here and below the DLL compares the answer with 1; without "== true", also with if and else, the code comes out different
                    next = askToOpenWaitingList(eqText.strings[PREMIUM_WAITING_LIST_INFO]) == true ? SCREEN_QUIT : SCREEN_ACCOUNT;   // 0x1007ff60
                    break;
                case PREMIUMSTATUS_NOT_READY:
                    showConfirmationDialog(screenSurface, eqText.strings[PREMIUM_BILLING_NOT_READY],   // 0x1005e1b0, 0x1007ff60
                                           eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    next = SCREEN_ACCOUNT;
                    break;
                case PREMIUMSTATUS_IN_LINE:
                    showConfirmationDialog(screenSurface, eqText.strings[PREMIUM_BILLING_ALREADY_IN_LINE],   // 0x1005e1b0, 0x1007ff60
                                           eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    next = SCREEN_ACCOUNT;
                    break;
                case PREMIUMSTATUS_NOT_ACTIVE:
                    showConfirmationDialog(screenSurface, eqText.strings[PREMIUM_BILLING_REQUIRES_ACTIVE_ACCOUNT],   // 0x1005e1b0, 0x1007ff60
                        eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    next = SCREEN_ACCOUNT;
                    break;
                case PREMIUMSTATUS_UNFINISHED:
                    showConfirmationDialog(screenSurface, eqText.strings[PREMIUM_FINISH_SIGNUP],   // 0x1005e1b0, 0x1007ff60
                                           eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    next = SCREEN_ACCOUNT;
                    break;
                case PREMIUMSTATUS_START_OVER:
                    next = askToOpenWaitingList(eqText.strings[PREMIUM_START_SIGNUP_OVER]) == true ? SCREEN_QUIT : SCREEN_ACCOUNT;   // 0x1007ff60
                    break;
                }
            } else if (!asked) {
                sendNetworkCommand(SISAMSG_PREMIUM_DISCOUNT);
                asked = true;
            }
        }
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_PREVIOUS_FIELD:
                if (event->element == stateField) {   // 0x1005e7c4
                    input_focus(billingFields[6]);   // 0x1005e788
                    break;
                }
                for (i = 0; i < 10; i++) {
                    if (event->element == billingFields[i]) {   // 0x1005e788
                        if (i > 0) {
                            if (i == 8 && stateControl == STATECONTROL_TEXT) {   // 0x1005e75c
                                input_focus(stateField);   // 0x1005e7c4
                            } else {
                                if (i == 8 || i == 2 || i == 10 || i == 5)
                                    i--;
                                input_focus(billingFields[i - 1]);   // 0x1005e788
                            }
                        } else {
                            input_focus(billingFields[8]);   // 0x1005e788
                        }
                        break;
                    }
                }
                break;
            case UIEVENT_CLICK:
            case UIEVENT_NEXT_FIELD:
                if (event->element == stateField) {   // 0x1005e7c4
                    input_focus(billingFields[8]);   // 0x1005e788
                    break;
                }
                for (i = 0; i < 10; i++) {
                    if (event->element == billingFields[i]) {   // 0x1005e788
                        if (i < 8) {
                            if (i == 6 && stateControl == STATECONTROL_TEXT) {   // 0x1005e75c
                                input_focus(stateField);   // 0x1005e7c4
                            } else {
                                if (i == 6 || i == 3 || i == 0)
                                    i++;
                                input_focus(billingFields[i + 1]);   // 0x1005e788
                            }
                        } else {
                            input_focus(billingFields[0]);   // 0x1005e788
                        }
                        break;
                    }
                }
                if (event->element == cancelButton) {
                    freeRegStrings();
                    next = SCREEN_ACCOUNT;
                    done = true;
                } else if (event->element == finishButton && !sent) {
                    if (accountBilling.plan == -1) {   // 0x10293e98
                        showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_NOBILLING_ERROR],   // 0x1005e1b0, 0x1007ff60
                                               eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                        break;
                    }
                    if (legends == 1) {
                        if (!gotDiscount) {
                            if (tries < 2) {
                                showConfirmationDialog(screenSurface, eqText.strings[PLEASE_WAIT_FOR_DISCOUNT],   // 0x1005e1b0, 0x1007ff60
                                    eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                                break;
                            }
                            showConfirmationDialog(screenSurface, eqText.strings[PLEASE_COME_BACK_FOR_DISCOUNT],   // 0x1005e1b0, 0x1007ff60
                                eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                            done = true;
                            next = SCREEN_ACCOUNT;
                            break;
                        }
                    } else if (legends == 0 && accountBilling.plan == shownPlanCount - 1) {   // 0x10293e98, 0x1005e258
                        strncpy(accountBilling.coupon, OutgoingConvert(couponField->text), 0x3f);   // 0x10293e98, 0x1005e740
                        if (wcslen(couponField->text) == 0) {   // 0x1005e740
                            showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_NOBILLING_ERROR],   // 0x1005e1b0, 0x1007ff60
                                eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                        } else {
                            sent = true;
                            requestCouponValue(accountBilling.coupon);   // 0x10293e98
                        }
                        break;
                    }
                    if (accountBilling.payment == -1) {   // 0x10293e98
                        showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_NOBILLING_ERROR],   // 0x1005e1b0, 0x1007ff60
                                               eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                        break;
                    }
                    strcpy(accountBilling.state, OutgoingConvert(getStateControlText()));   // 0x10293e98
                    if (strcmpi(accountBilling.state, "XX") == 0) {   // 0x10293e98
                        wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_CHOOSE_STATE]);   // 0x101eb590, 0x1007ff60
                        showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                        break;
                    }
                    strncpy(accountBilling.paymentName, OutgoingConvert(chosenPaymentName), 0x3f);   // 0x10293e98, 0x1005e6bc
                    strncpy(accountBilling.cardNumber, OutgoingConvert(billingFields[0]->text), 0x3f);   // 0x10293e98, 0x1005e788
                    strncpy(accountBilling.cardExpires,   // 0x10293e98
                        OutgoingConvert(rollout_get_value(cardExpiresRollout, cardExpiresRollout->selected)), 7);   // 0x1005e7c0
                    strncpy(accountBilling.cardFirstName, OutgoingConvert(billingFields[2]->text), 0x3f);   // 0x10293e98, 0x1005e788
                    strncpy(accountBilling.cardLastName, OutgoingConvert(billingFields[3]->text), 0x3f);   // 0x10293e98, 0x1005e788
                    strncpy(accountBilling.game, "EverQuest", 0x3f);   // 0x10293e98
                    strncpy(accountBilling.address, OutgoingConvert(billingFields[5]->text), 0x7f);   // 0x10293e98, 0x1005e788
                    strncpy(accountBilling.city, OutgoingConvert(billingFields[6]->text), 0x3f);   // 0x10293e98, 0x1005e788
                    strncpy(accountBilling.zip, OutgoingConvert(billingFields[8]->text), 0x1f);   // 0x10293e98, 0x1005e788
                    strncpy(accountBilling.country,   // 0x10293e98
                            OutgoingConvert(rollout_get_value(countryRollout, countryRollout->selected)), 0x1f);   // 0x1005e7bc
                    clearIfOnlySpaces(billingFields[0]->text);   // 0x1005e788
                    clearIfOnlySpaces(billingFields[2]->text);   // 0x1005e788
                    clearIfOnlySpaces(billingFields[3]->text);   // 0x1005e788
                    clearIfOnlySpaces(billingFields[5]->text);   // 0x1005e788
                    clearIfOnlySpaces(billingFields[6]->text);   // 0x1005e788
                    clearIfOnlySpaces(billingFields[8]->text);   // 0x1005e788
                    clearIfOnlySpaces(chosenPaymentName);   // 0x1005e6bc
                    if (wcslen(chosenPaymentName) != 0 && wcslen(billingFields[0]->text) != 0   // 0x1005e6bc, 0x1005e788
                        && strlen(accountBilling.cardExpires) != 0   // 0x10293e98
                        && wcslen(billingFields[2]->text) != 0 && wcslen(billingFields[3]->text) != 0   // 0x1005e788
                        && strlen(accountBilling.game) != 0   // 0x10293e98
                        && wcslen(billingFields[5]->text) != 0 && wcslen(billingFields[6]->text) != 0   // 0x1005e788
                        && strlen(accountBilling.state) != 0   // 0x10293e98
                        && wcslen(billingFields[8]->text) != 0 && strlen(accountBilling.country) != 0) {   // 0x1005e788, 0x10293e98
                        if (strlen(accountBilling.cardNumber) < 13) {   // 0x10293e98
                            showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_NOT_ENOUGH_CC_DIGITS],   // 0x1005e1b0, 0x1007ff60
                                eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                            break;
                        }
                        planNumber = accountBilling.plan;   // 0x10293e98
                        if (legends == 1)
                            planNumber += 100;
                        switch (planNumber) {   // 0 to 4: 1, 3, 6, 12 and 24 months
                        case 0:
                            swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_CREDIT_CONFIRM_1M],   // 0x101eb590, 0x1007ff60
                                shownPlanNames[accountBilling.plan], shownPlanPrices[accountBilling.plan]);   // 0x10292df0, 0x10293e98, 0x10295578
                            break;
                        case 1:
                            swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_CREDIT_CONFIRM_3M],   // 0x101eb590, 0x1007ff60
                                shownPlanNames[accountBilling.plan], shownPlanPrices[accountBilling.plan]);   // 0x10292df0, 0x10293e98, 0x10295578
                            break;
                        case 2:
                            swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_CREDIT_CONFIRM_6M],   // 0x101eb590, 0x1007ff60
                                shownPlanNames[accountBilling.plan], shownPlanPrices[accountBilling.plan]);   // 0x10292df0, 0x10293e98, 0x10295578
                            break;
                        case 3:
                            swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_CREDIT_CONFIRM_12M],   // 0x101eb590, 0x1007ff60
                                shownPlanPrices[accountBilling.plan]);   // 0x10295578, 0x10293e98
                            break;
                        case 4:
                            swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_CREDIT_CONFIRM_24M],   // 0x101eb590, 0x1007ff60
                                shownPlanPrices[accountBilling.plan]);   // 0x10295578, 0x10293e98
                            break;
                        case 103:
                            swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_CREDIT_CONFIRM_PREMIUM_1M],   // 0x101eb590, 0x1007ff60
                                shownPlanPrices[accountBilling.plan]);   // 0x10295578, 0x10293e98
                            break;
                        }
                        if (legends == 0 && state != ACCOUNTSTATE_NO_FREE_MONTH && (planNumber < 3 || planNumber > 4))
                            wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_CREDIT_CONFIRM1]);   // 0x101eb590, 0x1007ff60
                        wcscat(sisaScratchBuffer, eqText.strings[SISATEXT_CREDIT_CONFIRM2]);   // 0x101eb590, 0x1007ff60
                        if (showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_YESBUTTON],   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                                eqText.strings[SISATEXT_NOBUTTON])) {   // 0x1007ff60
                            if (legends == 1)
                                accountBilling.plan += 100;   // 0x10293e98
                            if (!sendBilling()) {
                                showConfirmationDialog(screenSurface, sisaScratchBuffer,   // 0x1005e1b0, 0x101eb590
                                                       eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                            } else {
                                sent = true;
                                waitDialogOpen = true;   // 0x1005e7b4
                                wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_VALIDATING_BILLING]);   // 0x101eb590, 0x1007ff60
                                showWaitDialog(sisaScratchBuffer);   // 0x101eb590
                            }
                            if (legends == 1)
                                accountBilling.plan -= 100;   // 0x10293e98
                        }
                    } else {
                        showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_NOBILLING_ERROR],   // 0x1005e1b0, 0x1007ff60
                                               eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                    }
                }
                break;
            case UIEVENT_PRESS:
                if (event->element == countryRollout && countryRollout->open == 0) {   // 0x1005e7bc
                    controlBefore = stateControl;   // 0x1005e75c
                    chooseStateControl();
                    if (stateControl != controlBefore) {   // 0x1005e75c
                        destroyStateControl();
                        strcpy(accountBilling.state, emptyText);   // 0x10293e98, 0x1005e130
                        createStateControl(0x10, 0xb8, 0x15a, IncommingConvert(accountBilling.state));   // 0x10293e98
                    }
                    break;
                }
                chosen = checkbox_select((UICheckbox *)event->element, planCheckboxes, shownPlanCount,   // 0x1005e26c, 0x1005e258
                                         &chosenPlanCheckbox);   // 0x1005e254
                if (chosen != -1) {
                    clearBillingForm();
                    surface_blit(screenSurface, 0x18, 0x92, planBackground, 0, 0, 0x24e, 0x56, 0);   // 0x1005e1b0, 0x1005e758
                    surface_blit(screenSurface, 0x18, 0xe8, paymentBackground, 0, 0, 0x24e, 0xc8, 0);   // 0x1005e1b0, 0x1005e73c
                    accountBilling.plan = chosen;   // 0x10293e98
                    if (legends == 0 && chosen == shownPlanCount - 1) {   // 0x1005e258
                        createCouponField();
                    } else {
                        createPaymentCheckboxes();
                        if (legends == 1) {
                            if (box == 0)
                                box = textbox_create(screenSurface, 0x41, 0x64, 0x1fe, 0x5a, 6, TEXTCOLOR_BLUE, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
                            else
                                textbox_clear(box);
                            if (gotDiscount)
                                showLegendsPrice(discount, when, box);
                            else
                                textbox_add_lines(box, eqText.strings[PREMIUM_WAITING_FOR_DISCOUNT]);   // 0x1007ff60
                        }
                    }
                } else {
                    chosen = checkbox_select((UICheckbox *)event->element, paymentCheckboxes, paymentCount,   // 0x1005e760, 0x1005e250
                                             &chosenPaymentCheckbox);   // 0x1005e7b0
                    if (chosen != -1) {
                        surface_blit(screenSurface, 0x18, 0xe8, paymentBackground, 0, 0, 0x24e, 0xc8, 0);   // 0x1005e1b0, 0x1005e73c
                        accountBilling.payment = chosen;   // 0x10293e98
                        createCardForm();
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
    if (waitDialogOpen) {   // 0x1005e7b4
        waitDialogOpen = false;   // 0x1005e7b4
        closeWaitDialog();
        next = SCREEN_START_MENU;
    }
    cursorVisible = false;   // 0x1005e174
    button_destroy(cancelButton);
    button_destroy(finishButton);
    for (i = 0; i < 10; i++) {
        if (planCheckboxes[i] != 0)   // 0x1005e26c
            checkbox_destroy(planCheckboxes[i]);   // 0x1005e26c
    }
    clearBillingForm();
    destroyStateControl();
    surface_release(stateBackground);   // 0x1005e260
    stateBackground = 0;   // 0x1005e260
    if (countryRollout != 0) {   // 0x1005e7bc
        rollout_destroy(countryRollout);   // 0x1005e7bc
        countryRollout = 0;   // 0x1005e7bc
    }
    if (cardExpiresRollout != 0) {   // 0x1005e7c0
        rollout_destroy(cardExpiresRollout);   // 0x1005e7c0
        cardExpiresRollout = 0;   // 0x1005e7c0
    }
    if (box != 0)
        textbox_destroy(box);
    surface_release(paymentBackground);   // 0x1005e73c
    surface_release(planBackground);   // 0x1005e758
    event_clear(0);
    return next;
}
