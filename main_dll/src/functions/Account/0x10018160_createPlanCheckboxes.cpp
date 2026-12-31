#include "Account.h"

// 0x10018160 -- shows the plans with their prices and the text about them: EverQuest's, or those of Legends when legends is 1. state is the account's;
// with ACCOUNTSTATE_NO_FREE_MONTH the text about the free month isn't shown. Mistake of the DLL: with more than 9 plans from the server it writes past
// the end of planCheckboxes, shownPlanNames and shownPlanPrices
void __cdecl createPlanCheckboxes(int state, int legends)
{
    bool rightColumn;
    short i;
    short checked;
    UITextBox *box;

    rightColumn = false;
    if (legends == 1)
        shownPlanCount = legendsPlanCount;   // 0x1005e258, 0x102955a0
    else
        shownPlanCount = planCount;   // 0x1005e258, 0x10293490
    labelNumber = REGTEXT_PLANS;   // 0x1005e7c8
    text_draw(screenSurface, 0x37, 0x4c, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                      regStrings->getEntry(labelNumber)->getName(), TEXTSIZE_NORMAL, 0);   // 0x102955a8, 0x1005e7c8
    chosenPlanCheckbox = 0;   // 0x1005e254
    for (i = 0; i < shownPlanCount; i++) {   // 0x1005e258
        checked = 0;
        if (i == accountBilling.plan)   // 0x10293e98
            checked = 1;
        if (legends == 1) {
            shownPlanNames[i] = legendsPlanNames[i];   // 0x10292df0, 0x10294174
            shownPlanPrices[i] = legendsPlanPrices[i];   // 0x10295578, 0x10293494
        } else {
            shownPlanNames[i] = planNames[i];   // 0x10292df0, 0x10294b74
            shownPlanPrices[i] = planPrices[i];   // 0x10295578, 0x10293994
        }
        if (!rightColumn) {
            planCheckboxes[i] = checkbox_create(screenSurface, 0xb8, i / 2 * 0x12 + 0x4c, L"chekbox1.bmp",   // 0x1005e26c, 0x1005e1b0
                L"chekbox2.bmp", checked, TEXTCOLOR_DARK_BROWN, shownPlanNames[i], TEXTSIZE_NORMAL, 0);   // 0x10292df0
            text_draw(screenSurface, 0x13a, i / 2 * 0x12 + 0x4c, TEXTCOLOR_DARK_BROWN, shownPlanPrices[i], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x10295578
        } else {
            planCheckboxes[i] = checkbox_create(screenSurface, 0x180, i / 2 * 0x12 + 0x4c, L"chekbox1.bmp",   // 0x1005e26c, 0x1005e1b0
                L"chekbox2.bmp", checked, TEXTCOLOR_DARK_BROWN, shownPlanNames[i], TEXTSIZE_NORMAL, 0);   // 0x10292df0
            text_draw(screenSurface, 0x202, i / 2 * 0x12 + 0x4c, TEXTCOLOR_DARK_BROWN, shownPlanPrices[i], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x10295578
        }
        rightColumn = !rightColumn;
        if (i == accountBilling.plan)   // 0x10293e98
            chosenPlanCheckbox = planCheckboxes[i];   // 0x1005e254, 0x1005e26c
    }
    labelNumber++;   // 0x1005e7c8
    box = textbox_create(screenSurface, 0x3b, 0x94, 0x203, 0x12c, 0x19, TEXTCOLOR_BLUE, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    if (state != ACCOUNTSTATE_NO_FREE_MONTH && legends == 0) {
        wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_FIRST_SUB]);   // 0x101eb590, 0x1007ff60
        textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    }
    if (legends == 0) {
        _snwprintf(sisaScratchBuffer, 0x1ffff, L"%s%s", eqText.strings[SISATEXT_NO_FREE_MONTH],   // 0x101eb590, 0x1007ff60
            eqText.strings[ABOUT_BILLING_EXTENSION_PLANS]);   // 0x1007ff60
        sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
    } else {
        wcsncpy(sisaScratchBuffer, eqText.strings[SISATEXT_PREMIUM_SUB], 0x20000);   // 0x101eb590, 0x1007ff60
        sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
    }
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    textbox_draw(box);
    textbox_destroy(box);
}
