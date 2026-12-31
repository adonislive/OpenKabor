// Account.h -- eqmain's registration, billing and account screens (0x10013ff0..0x1001a934). Struct,
// field and variable names are ours, from what the code does with them and from the DLL's texts. So are the function names.
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <ctype.h>
#include <stdio.h>
#include <time.h>
#include "AccountRegistration.h"
#include "Text.h"
#include "Comms.h"
#include "Messages.h"
#include "Registration.h"
#include "Image.h"
#include "ItemList.h"
#include "Screens.h"
#include "LocalizedText.h"

extern char stationPasswordAgain[];        // 0x1005e744: the station password typed a second time, to compare
extern wchar_t legendsPlanPrices[][0x40];  // 0x10293494: the Legends plans' prices
struct AccountBilling {                    // 0x2cc bytes: what was typed in the billing form; it is sent as one block (0x10031280)
    short plan;                            // +0x000: the chosen plan, -1 none; 100 more for a Legends plan while it is sent
    short payment;                         // +0x002: the chosen way to pay, -1 none
    char paymentName[0x40];                // +0x004: its text
    char cardNumber[0x40];                 // +0x044: at least 13 characters
    char cardExpires[8];                   // +0x084: a value of REGTEXT_CARD_DATES: month and year, 0801 for August 2001
    char cardLastName[0x40];               // +0x08c: REGTEXT_CARD_LAST_NAME
    char cardFirstName[0x40];              // +0x0cc: REGTEXT_CARD_FIRST_NAME
    char address[0x80];                    // +0x10c
    char city[0x40];                       // +0x18c: labeled with REGTEXT_CITY of the registration form
    char state[0x40];                      // +0x1cc: state or province; "XX" when none is chosen
    char zip[0x20];                        // +0x20c: labeled with REGTEXT_ZIP of the registration form
    char country[0x20];                    // +0x22c
    char game[0x40];                       // +0x24c: always "EverQuest"
    char coupon[0x40];                     // +0x28c: "Coupon ID": the game card's number, for the last plan
};
extern AccountBilling accountBilling;      // 0x10293e98: what was typed in the billing form
extern short planCount;                    // 0x10293490: number of plans; the last one is the game card
extern short legendsPlanCount;             // 0x102955a0: number of Legends plans, always 1
extern wchar_t planPrices[][0x40];         // 0x10293994: the plans' prices
extern wchar_t legendsPlanNames[][0x80];   // 0x10294174: the Legends plans' names
extern wchar_t planNames[][0x80];          // 0x10294b74: the plans' names
extern const wchar_t *shownPlanNames[];    // 0x10292df0: the plans' names shown
extern const wchar_t *shownPlanPrices[];   // 0x10295578: the plans' prices shown
extern short paymentCount;                 // 0x1005e250: number of ways to pay
extern UICheckbox *chosenPlanCheckbox;     // 0x1005e254: the chosen plan's checkbox
extern short shownPlanCount;               // 0x1005e258: number of plans shown
extern UIScrollbar *historyScrollbar;      // 0x1005e25c: the account history's scrollbar
extern UICheckbox *planCheckboxes[10];     // 0x1005e26c: the plans' checkboxes
extern UIScrollableList *historyList;      // 0x1005e2b8: the account history's list
extern wchar_t chosenPaymentName[];        // 0x1005e6bc: the chosen way to pay: its text in s989reg.txt after the '-'
extern UIInputField *couponField;          // 0x1005e740: the game card's number is typed here
extern UICheckbox *paymentCheckboxes[10];  // 0x1005e760: the ways to pay
extern UIInputField *billingFields[10];    // 0x1005e788: the billing form's input fields; 1, 4, 7 and 9 stay empty
extern UICheckbox *chosenPaymentCheckbox;  // 0x1005e7b0: the chosen way to pay
extern int historyFirst;                   // 0x1005e7cc: the first line of the account history to ask for
extern int g_0x1005e7d0;                   // 0x1005e7d0: the first number of the server's answer about the history; nothing reads it
extern unsigned int historyCount;          // 0x1005e7d4: number of lines in the account history's message
extern bool editingRegistration;           // 0x101c06bc: an account that exists is being changed (EDIT REGISTRATION): the forms' checks are left out

