// ServerList.h -- the server list and its sorting (0x10026c40..0x10028d4c). The names are ours.
#ifndef SERVERLIST_H
#define SERVERLIST_H

#include "DelayedMessage.h"
#include "UI.h"
#include "Comms.h"
#include "Screens.h"
#include "LocalizedText.h"

// the bits of accountExpansions; our names
#define EXPANSION_KUNARK 0x02
#define EXPANSION_VELIOUS 0x04
#define EXPANSION_LUCLIN 0x08
#define EXPANSION_POP 0x10              // The Planes of Power

// the bits of ServerInfo.flags that the DLL reads; our names
#define SERVERFLAG_LAST_ONLY 0x02       // only for a player whose last server it was, or who has none yet
#define SERVERFLAG_FIRST 0x08           // stands before the others

struct ServerInfo {                     // 0x21c bytes
    wchar_t name[0x80];                 // +0x000
    wchar_t address[0x80];              // +0x100: what findServerByAddress looks for
    int players;                        // +0x200: number of players; -1 down, -2 locked. 0x10027250 changes it while it sorts
    int number;                         // +0x204: place in the server's own order
    int preferred;                      // +0x208: a server for new players, shown in green
    int field_20c;                      // +0x20c: nothing in the DLL reads or writes it
    int field_210;                      // +0x210: the same
    int flags;                          // +0x214: SERVERFLAG_...
    int id;                             // +0x218: the server's number, as in lastServer; a character transfer is asked for with it
};

struct ServerOptions {                  // ss.opt, 0x214 bytes
    int sort;                           // +0x00
    wchar_t chosenServer[0x108];        // +0x04: the name of the chosen server
};

// how the servers are sorted; the names are ours
#define SERVERSORT_NAME 0
#define SERVERSORT_PLAYERS 1                 // the fewest players first
extern short serverSort;                     // 0x100589cc: how the servers are sorted, a SERVERSORT_ word; kept in ss.opt
extern wchar_t kunarkStoreText[];            // 0x100589d0: an offer to buy The Ruins of Kunark in an online store; nothing shows it
extern wchar_t exeName[];                    // 0x1007fd28: the file name of eqgame.exe, which hands it over; with "test" in it: the test server
extern UIScrollableList *serverPlayersList;  // 0x101de208: the list with the number of players, next to serverNameList
extern wchar_t chatServerAddress[];          // 0x101de20c: the chat server's address, from SISAMSG_LIST_EQSERVERS; empty: no CHAT button
extern wchar_t g_0x101de30c[];               // a text from SISAMSG_LIST_EQSERVERS, in front of accountExpansions; nothing reads it
extern wchar_t expansionCountText[];         // 0x101de40c: "2 Expansions Enabled", for an account with more than one
extern ServerInfo serverList[0x40];          // 0x101de610: the servers
extern UIButton *serverMessageLine;          // 0x101e6d10: the line under the servers for messages
extern UIScrollbar *serverScrollbar;         // 0x101e6d14: the scrollbar of the two lists
extern UIScrollableList *serverNameList;     // 0x101e6d18: the list with the servers' names
extern UISurface *serverMessageBackground;   // 0x101e6e1c: what was on the screen under serverMessageLine
extern int accountExpansions;                // 0x101e6e20: the account's expansions, EXPANSION_...
extern bool testServer;                      // 0x101e8598: eqgame.exe's name has "test" in it: this is the test server's client
extern bool serverListOpen;                  // 0x101e859b: the screen with the servers is open; otherwise 0x10028b50 takes no list
extern bool transferScreenOpen;              // 0x101e859c: the screen that moves characters is open; otherwise 0x100289a0 takes no list
extern bool preferredNoteShown;              // 0x101e859d: the text about preferred servers was shown
extern short serverCount;                    // 0x101e859e: number of servers
extern int showPlayerCounts;                 // 0x101e85a0: the list shows numbers of players; otherwise only "up"
extern bool redrawServers;                   // 0x101e85a4: the lists have to be drawn again
extern int showAdminButton;                  // 0x101e85a8: the account gets the ADMIN button
extern int expansionsKnown;                  // 0x101e85ac: accountExpansions has come, so REGISTER EXPANSION can be shown
extern short returnScreen;                   // 0x1005877e: the screen that help, news, vote and the expansions go back to, SCREEN_...
extern int voteAnswer;                       // 0x100589c8: the answer to the vote in voteText, counted from 0; -1 none
extern wchar_t requestedServer[];            // 0x101e6d1c: the address of the server that the player wants to play on
extern wchar_t chosenServer[];               // 0x101e85b0: the name of the server chosen in the list; kept in ss.opt

void __cdecl clearServerMessage();
void __cdecl showExpansionStatus();
void __cdecl showServerMessage(const wchar_t *text, bool connecting);
ServerInfo * __cdecl findServerByAddress(const wchar_t *address);
void __cdecl updateServerLists();
void __cdecl sortServersByName();
void __cdecl sortServersByPlayers();
void __cdecl sortServers();
void __cdecl saveLoadServerOptions(bool save);
int __cdecl getExpansionFlags(int flags);
int __cdecl getExpansionColor(int flags);
const wchar_t * __cdecl getExpansionText(int flags);
int __cdecl getExpansionScreen(int flags);
const wchar_t * __cdecl getExpansionButtonText(int flags);
short __cdecl displayServerSelectionScreen();
short __cdecl displayCharacterTransferScreen();
void __cdecl processTransferServerList(void *message);
void __cdecl processGameServerList(void *message);

// outside this module
int __cdecl showLegendsOnlyDialog();
bool __cdecl attemptLogin(const wchar_t *name, const wchar_t *password);
int __cdecl countExpansions(int *count, int total);
void __cdecl requestPlans();
void __cdecl requestGameServerList(int count);
void __cdecl requestTransferServerList(int count);

#endif
