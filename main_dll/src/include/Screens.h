// Screens.h -- the numbers of the screens. Every screen function returns the number of the next one, and new_dll_main 0x10025300
// goes there; screenAfterLogin 0x1005877c and returnScreen 0x1005877e hold such numbers too. Two functions, 0x10016aa0 and
// 0x1002a010, return the number negative after a key for Luclin: then new_dll_main shows the graphics options first.
// The names are ours, from what each screen shows (its pictures, its buttons and their notes in eqtext.txt).
#ifndef SCREENS_H
#define SCREENS_H

#define SCREEN_LOGIN                0x00    // name and password
#define SCREEN_ACCOUNT              0x01    // menu: NEW ACCOUNT, CHANGE ACCOUNT, END BILLING, EXIT
#define SCREEN_CREDITS              0x02    // credits.txt, scrolled
#define SCREEN_QUIT                 0x03    // no screen: leave the program
#define SCREEN_CHAT                 0x04    // chat, on the chat server
#define SCREEN_NEWS                 0x05    // eqnews.txt
#define SCREEN_CHAT_HELP            0x06    // chathelp.txt
#define SCREEN_START_MENU           0x07    // the first menu: CONNECT, ACCOUNT, CREDITS, OPTIONS, EXIT
                                            // 0x08: not used
#define SCREEN_CHANGE_ACCOUNT       0x09    // menu: EDIT REGISTRATION, EDIT BILLING, CHANGE PASSWORD, EXIT
#define SCREEN_CANCEL_ACCOUNT       0x0a    // END BILLING: asks for the password and ends the subscription
#define SCREEN_ACCOUNT_HISTORY      0x0b    // the account's history, from the server; nothing goes here
#define SCREEN_BILLING              0x0c    // the choice between EverQuest's and Legends' billing; nothing goes here, see 0x12
#define SCREEN_BILLING_EQ           0x0d    // the billing form for EverQuest
#define SCREEN_BILLING_LEGENDS      0x0e    // the billing form for Legends
#define SCREEN_REGISTER_PERSON      0x0f    // registration, first page: name, address, email, date of birth
#define SCREEN_REGISTER_COMPUTER    0x10    // second page: questions about the computer
#define SCREEN_REGISTER_ACCOUNT     0x11    // third page: account key, chat handle, station name and password
#define SCREEN_EDIT_BILLING         0x12    // the same screen as SCREEN_BILLING, from EDIT BILLING or after registering
                                            // 0x13: not used
#define SCREEN_PLAY                 0x14    // no screen: the DLL ends and the game starts
#define SCREEN_SERVER_SELECT        0x15    // the list of servers
#define SCREEN_CHARACTER_TRANSFER   0x16    // moves the characters to another server
#define SCREEN_OPTIONS              0x17    // OPTIONS: display adapter, language, graphics and memory
                                            // 0x18: not used
#define SCREEN_NEWS_CHECK           0x19    // the news if it is new since the last time, then the servers
#define SCREEN_LOGIN_HELP           0x1a    // loghelp.txt
#define SCREEN_GUILDS               0x1b    // the guild applications, with their status
#define SCREEN_GUILD_FORM           0x1c    // the form for one guild
#define SCREEN_POLL                 0x1d    // a question with four answers or more
#define SCREEN_EXPANSIONS           0x1e    // the choice of an expansion to register
#define SCREEN_KUNARK               0x1f    // the key for The Ruins of Kunark
#define SCREEN_VELIOUS              0x20    // the key for The Scars of Velious
#define SCREEN_LUCLIN               0x21    // the key for The Shadows of Luclin
                                            // 0x22, 0x23: not used
#define SCREEN_TRILOGY              0x24    // the key for the Trilogy
#define SCREEN_EXPANSION_KEY        0x25    // the key for any expansion
#define SCREEN_SESSION              0x26    // set when the program was started with only a session and a server; the DLL has no such screen
#define SCREEN_ADMIN_CHAT           0x27    // chat on the login server's own connection, from the ADMIN button
#define SCREEN_PIN_CHANGE           0x28    // the login screen for a new PIN
#define SCREEN_NEXT_CODE            0x29    // the login screen for the next code

#endif
