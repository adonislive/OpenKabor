// Comms.h -- talking to the login and chat servers (0x1002c930..0x1002f574). SisaOpenComms, SisaOpenCommsDomain, SisaTransparentLogin and
// sisaScratchBuffer stand in the DLL's log texts. The other names that begin with Sisa or sisa_, and GetLanguageFromNumber, eq_server_selected,
// successful_login, delay, lastServer and provider are the Mac client's; the other functions' names are ours.
#ifndef COMMS_H
#define COMMS_H

#include "AccountRegistration.h"
#include "PremiumInfo.h"
#include "Messages.h"
#include "Utf8.h"
#include "SisaMsg.h"
#include "libdes.h"

class ChatList;
class HostList;
class ConfigFile;

struct rdp_t;
struct connection_t;
struct msg_arrival_t;

extern bool sisa_rdp_alive;                              // 0x1028ccb8: the network is open
extern connection_t *sisa_server;                        // 0x1028ccbc: the connection
extern bool sisa_logged_into_server;                     // 0x1028ccc0: the server knows us: tell it when closing
extern bool sisa_comms_open;                             // 0x1028cd78: the network library is running
extern bool successful_login;                            // 0x1028cd79: the last answer to a login let us in; nothing reads it
extern struct _PROCESS_INFORMATION *tracertProcessInfo;  // 0x1028cd94: tracert's process, while it is started
extern struct _STARTUPINFOA *tracertStartup;             // 0x1028cd98: how tracert is started; its output goes to tracert.txt
extern void *tracertHandle;                              // 0x1028cd9c: the handle of tracert's process while it runs, else 0
extern char tracertFirstText[20];                        // 0x101eb1dc: the first text of the tracert request; goes back with the answer
extern char tracertText[128];                            // 0x1022c844: the third text of the tracert request; goes back with the answer
extern char tracertServer[128];                          // 0x1026cc38: where tracert goes to; goes back with the answer
extern int provider;                                     // 0x101eb1d8: the fourth item of SISAMSG_LOGIN_OEM; nothing reads it
// Values of accountState; the names are ours. 2 and 3 open the billing screens too, and nothing in the DLL tells them apart. Any other value shows
// accountStateText in their place; with -1 CHANGE ACCOUNT, END BILLING and the account's history close at once
#define ACCOUNTSTATE_SUBSCRIBED 1                    // the only one with which END BILLING ends the subscription
#define ACCOUNTSTATE_NO_FREE_MONTH 5                 // the billing form leaves out the free month that a new user gets
extern int accountState;                             // 0x1005e294: the server's number for the account's state; ACCOUNTSTATE_ words for two of them.
                                                     // Perhaps the Mac client's billing_mode
struct PageEntry {                                   // 0xd0 bytes
    int field_00;                                    // +0x00: nothing reads the three fields, so their meaning isn't known
    int field_04;                                    // +0x04
    char text[200];                                  // +0x08
};
extern PageEntry pageEntries[5][10];                 // 0x101e8938: the five lists of SISAMSG_PAGES; nothing reads them
extern int pageEntryCounts[5];                       // 0x1028cd7c: number of entries in each list of pageEntries
extern int voteAnswerCount;                          // 0x101e6e24: number of answers to the vote in voteText, 0 when there is none
extern wchar_t voteText[];                           // 0x101e6e28: the vote of SISAMSG_VOTE: the question on the first line, then one answer a line
extern int delay;                                    // 0x1028cd68: how long to wait, from a refused SISAMSG_PLAY_GAME; read only where it is set
extern bool pollShown;                               // 0x1028cda0: a poll was shown: SisaServerMsgLoop shows no second one
extern wchar_t passwordRoomCreator[];                // 0x1022b6c8: who created the room passwordRoomName
extern wchar_t passwordRoomText3[];                  // 0x1022b6f0: the third text of SISAMSG_ASK_ROOM_PASSWORD; nothing reads it
extern wchar_t accountStateText[];                   // 0x1005e2bc: the server's text about the account's state
extern wchar_t sisa_station_id[];                    // 0x1007fb28: the station id, from the answer to the login; goes on to the game
extern wchar_t sisa_account_key[];                   // 0x1022b590: goes on to the game: "0" from the list of servers, empty after a login
extern rdp_t *sisa_rdp;                              // 0x1022c948: the network library's object, which holds the connection
extern int lastServer;                               // 0x1028cd90: the number of the server that was played on last, 0 for none
extern ChatList *chatRooms;                          // 0x1028cd6c: the chat rooms
extern ChatList *chatPeople;                         // 0x1028cd70: the people in the room
extern wchar_t g_0x101eb410[];                       // 0x101eb410: SisaOpenCommsDomain empties it; nothing reads it
extern wchar_t sisa_version_string[];                // 0x101eb510: the server's version
extern wchar_t sisaScratchBuffer[0x20000];           // 0x101eb590: a text for the player, or one from a file for the server
extern wchar_t passwordRoomName[];                   // 0x1022b648: the private room that asks for its password
extern wchar_t sisa_current_handle[];                // 0x1022b714: the account's name
extern wchar_t roomToEnter[];                        // 0x1022b7c4: the chat room to go to, the one entered last, or the first of a new list
extern wchar_t currentRoom[];                        // 0x1022c8c8: the chat room we are in
extern wchar_t accountPassword[];                    // 0x1022c96c: the account's password
extern short screenAfterLogin;                       // 0x1005877c: the screen to go to after signing in, SCREEN_...
#include "LocalizedText.h"
// A chat room's kind, as newRoomKind has it and as the server sends it for ChatList's kinds. It is likely that both use the same numbers, but nothing
// in the DLL shows it. The names are ours
#define CHATROOM_OPEN 0
#define CHATROOM_PRIVATE 1                           // with a password; in the list in red
#define CHATROOM_GUILD 2                             // in gray
extern int newRoomKind;                              // 0x101eb40c: the kind of the chat room to create, a CHATROOM_ word
extern wchar_t eq_server_selected[];                 // 0x1007fc28: the address of the server to play on
extern wchar_t newRoomName[];                        // 0x1022b5c4: the name of the chat room to create; nothing reads it
extern wchar_t sisa_eqpassword[];                    // 0x1022b73c: the password for the game, from the server

