#include "Account.h"

// 0x10017cc0 -- shows the form for the card and its owner's address, after a way to pay was chosen
void __cdecl createCardForm()
{
    const wchar_t *text;
    int i;

    labelNumber = REGTEXT_PAYMENT;   // 0x1005e7c8
    text = regStrings->getEntry(labelNumber)->getItemByIndex(0);   // 0x102955a8, 0x1005e7c8
    for (i = 0; i < accountBilling.payment; i++)   // 0x10293e98
        text = regStrings->getEntry(labelNumber)->getNextItem();   // 0x102955a8, 0x1005e7c8
    while (*text != L'-')
        text++;
    text++;
    wcscpy(chosenPaymentName, text);   // 0x1005e6bc
    for (i = 0; i < 10; i++) {
        if (billingFields[i] != 0) {   // 0x1005e788
            input_destroy(billingFields[i]);   // 0x1005e788
            billingFields[i] = 0;   // 0x1005e788
        }
    }
    labelNumber = REGTEXT_CARD_NUMBER;   // 0x1005e7c8
    createFormInputField(0xb8, 0xe8, regStrings->getEntry(labelNumber)->getName(), &billingFields[0], 0x40, 0);   // 0x102955a8, 0x1005e7c8, 0x1005e788
    labelNumber++;   // 0x1005e7c8
    text_draw(screenSurface, 0x37, 0xfb, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                      regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
    labelNumber++;   // 0x1005e7c8
    createFormInputField(0xb8, 0x10e, regStrings->getEntry(labelNumber)->getName(), &billingFields[2], 0x40, 0);   // 0x102955a8, 0x1005e7c8, 0x1005e788
    labelNumber++;   // 0x1005e7c8
    createFormInputField(0xb8, 0x121, regStrings->getEntry(labelNumber)->getName(), &billingFields[3], 0x40, 0);   // 0x102955a8, 0x1005e7c8, 0x1005e788
    labelNumber += 2;   // 0x1005e7c8
    createFormInputField(0xb8, 0x134, regStrings->getEntry(labelNumber)->getName(), &billingFields[5], 0x80, 0);   // 0x102955a8, 0x1005e7c8, 0x1005e788
    labelNumber = REGTEXT_CITY;   // 0x1005e7c8
    createFormInputField(0xb8, 0x147, regStrings->getEntry(labelNumber)->getName(), &billingFields[6], 0x40, 0);   // 0x102955a8, 0x1005e7c8, 0x1005e788
    labelNumber++;   // 0x1005e7c8
    text_draw(screenSurface, 0x37, 0x15a, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                      regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
    labelNumber++;   // 0x1005e7c8
    createFormInputField(0xb8, 0x16d, regStrings->getEntry(labelNumber)->getName(), &billingFields[8], 0x20, 0);   // 0x102955a8, 0x1005e7c8, 0x1005e788
    labelNumber++;   // 0x1005e7c8
    text_draw(screenSurface, 0x37, 0x180, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                      regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
    labelNumber++;   // 0x1005e7c8
    input_focus(billingFields[0]);   // 0x1005e788
    destroyStateControl();
    if (countryRollout != 0) {   // 0x1005e7bc
        rollout_destroy(countryRollout);   // 0x1005e7bc
        countryRollout = 0;   // 0x1005e7bc
    }
    labelNumber = REGTEXT_COUNTRIES;   // 0x1005e7c8
    strcpy(accountBilling.country, emptyText);   // 0x10293e98, 0x1005e130
    strcpy(accountBilling.state, emptyText);   // 0x10293e98, 0x1005e130
    countryRollout = rollout_create(screenSurface, 0xb8, 0x180, 0, IncommingConvert(accountBilling.country),   // 0x1005e7bc, 0x1005e1b0, 0x10293e98
        regStrings->getEntry(labelNumber), true, false);   // 0x102955a8, 0x1005e7c8
    rollout_set_rows(countryRollout, 0x10, rollout_find(countryRollout, eqText.strings[SISATEXT_USA]));   // 0x1005e7bc, 0x1007ff60
    if (cardExpiresRollout != 0) {   // 0x1005e7c0
        rollout_destroy(cardExpiresRollout);   // 0x1005e7c0
        cardExpiresRollout = 0;   // 0x1005e7c0
    }
    labelNumber++;   // 0x1005e7c8
    cardExpiresRollout = rollout_create(screenSurface, 0xb8, 0xfb, 0,   // 0x1005e7c0, 0x1005e1b0
        regStrings->getEntry(labelNumber)->getName(), regStrings->getEntry(labelNumber), true, false);   // 0x102955a8, 0x1005e7c8
    rollout_set_rows(cardExpiresRollout, 0xd, 0);   // 0x1005e7c0
    createStateControl(0x10, 0xb8, 0x15a, IncommingConvert(accountBilling.state));   // 0x10293e98
}
