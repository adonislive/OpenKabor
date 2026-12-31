// COMPILE_FLAGS: /O2
// Comms: the zero-filled variables from 0x101e8938 to 0x1028cda0. The section names give them their addresses. "= 0" would put a variable elsewhere,
// unless data_seg names the same section too; then VC6 also keeps the variables in the order of the lines, which it does not do otherwise. Variables
// that share one 4-byte word need that order, so they have both. What the variables are for: the modules' headers.
#include "Comms.h"
#include "UI.h"
#include "Login.h"
#include "HostList.h"

#pragma bss_seg(".datz$101e8938")
PageEntry pageEntries[5][10];           // 0x101e8938 (our name): the five lists of SISAMSG_PAGES; nothing reads them
#pragma bss_seg(".datz$101eb1d8")
int provider;                           // 0x101eb1d8 (the Mac client's name): the fourth item of SISAMSG_LOGIN_OEM; nothing reads it
#pragma bss_seg(".datz$101eb1dc")
char tracertFirstText[20];              // 0x101eb1dc (our name): the first text of the tracert request; goes back with the answer
#pragma bss_seg(".datz$101eb40c")
int newRoomKind;                        // 0x101eb40c (our name): the kind of the chat room to create, a CHATROOM_ word
#pragma bss_seg(".datz$101eb410")
wchar_t g_0x101eb410[0x80];             // 0x101eb410: SisaOpenCommsDomain empties it; nothing reads it
#pragma bss_seg(".datz$101eb510")
wchar_t sisa_version_string[0x40];      // 0x101eb510 (the Mac client's name): the server's version
#pragma bss_seg(".datz$101eb590")
wchar_t sisaScratchBuffer[0x20000];     // 0x101eb590 (the Mac client's name): a text for the player, or one from a file for the server.
                                        // sisaScratchBuffer in the DLL's log text
#pragma bss_seg(".datz$1022b590")
wchar_t sisa_account_key[0x1a];         // 0x1022b590 (the Mac client's name): goes on to the game: "0" from the list of servers, empty after a login
#pragma bss_seg(".datz$1022b5c4")
wchar_t newRoomName[0x42];              // 0x1022b5c4 (our name): the name of the chat room to create; nothing reads it
#pragma bss_seg(".datz$1022b648")
wchar_t passwordRoomName[0x40];         // 0x1022b648 (our name): the private room that asks for its password
#pragma bss_seg(".datz$1022b6c8")
wchar_t passwordRoomCreator[0x14];      // 0x1022b6c8 (our name): who created that room
#pragma bss_seg(".datz$1022b6f0")
wchar_t passwordRoomText3[0x12];        // 0x1022b6f0 (our name): the third text of SISAMSG_ASK_ROOM_PASSWORD; nothing reads it
#pragma bss_seg(".datz$1022b714")
wchar_t sisa_current_handle[0x14];      // 0x1022b714 (the Mac client's name): the account's name
#pragma bss_seg(".datz$1022b73c")
wchar_t sisa_eqpassword[0x12];          // 0x1022b73c (the Mac client's name): the password for the game, from the server
#pragma bss_seg(".datz$1022b7a0")
wchar_t g_0x1022b7a0[0x12];             // 0x1022b7a0: the three login screens empty it; nothing reads it
#pragma bss_seg(".datz$1022b7c4")
wchar_t roomToEnter[0x840];             // 0x1022b7c4 (our name): the chat room to go to, the one entered last, or the first of a new list
#pragma bss_seg(".datz$1022c844")
char tracertText[128];                  // 0x1022c844 (our name): the third text of the tracert request; goes back with the answer
#pragma bss_seg(".datz$1022c8c4")
int g_0x1022c8c4;                       // 0x1022c8c4: 4 bytes no code uses; the variable after it stands at a multiple of 8
#pragma bss_seg(".datz$1022c8c8")
wchar_t currentRoom[0x40];              // 0x1022c8c8 (our name): the chat room we are in
#pragma bss_seg(".datz$1022c948")
rdp_t *sisa_rdp;                        // 0x1022c948 (the Mac client's name): the network library's object, which holds the connection
#pragma bss_seg(".datz$1022c96c")
wchar_t accountPassword[0x12];          // 0x1022c96c (our name): the account's password
#pragma bss_seg(".datz$1026cc38")
char tracertServer[128];                // 0x1026cc38 (our name): where tracert goes to; goes back with the answer
#pragma bss_seg(".datz$1028ccb8")
bool sisa_rdp_alive;                    // 0x1028ccb8 (the Mac client's name): the network is open
#pragma bss_seg(".datz$1028ccbc")
connection_t *sisa_server;              // 0x1028ccbc (the Mac client's name): the connection
#pragma bss_seg(".datz$1028ccc0")
bool sisa_logged_into_server;           // 0x1028ccc0 (the Mac client's name): the server knows us: tell it when closing
#pragma bss_seg(".datz$1028ccc4")
wchar_t sisa_address[0x50];             // 0x1028ccc4 (the Mac client's name): the server's address in use
#pragma bss_seg(".datz$1028cd64")
int sisa_port;                          // 0x1028cd64 (the Mac client's name): its port
#pragma bss_seg(".datz$1028cd68")
int delay;                              // 0x1028cd68 (the Mac client's name): how long to wait, from a refused SISAMSG_PLAY_GAME; read only where it is set
#pragma bss_seg(".datz$1028cd6c")
ChatList *chatRooms;                    // 0x1028cd6c (our name): the chat rooms
#pragma bss_seg(".datz$1028cd70")
ChatList *chatPeople;                   // 0x1028cd70 (our name): the people in the room
#pragma bss_seg(".datz$1028cd74")
int g_0x1028cd74;                       // 0x1028cd74: 4 bytes no code uses; the variable after it stands at a multiple of 8
#pragma bss_seg(".datz$1028cd78")
#pragma data_seg(".datz$1028cd78")
bool sisa_comms_open = 0;               // 0x1028cd78 (the Mac client's name): the network library is running
bool successful_login = 0;              // 0x1028cd79 (the Mac client's name): the last answer to a login let us in; nothing reads it
#pragma data_seg()
#pragma bss_seg(".datz$1028cd7c")
int pageEntryCounts[5];                 // 0x1028cd7c (our name): number of entries in each list of pageEntries
#pragma bss_seg(".datz$1028cd90")
int lastServer;                         // 0x1028cd90 (the Mac client's name): the number of the server that was played on last, 0 for none
#pragma bss_seg(".datz$1028cd94")
struct _PROCESS_INFORMATION *tracertProcessInfo; // 0x1028cd94 (our name): tracert's process, while it is started
#pragma bss_seg(".datz$1028cd98")
struct _STARTUPINFOA *tracertStartup;   // 0x1028cd98 (our name): how tracert is started; its output goes to tracert.txt
#pragma bss_seg(".datz$1028cd9c")
void *tracertHandle;                    // 0x1028cd9c (our name): the handle of tracert's process while it runs, else 0
#pragma bss_seg(".datz$1028cda0")
bool pollShown;                         // 0x1028cda0 (our name): a poll was shown: SisaServerMsgLoop shows no second one
#pragma bss_seg()
