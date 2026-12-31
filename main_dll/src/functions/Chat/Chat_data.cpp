// COMPILE_FLAGS: /O2
// Chat: the zero-filled variables from 0x1005e7d8 to 0x100633e0. The section names give them their addresses. "= 0" would put a variable elsewhere,
// unless data_seg names the same section too; then VC6 also keeps the variables in the order of the lines, which it does not do otherwise. Variables
// that share one 4-byte word need that order, so they have both. What the variables are for: the modules' headers.
#include "Chat.h"
#include "UI.h"

#pragma bss_seg(".datz$1005e7d8")
UIScrollbar *roomScrollbar;             // 0x1005e7d8 (our name): the scrollbar of roomList
#pragma bss_seg(".datz$1005e7dc")
short sortPlaces[100];                  // 0x1005e7dc (our name): for sorting the people: their places in chatPeople
#pragma bss_seg(".datz$1005e8a4")
wchar_t sortNames[100][0x40];           // 0x1005e8a4 (our name): for sorting the people: their names
#pragma bss_seg(".datz$10061aa4")
wchar_t roomPassword[0x12];             // 0x10061aa4 (our name): the password of a private chat room
#pragma bss_seg(".datz$10061ac8")
wchar_t replyNames[10][0x14];           // 0x10061ac8 (our name): who sent us private messages, the last ten
#pragma bss_seg(".datz$10061c58")
UIScrollbar *chatTextScrollbar;         // 0x10061c58 (our name): the scrollbar of chatTextBox
#pragma bss_seg(".datz$10061c5c")
wchar_t typedLines[10][0xfe];           // 0x10061c5c (our name): the lines typed, the last ten
#pragma bss_seg(".datz$10063034")
UIScrollbar *peopleScrollbar;           // 0x10063034 (our name): the scrollbar of peopleList
#pragma bss_seg(".datz$10063038")
wchar_t replyLine[0xfe];                // 0x10063038 (our name): a #reply line while its name is put in
#pragma bss_seg(".datz$10063234")
UITextBox *chatTextBox;                 // 0x10063234 (our name): the chat's text
#pragma bss_seg(".datz$10063238")
UIScrollableList *peopleList;           // 0x10063238 (our name): the people in the room, on the screen
#pragma bss_seg(".datz$1006323c")
UIScrollableList *roomList;             // 0x1006323c (our name): the chat rooms, on the screen
#pragma bss_seg(".datz$10063240")
int sortNumbers[100];                   // 0x10063240 (our name): for sorting the people: their numbers
#pragma bss_seg(".datz$100633d0")
#pragma data_seg(".datz$100633d0")
short typedLineCount = 0;               // 0x100633d0 (our name): number of lines in typedLines
short shownTypedLine = 0;               // 0x100633d2 (our name): the place in typedLines of the line that Up and Down show
#pragma data_seg()
// 0x100633d4, 0x100633d6: defined in 0x1001adb0_addReplyName.cpp, which only matches with replyNameCount in its own file
#pragma bss_seg(".datz$100633d8")
FILE *chatLogFile;                      // 0x100633d8 (our name): chat.txt, while the chat is written to it
#pragma bss_seg(".datz$100633dc")
FILE *journalFile;                      // 0x100633dc (our name): journal.txt, while a line is written to it
#pragma bss_seg(".datz$100633e0")
bool onChatServer;                      // 0x100633e0 (our name): the connection is the chat server's
#pragma bss_seg()
