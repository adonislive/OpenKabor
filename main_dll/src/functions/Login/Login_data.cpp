// COMPILE_FLAGS: /O2
// Login: the zero-filled variables from 0x10067980 to 0x1007fb24. The section names give them their addresses. "= 0" would put a variable elsewhere.
// What the variables are for: the modules' headers.
#include "Login.h"

#pragma bss_seg(".datz$10067980")
wchar_t guildStatusNames[6][0x40];      // 0x10067980 (our name): the guild list's words for GuildPageRow.status -1 to 4
#pragma bss_seg(".datz$10067c80")
wchar_t guildName[0x40];                // 0x10067c80 (our name): the guild form: the guild's name
#pragma bss_seg(".datz$10067d00")
UIRollout *guildStatusRollout;          // 0x10067d00 (our name): the guild form: the rollout with the status, only for a GM
#pragma bss_seg(".datz$10067d04")
wchar_t guildComments[0x12c];           // 0x10067d04 (our name): the guild form: the GM's comments
#pragma bss_seg(".datz$10067f5c")
wchar_t guildNameBefore[0x40];          // 0x10067f5c (our name): the guild form: the name as the server sent it; it goes back too, to find the guild by
#pragma bss_seg(".datz$10067fdc")
wchar_t guildSummary[0xfa0];            // 0x10067fdc (our name): the guild form: the summary of the guild's charter
#pragma bss_seg(".datz$10069f1c")
int guildFormRights;                    // 0x10069f1c (our name): the guild form: with 2 the status can also be set to "Lead Confirms!"
#pragma bss_seg(".datz$10069f20")
int guildFormNumber;                    // 0x10069f20 (our name): the guild form: 0 a new guild, 1 the player's own, else the GM's form, which shows the number
#pragma bss_seg(".datz$10069f28")
GuildPageRow guildRows[1000];           // 0x10069f28 (our name): the guild list
#pragma bss_seg(".datz$1007f6e8")
UIInputField *guildFields[3];           // 0x1007f6e8 (our name): the guild form's input fields: name, summary, comments
#pragma bss_seg(".datz$1007f6f4")
const wchar_t *guildStatusChoices;      // 0x1007f6f4 (our name): the guild form: the texts of the status rollout, with '~' between
#pragma bss_seg(".datz$1007f6f8")
wchar_t g_0x1007f6f8[0xc];              // 0x1007f6f8: the guild form: a text of up to 12 characters; nothing reads it
#pragma bss_seg(".datz$1007f710")
int guildStatus;                        // 0x1007f710 (our name): the guild form: the status, a GUILDSTATUS_ word
#pragma bss_seg(".datz$1007f714")
int guildCount;                         // 0x1007f714 (our name): number of guilds in guildRows
#pragma bss_seg(".datz$1007f718")
char creditsLine[0x400];                // 0x1007f718 (our name): credits: the line being drawn
#pragma bss_seg(".datz$1007fb18")
UISurface *creditsLineImage;            // 0x1007fb18 (our name): credits: that line as a picture
#pragma bss_seg(".datz$1007fb1c")
char *creditsText;                      // 0x1007fb1c (our name): credits: the text of credits.txt
#pragma bss_seg(".datz$1007fb20")
char *creditsNext;                      // 0x1007fb20 (our name): credits: the next line in creditsText
#pragma bss_seg(".datz$1007fb24")
UISurface *statusBackground;            // 0x1007fb24 (our name): what was on the screen under the login screens' status line
#pragma bss_seg()
