// SisaMsg.h -- the messages to and from the login and chat servers.
// Only #defines: a few declarations more here change 0x1001fc80 and 0x10022d70.
#ifndef SISAMSG_H
#define SISAMSG_H

// The number in front of what is sent to a server (pack_begin, sendNetworkCommand) and of what comes from it. The Mac client
// has ten of these names in its texts; the others are ours, in the same style, from the code that sends or reads the message.
#define SISAMSG_LOGIN                    0x01    // sent: name, password, server, whether without the login screen, language
#define SISAMSG_ERROR                    0x02    // got: a text to show; the server refuses or failed
#define SISAMSG_LOGIN_ACCEPTED           0x04    // got: station id, password for the game, last server
#define SISAMSG_CLOSE                    0x05    // sent before the connection is closed
#define SISAMSG_LIST_ROOMS               0x06    // sent when the chat begins; got: the chat rooms, and we go to the first
#define SISAMSG_ENTER_ROOM               0x07    // sent: 1 after SISAMSG_LIST_ROOMS, else 0, and the room to go to; got: people who came into ours
#define SISAMSG_LEAVE_ROOM               0x08    // sent: the room we leave; got: people who left ours
#define SISAMSG_CHAT                     0x09    // sent and got: a line of the chat, with its language
#define SISAMSG_PRIVATE_CHAT             0x0a    // got: a line for us only, and who sent it
#define SISAMSG_SYSTEM_TEXT              0x0b    // got: a line of the server's in the chat
#define SISAMSG_CREATE_ROOM              0x0c    // sent: name, password, kind and a 0; got: whether it worked, and the room
#define SISAMSG_ROOM_ADDED               0x0d    // got: a new chat room
#define SISAMSG_ROOM_REMOVED             0x0e    // got: a chat room that is gone
#define SISAMSG_COMMAND_FAILED           0x0f    // got: the chat shows SISATEXT_CMD_FAILED
#define SISAMSG_ROOM_ENTERED             0x10    // got: the room we are in now and its people
#define SISAMSG_DRAW_ROOMS               0x11    // got: nothing is read from it; the rooms and the people are drawn again
#define SISAMSG_QUIT                     0x12    // got: the program ends
#define SISAMSG_NEW_ACCOUNT              0x1a    // sent for the name "new"
#define SISAMSG_REGISTER                 0x1b    // (the Mac client's name) got: this server registers accounts; prices and plans
#define SISAMSG_REGISTRATION_REFUSED     0x1c    // got: a text to show
#define SISAMSG_REGISTRATION_DONE        0x1d    // got: the registration is saved
#define SISAMSG_DRAW_PEOPLE              0x22    // got: nothing is read from it; the people are drawn again
#define SISAMSG_SEND_REGISTRATION        0x23    // sent: what was typed in the registration forms
#define SISAMSG_CHAT_WELCOME             0x24    // sent when the chat begins; got: a line of the server's in the chat
#define SISAMSG_SYSTEM_INFO              0x27    // got: a question about this computer; sent: the answer
#define SISAMSG_PERSON_RENAMED           0x28    // got: the old and the new name of a person in the room
#define SISAMSG_ROOM_CHANGED             0x2b    // got: a room's name and its kind
#define SISAMSG_ASK_ROOM_PASSWORD        0x2c    // got: the room wants a password; its name and its creator
#define SISAMSG_ROOM_PASSWORD            0x2d    // sent: the room and the password
#define SISAMSG_OPEN_CREATE_ROOM         0x30    // got: open the dialog that creates a room
#define SISAMSG_SEND_BILLING             0x31    // sent: what was typed in the billing form
#define SISAMSG_BILLING_REFUSED          0x32    // got: a text to show
#define SISAMSG_BILLING_DONE             0x33    // got: the billing is saved
#define SISAMSG_COUPON                   0x34    // sent: the number of a game card
#define SISAMSG_COUPON_REFUSED           0x35    // got: a text to show
#define SISAMSG_COUPON_VALUE             0x36    // got: the card's number and what it is worth
#define SISAMSG_END_BILLING              0x37    // sent: end the subscription; got: a text to show
#define SISAMSG_REQUEST_HISTORY          0x38    // sent: which lines of the account's history
#define SISAMSG_HISTORY                  0x39    // got: these lines
#define SISAMSG_REQUEST_REPORT_REGISTER  0x40    // sent: asks for the registration, see 0x41
#define SISAMSG_REPORT_REGISTER          0x41    // (the Mac client's name) got: the registration as it is saved
#define SISAMSG_LOGIN_EXPIRED            0x42    // (the Mac client's name) got: the subscription is over
#define SISAMSG_LOGIN_CANCELED           0x43    // (the Mac client's name) got: the subscription was ended
#define SISAMSG_REQUEST_REGISTER         0x44    // sent: asks for the server that registers, see 0x1b
#define SISAMSG_CHANGE_PASSWORD          0x45    // sent: the old and the new password; got: a text to show
#define SISAMSG_LIST_EQSERVERS           0x46    // (the Mac client's name) sent: asks for the servers; got: the list
#define SISAMSG_PLAY_GAME                0x47    // sent: the server to play on; got: go, with the password for the game, or a text and how long to wait
#define SISAMSG_PLAYER_IN_GAME           0x48    // sent: is this account in the game on that server?
#define SISAMSG_PLAYER_ON_SERVER         0x49    // got: the server that the account is still on
#define SISAMSG_PLAYER_NOT_IN_GAME       0x4a    // got: it isn't, go on
#define SISAMSG_DRAW_SERVERS             0x4b    // got: nothing is read from it; the servers are drawn again
#define SISAMSG_REQUEST_FILE             0x4c    // got: who asks for the end of which file, and how much of it
#define SISAMSG_SEND_FILE                0x4d    // sent: this part of the file
#define SISAMSG_UPDATE_ROOMS             0x4e    // got: the chat rooms, without going to one
#define SISAMSG_SERVER_DOWN              0x50    // got: the server can't be played on, SISATEXT_WORLD_DOWN
#define SISAMSG_OPTION_LOGIN             0x51    // (the Mac client's name) sent for SISAMSG_LOGIN by the account screens; got: station id, password, state
#define SISAMSG_BANNER                   0x52    // (the Mac client's name) sent: asks for the banner; got: its texts
#define SISAMSG_END_CHAT                 0x53    // got: the chat goes to the first menu
#define SISAMSG_LIST_GUILDS              0x55    // sent: asks for the guilds; got: the list
#define SISAMSG_SAVE_GUILD               0x56    // sent: the guild form; got: it is saved
#define SISAMSG_GUILD                    0x57    // sent: which guild; got: its form
#define SISAMSG_OPEN_CREATE_GUILD        0x58    // got: open the dialog that creates a guild's room
#define SISAMSG_CONNECT                  0x59    // sent after connecting (the DLL's log text is "Send CONNECT"); got: the server's version
#define SISAMSG_VOTE                     0x60    // got: a question and its answers; sent: the answer's number
#define SISAMSG_TRACERT                  0x61    // got: run tracert to this server; sent: it has started, or an error
#define SISAMSG_TOGGLE_CHAT_LOG          0x62    // got: write the chat to chat.txt, or stop it
#define SISAMSG_PAGES                    0x63    // got: five lists of numbers and texts; nothing reads them
#define SISAMSG_KUNARK_ENABLED           0x66    // got: the account has Kunark now; sent: a key for it
#define SISAMSG_JOURNAL                  0x69    // got: a line for journal.txt
#define SISAMSG_TRACERT_RESULT           0x6a    // sent: what tracert wrote
#define SISAMSG_TIME_STAMP               0x6b    // got: show the time in the chat
#define SISAMSG_VELIOUS_ENABLED          0x6c    // got: the account has Velious now; sent: a key for it
#define SISAMSG_EXPANSION_KEY            0x6d    // sent: the key of an expansion; got: it is accepted
#define SISAMSG_NEXT_CODE                0x6e    // got: asks for the next code; sent: the code
#define SISAMSG_CHANGE_PIN               0x6f    // got: asks for a new PIN; sent: the PIN
#define SISAMSG_NEXT_CODE_ANSWER         0x70    // got: a text to show; the DLL does the same for 0x70 and 0x71
#define SISAMSG_NEXT_CODE_ANSWER2        0x71    // got: a text to show
#define SISAMSG_PIN_ANSWER               0x72    // got: a text to show; the DLL does the same for 0x72 and 0x73
#define SISAMSG_PIN_ANSWER2              0x73    // got: a text to show
#define SISAMSG_OPEN_CHAT_LOG            0x74    // got: write the chat to chat.txt
#define SISAMSG_LANGUAGE                 0x75    // got: change the language and go to the first menu
#define SISAMSG_END_CHAT_TEXT            0x76    // got: a text to show; the chat goes to the list of servers
#define SISAMSG_LOGIN_TEXT               0x77    // got: a text to show
#define SISAMSG_ROOM_ORDER               0x78    // got: how a room's people are sorted: 0 by name, 1 by number
#define SISAMSG_LUCLIN_ENABLED           0x79    // got: the account has Luclin now; sent: a key for it
#define SISAMSG_SEND_COUPON_BILLING      0x7a    // sent: the billing form with a game card, after 0x36
#define SISAMSG_TRILOGY_ENABLED          0x7b    // got: the account has the Trilogy now
#define SISAMSG_POLL                     0x7c    // (the Mac client's name) got: a page of questions; sent: the choice
#define SISAMSG_PASSWORD_MATCHED         0x7d    // sent when END BILLING's password was right; the server answers with SISAMSG_POLL
#define SISAMSG_LONG_SYSTEM_TEXT         0x7e    // got: as 0x0b, but the text may be compressed
#define SISAMSG_LOGIN_OEM                0x7f    // (the Mac client's name) got: as 0x04, with a provider and a text to show
#define SISAMSG_LOGIN_EXPIRED_TEXT       0x80    // got: as 0x42, with the server's text
#define SISAMSG_TRANSFER                 0x81    // got: as 0x04, but the characters can move to another server; sent: from and to
#define SISAMSG_LIST_TRANSFER_SERVERS    0x82    // sent: asks for the servers to move to; got: the list
#define SISAMSG_TRANSFER_ANSWER          0x83    // got: a text to show; the DLL does the same for 0x83 and 0x84
#define SISAMSG_TRANSFER_ANSWER2         0x84    // got: a text to show
#define SISAMSG_REGISTRATION_DONE_TEXT   0x85    // got: as 0x1d, with two texts to show
#define SISAMSG_SYSTEM_INFO2             0x86    // got and sent: as 0x27
#define SISAMSG_MACRO                    0x87    // got: a text for the dialog that chooses a macro
#define SISAMSG_REQUEST_PREMIUM_INFO     0x88    // (the Mac client's name) sent: asks for the account's standing for Legends; got: the standing
#define SISAMSG_ABOUT_PREMIUM            0x89    // got: this server is only for Legends
#define SISAMSG_PREMIUM_DISCOUNT         0x8a    // sent: asks for the discount for Legends; got: a text: the discount in cents, the day the billing starts
#define SISAMSG_PREMIUM_CANCELLED        0x8b    // got: the Legends account is ended
#define SISAMSG_POP_ENABLED              0x8c    // got: the account has The Planes of Power now; sent: a key for it
#define SISAMSG_KEY_N_OR_O               0x8d    // sent: an expansion key that begins with N or O; nothing says which expansion that is
#define SISA_CONNECTION_LOST             0x10000003    // no message: the connection is gone or a message empty; SisaServerMsgLoop returns SISAMSG_ERROR for it

#endif