extern bool waitDialogOpen;                // 0x1005e7b4: the dialog that says to wait is open
extern char dateText[];                    // 0x1005e298: the date that formatDate returns
extern char dayNames[][10];                // 0x10057bfc: the days of the week
extern char monthNames[][10];              // 0x10057c44: the months

extern UISurface *paymentBackground;       // 0x1005e73c: what was on the screen under the ways to pay
extern UISurface *planBackground;          // 0x1005e758: what was on the screen under the plan's text
extern RegStrings *regStrings;             // 0x102955a8: the texts and choices of s989reg.txt
extern UISurface *stateBackground;         // 0x1005e260: what was on the screen under the control for the state or province
extern int stateX;                         // 0x1005e264: that control's place: x
extern int stateY;                         // 0x1005e268: that control's place: y
// the control for the state or province; the names are ours
#define STATECONTROL_CANADA 0              // a rollout with Canada's provinces
#define STATECONTROL_USA 1                 // a rollout with the states of the USA
#define STATECONTROL_TEXT 2                // an input field, for any other country
extern int stateControl;                   // 0x1005e75c: the control for the state or province, a STATECONTROL_ word
extern UIRollout *stateRollout;            // 0x1005e7b8: the state or province, when it is a rollout
extern UIRollout *countryRollout;          // 0x1005e7bc: the country
extern UIRollout *cardExpiresRollout;      // 0x1005e7c0: the card's last month
extern UIInputField *stateField;           // 0x1005e7c4: the state or province, when it is an input field
extern int labelNumber;                    // 0x1005e7c8: the number of the label to show next, a REGTEXT_ word

bool __cdecl isDateValid(const char *text);
short __cdecl displayAccountMenu();
bool __cdecl checkRegisterPersonInput();
bool __cdecl checkRegisterAccountInput();
void __cdecl createLabeledInputField(int labelX, int labelY, int x, int y, int width, const wchar_t *label, UIInputField **field, int size,
    const wchar_t *text);
void __cdecl createFormInputField(int x, int y, const wchar_t *label, UIInputField **field, int size, const wchar_t *text);
void __cdecl createCheckboxGroup(UICheckbox **checkboxes, int x, int y, RegisterEntry *entry, int step, int rowHeight, int checked);
int __cdecl processAccountMessages();
void __cdecl saveStateBackground(int x, int y);
void __cdecl destroyStateControl();
const wchar_t * __cdecl getStateControlText();
void __cdecl chooseStateControl();
void __cdecl createStateControl(int rows, int x, int y, const wchar_t *text);
short __cdecl displayRegisterPersonScreen();
short __cdecl displayRegisterComputerScreen();
short __cdecl displayRegisterAccountScreen();
void __cdecl createPaymentCheckboxes();
void __cdecl createCardForm();
void __cdecl createCouponField();
void __cdecl createPlanCheckboxes(int state, int legends);
void __cdecl clearBillingForm();
bool __cdecl getBrowserPath(wchar_t *path, DWORD size);
bool __cdecl launchBrowserWithURL(const wchar_t *address);
bool __cdecl askToOpenWaitingList(const wchar_t *text);
char * __cdecl formatDate(const struct tm *date);
void __cdecl showLegendsPrice(float discount, time_t when, UITextBox *box);
void __cdecl launchInstallerConfig();
short __cdecl displayBillingFormScreen(int state, int legends);
short __cdecl displayChangeAccountMenu();
short __cdecl displayEndBillingScreen();
short __cdecl displayAccountHistoryScreen();
void __cdecl processAccountHistory(char *message);
short __cdecl displayBillingChoiceScreen(int state);
int __cdecl displayBillingScreen(int screen);
int __cdecl showLegendsOnlyDialog();

#endif