bool __cdecl SisaOpenCommsDomain(const wchar_t *address);
bool __cdecl SisaOpenComms(const wchar_t *kind);
void __cdecl sendNetworkCommand(int command);
void __cdecl sendPackedMessage();
bool __cdecl hasActiveConnection();
msg_arrival_t * __cdecl receiveMessage(rdp_t *rdp, unsigned int timeout);
void __cdecl closeNetworkConnection();
bool __cdecl SisaServerConnect(const wchar_t *address, int port, int *error);
void __cdecl closeNetworkLibrary();
bool __cdecl SisaConnectToServer(wchar_t *warning);
void __cdecl SisaSendLoginRequest(const wchar_t *name, const wchar_t *password, const wchar_t *server, int transparent);
void __cdecl sendNextCodeToServer(const wchar_t *code);
void __cdecl sendNewPINToServer(const wchar_t *pin);
bool __cdecl SisaTransparentLogin(const wchar_t *name, const wchar_t *password, const wchar_t *server);
bool __cdecl attemptLoginWithCredentials(const wchar_t *name, const wchar_t *password, const wchar_t *server);
bool __cdecl attemptLoginWithSession(const char *session);
void __cdecl enterChatRoom(int index);
bool __cdecl sendRoomPassword(const wchar_t *password);
int __cdecl SisaLoginMsgLoop();
int __cdecl SisaServerMsgLoop();
void __cdecl SisaChatText(wchar_t *text, int language, unsigned short kind);
#define CHATTEXT_NOTE 4                              // blue: the time, a line for the journal
#define CHATTEXT_SYSTEM 5                            // brown: from the server or from this DLL
#define CHATTEXT_PRIVATE 6                           // red name: a private message
#define CHATTEXT_ROOM 8                              // blue name: somebody in the room; green when there is no name in front of the colon
int __cdecl GetLanguageFromNumber(int index);
void __cdecl sendChatMessage(const wchar_t *text);
void __cdecl initializeChatSystem();
void __cdecl cleanupChatSystem();
void __cdecl handleTracertCompletion(int exitCode, const char *server, const char *firstText);
int __cdecl processChatNetworkMessages();
void __cdecl freeMemoryIfNotNull(void *memory);
wchar_t * __cdecl loadTextFileAsWideString(const char *name);
void __cdecl sendNewRoomRequest(const wchar_t *name, const wchar_t *password);
void __cdecl sendPasswordChangeToServer(const wchar_t *oldPassword, const wchar_t *newPassword);
void __cdecl SisaRequestPlayGame();
void __cdecl SisaIsPlayerInGame();
void __cdecl resetNewRoomKind();
bool __cdecl clearIfOnlySpaces(char *text);
bool __cdecl clearIfOnlySpaces(wchar_t *text);
void __cdecl sendRequestedFile(void *message);
void __cdecl executeTracertCommand(void *message);
void __cdecl requestCharacterTransfer(int server);

// rdplib: the names and types of eqgame's rdplib.h
void __cdecl fast_malloc_init(unsigned int bytes) throw();
void __cdecl fast_malloc_destroy(void) throw();
void __cdecl fast_free(void* ptr) throw();
unsigned int __cdecl rdp_create(rdp_t** out_rdp, unsigned short port, unsigned int connections, unsigned int socket_flags) throw();
void __cdecl rdp_destroy(rdp_t* rdp, int waitForExit) throw();
unsigned int __cdecl rdp_connect(rdp_t* rdp, connection_t** connection_out, char* host, unsigned int port, unsigned int flags) throw();
msg_arrival_t* __cdecl rdp_receive(rdp_t* rdp, unsigned int timeout_ms) throw();
unsigned int __cdecl connection_send(connection_t* c, const char* data, unsigned int len, unsigned int stream, unsigned int reliable) throw();
unsigned int __cdecl connection_close(connection_t* c, unsigned int timeout_ms, unsigned int* status, struct uevent_t* event) throw();
unsigned int __cdecl connection_connected(connection_t* c) throw();
char* __cdecl msg_arrival_get_data(const msg_arrival_t* msg) throw();
connection_t* __cdecl msg_arrival_get_sender(const msg_arrival_t* msg) throw();

// other modules
struct UIEvent;
void __cdecl banner_read(void *message);
bool __cdecl showTextDialog(const wchar_t *text, int unused);
bool __cdecl showPollDialog(void *message);
UIEvent * __cdecl event_get();
void __cdecl showChatMessage(wchar_t *text, int language, unsigned short kind);
void __cdecl processGuildForm(void *message);
void __cdecl processGuildList(void *message);
void __cdecl processTransferServerList(void *message);
void __cdecl processGameServerList(void *message);
void __cdecl collectAndSendSystemInfo(void *message, int kind);
bool __cdecl beginRegistration();
void __cdecl logMessage(const char *format, ...);

#endif
