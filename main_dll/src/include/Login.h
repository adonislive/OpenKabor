// Login.h -- guild, start, credits and login screens (0x10020a40..0x1002349e). The names are ours.
#ifndef LOGIN_H
#define LOGIN_H

#include "PremiumInfo.h"
#include "UI.h"
#include "Comms.h"
#include "LocalizedText.h"
#include "Screens.h"

// A guild application's status; the names are ours, after the words that the list shows. 0x10020a40 lets 5 pass too; nothing says what that is
#define GUILDSTATUS_NEEDS_REVISION -1
#define GUILDSTATUS_SUBMITTED 0
#define GUILDSTATUS_REVISED 1
#define GUILDSTATUS_UNDER_REVIEW 2
#define GUILDSTATUS_INITIAL_APPROVAL 3
#define GUILDSTATUS_ACCEPTED 4
struct GuildPageRow {                   // 0x58 bytes, one row of the guild list
    int status;                         // +0x00: a GUILDSTATUS_ word
    int field_04;                       // +0x04: nothing in the DLL reads or writes it
    char date[0xc];                     // +0x08
    char name[0x40];                    // +0x14: the guild's name
    int field_54;                       // +0x54: nothing in the DLL reads or writes it
};

extern short creditsLinesLeft;             // 0x100585d8: credits: empty lines still to scroll after the last one, -1 before that
extern int loginScreen;                    // 0x10058650: the login screen that is open: SCREEN_LOGIN, SCREEN_PIN_CHANGE or SCREEN_NEXT_CODE, else -1
extern wchar_t guildStatusNames[6][0x40];  // 0x10067980: the guild list's words for GuildPageRow.status -1 to 4
extern wchar_t guildName[0x40];            // 0x10067c80: the guild form: the guild's name
extern UIRollout *guildStatusRollout;      // 0x10067d00: the guild form: the rollout with the status, only for a GM
extern wchar_t guildComments[0x12c];       // 0x10067d04: the guild form: the GM's comments
extern wchar_t guildNameBefore[0x40];      // 0x10067f5c: the guild form: the name as the server sent it; it goes back too, so the server finds the guild
extern wchar_t guildSummary[0xfa0];        // 0x10067fdc: the guild form: the summary of the guild's charter
extern int guildFormRights;                // 0x10069f1c: the guild form: with 2 the status can also be set to "Lead Confirms!"
extern int guildFormNumber;                // 0x10069f20: the guild form: 0 a new guild, 1 the player's own, else the GM's form, on which this number is shown
extern GuildPageRow guildRows[1000];       // 0x10069f28: the guild list
extern UIInputField *guildFields[3];       // 0x1007f6e8: the guild form's input fields: name, summary, comments
extern const wchar_t *guildStatusChoices;  // 0x1007f6f4: the guild form: the texts of the status rollout, with '~' between
extern wchar_t g_0x1007f6f8[0xc];          // the guild form: a text of up to 12 characters, as long as the list's date; nothing reads it
extern int guildStatus;                    // 0x1007f710: the guild form: the status, a GUILDSTATUS_ word
extern int guildCount;                     // 0x1007f714: number of guilds in guildRows
extern char creditsLine[0x400];            // 0x1007f718: credits: the line being drawn
extern UISurface *creditsLineImage;        // 0x1007fb18: credits: that line as a picture
extern char *creditsText;                  // 0x1007fb1c: credits: the text of credits.txt
extern char *creditsNext;                  // 0x1007fb20: credits: the next line in creditsText
extern UISurface *statusBackground;        // 0x1007fb24: what was on the screen under the login screens' status line
extern wchar_t g_0x1022b7a0[];             // the three login screens empty it; nothing reads it

// the functions that return a short show a screen and return the number of the next one
void __cdecl processGuildForm(void *message);
void __cdecl processGuildList(void *message);
void __cdecl fillGuildList(UIScrollableList *list, UIScrollbar *scrollbar);
short __cdecl displayGuildListScreen();
void __cdecl createGuildForm();
void __cdecl sendGuildForm();
void __cdecl destroyGuildForm();
short __cdecl displayGuildFormScreen();
void __cdecl displaySplashScreen(const wchar_t *imageName, const wchar_t *firstLine, const wchar_t *secondLine);
short __cdecl displayStartMenu();
void __cdecl drawNextCreditLine();
void __cdecl displayCreditsScreen();
void __cdecl showConnectingScreen();
void __cdecl endConnectingScreen();
bool __cdecl attemptLogin(const wchar_t *name, const wchar_t *password);
bool __cdecl submitNewPIN(const wchar_t *pin, const wchar_t *again);
bool __cdecl submitNextCode(const wchar_t *code);
bool __cdecl loadLastLoginName(char *name);
void __cdecl clearStatusMessage();
void __cdecl showStatusMessage(const wchar_t *text);
short __cdecl displayLoginScreen();
short __cdecl displayPINChangeScreen();
short __cdecl displayNextCodeScreen();

// outside this module
void __cdecl surface_background(UISurface *surface, const wchar_t *name, int bitsPerPixel);
int __cdecl text_draw_centered(UISurface *surface, int x, int y, int color, const wchar_t *text, int font, int weight);
int __cdecl askToBuyLegends();
const char * __cdecl getLocalizedFileName(const char *name);
wchar_t * __cdecl IncommingConvert(const char *text);
bool __cdecl SisaConnectToServer(wchar_t *warning);
void __cdecl SisaSendLoginRequest(const wchar_t *name, const wchar_t *password, const wchar_t *server, int transparent);
void __cdecl sendNextCodeToServer(const wchar_t *code);
void __cdecl sendNewPINToServer(const wchar_t *pin);
int __cdecl SisaLoginMsgLoop();
void __cdecl requestPlans();

#endif
