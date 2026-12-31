// COMPILE_FLAGS: /O2
// Account: the zero-filled variables from 0x1005e250 to 0x1005e7d4. The section names give them their addresses. "= 0" would put a variable
// elsewhere. What the variables are for: the modules' headers.
#include "Account.h"

#pragma bss_seg(".datz$1005e250")
short paymentCount;                     // 0x1005e250 (our name): number of ways to pay
#pragma bss_seg(".datz$1005e254")
UICheckbox *chosenPlanCheckbox;         // 0x1005e254 (our name): the chosen plan's checkbox
#pragma bss_seg(".datz$1005e258")
short shownPlanCount;                   // 0x1005e258 (our name): number of plans shown
#pragma bss_seg(".datz$1005e25c")
UIScrollbar *historyScrollbar;          // 0x1005e25c (our name): the account history's scrollbar
#pragma bss_seg(".datz$1005e260")
UISurface *stateBackground;             // 0x1005e260 (our name): what was on the screen under the control for the state or province
#pragma bss_seg(".datz$1005e264")
int stateX;                             // 0x1005e264 (our name): that control's place: x
#pragma bss_seg(".datz$1005e268")
int stateY;                             // 0x1005e268 (our name): that control's place: y
#pragma bss_seg(".datz$1005e26c")
UICheckbox *planCheckboxes[10];         // 0x1005e26c (our name): the plans' checkboxes
#pragma bss_seg(".datz$1005e294")
int accountState;                       // 0x1005e294 (our name): the server's number for the account's state; ACCOUNTSTATE_ words for two of them.
                                        // Perhaps the Mac client's billing_mode
#pragma bss_seg(".datz$1005e298")
char dateText[0x20];                    // 0x1005e298 (our name): the date that formatDate returns
#pragma bss_seg(".datz$1005e2b8")
UIScrollableList *historyList;          // 0x1005e2b8 (our name): the account history's list
#pragma bss_seg(".datz$1005e2bc")
wchar_t accountStateText[0x200];        // 0x1005e2bc (our name): the server's text about the account's state
#pragma bss_seg(".datz$1005e6bc")
wchar_t chosenPaymentName[0x40];        // 0x1005e6bc (our name): the chosen way to pay: its text in s989reg.txt after the '-'
#pragma bss_seg(".datz$1005e73c")
UISurface *paymentBackground;           // 0x1005e73c (our name): what was on the screen under the ways to pay
#pragma bss_seg(".datz$1005e740")
UIInputField *couponField;              // 0x1005e740 (our name): the game card's number is typed here
#pragma bss_seg(".datz$1005e744")
char stationPasswordAgain[0x14];        // 0x1005e744 (our name): the station password typed a second time, to compare
#pragma bss_seg(".datz$1005e758")
UISurface *planBackground;              // 0x1005e758 (our name): what was on the screen under the plan's text
#pragma bss_seg(".datz$1005e75c")
int stateControl;                       // 0x1005e75c (our name): the control for the state or province, a STATECONTROL_ word
#pragma bss_seg(".datz$1005e760")
UICheckbox *paymentCheckboxes[10];      // 0x1005e760 (our name): the ways to pay
#pragma bss_seg(".datz$1005e788")
UIInputField *billingFields[10];        // 0x1005e788 (our name): the billing form's input fields; 1, 4, 7 and 9 stay empty
#pragma bss_seg(".datz$1005e7b0")
UICheckbox *chosenPaymentCheckbox;      // 0x1005e7b0 (our name): the chosen way to pay
#pragma bss_seg(".datz$1005e7b4")
bool waitDialogOpen;                    // 0x1005e7b4 (our name): the dialog that says to wait is open
#pragma bss_seg(".datz$1005e7b8")
UIRollout *stateRollout;                // 0x1005e7b8 (our name): the state or province, when it is a rollout
#pragma bss_seg(".datz$1005e7bc")
UIRollout *countryRollout;              // 0x1005e7bc (our name): the country
#pragma bss_seg(".datz$1005e7c0")
UIRollout *cardExpiresRollout;          // 0x1005e7c0 (our name): the card's last month
#pragma bss_seg(".datz$1005e7c4")
UIInputField *stateField;               // 0x1005e7c4 (our name): the state or province, when it is an input field
#pragma bss_seg(".datz$1005e7c8")
int labelNumber;                        // 0x1005e7c8 (our name): the number of the label to show next, a REGTEXT_ word
#pragma bss_seg(".datz$1005e7cc")
int historyFirst;                       // 0x1005e7cc (our name): the first line of the account history to ask for
#pragma bss_seg(".datz$1005e7d0")
int g_0x1005e7d0;                       // 0x1005e7d0: the first number of the server's answer about the history; nothing reads it
#pragma bss_seg(".datz$1005e7d4")
unsigned int historyCount;              // 0x1005e7d4 (our name): number of lines in the account history's message
#pragma bss_seg()
