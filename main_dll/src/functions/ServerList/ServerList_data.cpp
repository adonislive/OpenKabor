// COMPILE_FLAGS: /O2
// ServerList: the zero-filled variables from 0x101de208 to 0x101e85b0. The section names give them their addresses. "= 0" would put a variable
// elsewhere, unless data_seg names the same section too; then VC6 also keeps the variables in the order of the lines, which it does not do otherwise.
// Variables that share one 4-byte word need that order, so they have both. What the variables are for: the modules' headers.
#include "ServerList.h"
#include "Comms.h"

#pragma bss_seg(".datz$101de208")
UIScrollableList *serverPlayersList;    // 0x101de208 (our name): the list with the number of players, next to serverNameList
#pragma bss_seg(".datz$101de20c")
wchar_t chatServerAddress[0x80];        // 0x101de20c (our name): the chat server's address, from SISAMSG_LIST_EQSERVERS; empty: no CHAT button
#pragma bss_seg(".datz$101de30c")
wchar_t g_0x101de30c[0x80];             // 0x101de30c: a text from SISAMSG_LIST_EQSERVERS; nothing reads it
#pragma bss_seg(".datz$101de40c")
wchar_t expansionCountText[0x102];      // 0x101de40c (our name): "2 Expansions Enabled", for an account with more than one
#pragma bss_seg(".datz$101de610")
ServerInfo serverList[0x40];            // 0x101de610 (our name): the servers
#pragma bss_seg(".datz$101e6d10")
UIButton *serverMessageLine;            // 0x101e6d10 (our name): the line under the servers for messages
#pragma bss_seg(".datz$101e6d14")
UIScrollbar *serverScrollbar;           // 0x101e6d14 (our name): the scrollbar of the two lists
#pragma bss_seg(".datz$101e6d18")
UIScrollableList *serverNameList;       // 0x101e6d18 (our name): the list with the servers' names
#pragma bss_seg(".datz$101e6d1c")
wchar_t requestedServer[0x80];          // 0x101e6d1c (our name): the address of the server that the player wants to play on
#pragma bss_seg(".datz$101e6e1c")
UISurface *serverMessageBackground;     // 0x101e6e1c (our name): what was on the screen under serverMessageLine
#pragma bss_seg(".datz$101e6e20")
int accountExpansions;                  // 0x101e6e20 (our name): the account's expansions, EXPANSION_...
#pragma bss_seg(".datz$101e6e24")
int voteAnswerCount;                    // 0x101e6e24 (our name): number of answers to the vote in voteText, 0 when there is none
#pragma bss_seg(".datz$101e6e28")
wchar_t voteText[0xbb8];                // 0x101e6e28 (our name): the vote of SISAMSG_VOTE: the question on the first line, then one answer a line
#pragma bss_seg(".datz$101e8598")
#pragma data_seg(".datz$101e8598")
bool testServer = 0;                    // 0x101e8598 (our name): eqgame.exe's name has "test" in it: this is the test server's client
bool g_0x101e8599 = 0;                  // 0x101e8599: no code uses it
bool g_0x101e859a = 0;                  // 0x101e859a: no code uses it
bool serverListOpen = 0;                // 0x101e859b (our name): the screen with the servers is open; otherwise 0x10028b50 takes no list
#pragma data_seg()
#pragma bss_seg(".datz$101e859c")
#pragma data_seg(".datz$101e859c")
bool transferScreenOpen = 0;            // 0x101e859c (our name): the screen that moves characters is open; otherwise 0x100289a0 takes no list
bool preferredNoteShown = 0;            // 0x101e859d (our name): the text about preferred servers was shown
short serverCount = 0;                  // 0x101e859e (our name): number of servers
#pragma data_seg()
#pragma bss_seg(".datz$101e85a0")
int showPlayerCounts;                   // 0x101e85a0 (our name): the list shows numbers of players; otherwise only "up"
#pragma bss_seg(".datz$101e85a4")
bool redrawServers;                     // 0x101e85a4 (our name): the lists have to be drawn again
#pragma bss_seg(".datz$101e85a8")
int showAdminButton;                    // 0x101e85a8 (our name): the account gets the ADMIN button
#pragma bss_seg(".datz$101e85ac")
int expansionsKnown;                    // 0x101e85ac (our name): accountExpansions has come, so REGISTER EXPANSION can be shown
#pragma bss_seg(".datz$101e85b0")
wchar_t chosenServer[0x1ac];            // 0x101e85b0 (our name): the name of the server chosen in the list; kept in ss.opt
#pragma bss_seg()
