#include "Account.h"

// 0x10018720 -- shows what Legends costs in box: the plan's price less the discount, and the day the billing starts
void __cdecl showLegendsPrice(float discount, time_t when, UITextBox *box)
{
    float price;
    float toPay;
    struct tm *day;
    wchar_t date[0x20];

    if (accountBilling.plan < 0 || box == 0)   // 0x10293e98
        return;
    swscanf(legendsPlanPrices[accountBilling.plan], L"$%f", &price);   // 0x10293494, 0x10293e98
    toPay = price - discount;
    day = localtime(&when);
    wcsncpy(date, IncommingConvert(formatDate(day)), 0x20);
    date[0x1f] = 0;
    if (toPay > 0.0f) {
        _snwprintf(sisaScratchBuffer, 0x20000, eqText.strings[PREMIUM_BILLING_TEXT_SMALL_DISCOUNT], toPay, price, date);   // 0x101eb590, 0x1007ff60
        sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
    } else {
        _snwprintf(sisaScratchBuffer, 0x20000, eqText.strings[PREMIUM_BILLING_TEXT_LARGE_DISCOUNT], price, date);   // 0x101eb590, 0x1007ff60
        sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
    }
    textbox_clear(box);
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
}
