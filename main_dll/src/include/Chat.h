// Chat.h -- the chat screen (0x1001a940..0x1001c6b3). The names of the functions are ours.
#ifndef CHAT_H
#define CHAT_H

#include <ctype.h>
#include <stdio.h>
#include <time.h>
#include "PremiumInfo.h"
#include "Text.h"
#include "Image.h"
#include "Comms.h"
#include "ChatList.h"
#include "DelayedMessage.h"
#include "ConfigFile.h"

extern FILE *chatLogFile;               // 0x100633d8: chat.txt, while the chat is written to it
extern FILE *journalFile;               // 0x100633dc: journal.txt, while a line is written to it
extern bool onChatServer;               // 0x100633e0: the connection is the chat server's

// answering a private message
extern wchar_t replyNames[10][0x14];    // 0x10061ac8: who sent us private messages, the last ten
extern short replyNameCount;            // 0x100633d4: number of names in replyNames
extern short lastReplyName;             // 0x100633d6: the place of the last name in replyNames
extern short shownReplyName;            // 0x10057fc8: the place in replyNames of the name that Tab shows next, -1: the last one again

// typing a line
extern wchar_t typedLines[10][0xfe];    // 0x10061c5c: the lines typed, the last ten
extern short typedLineCount;            // 0x100633d0: number of lines in typedLines
extern short shownTypedLine;            // 0x100633d2: the place in typedLines of the line that Up and Down show
extern wchar_t replyLine[0xfe];         // 0x10063038: a #reply line while its name is put in

// sorting the list of people
extern wchar_t sortNames[100][0x40];    // 0x1005e8a4: their names
extern int sortNumbers[100];            // 0x10063240: their numbers
extern short sortPlaces[100];           // 0x1005e7dc: their places in chatPeople

extern UITextBox *chatTextBox;          // 0x10063234: the chat's text
extern UIScrollbar *chatTextScrollbar;  // 0x10061c58: the scrollbar of chatTextBox
extern UIScrollableList *roomList;      // 0x1006323c: the chat rooms, on the screen
extern UIScrollbar *roomScrollbar;      // 0x1005e7d8: the scrollbar of roomList
extern UIScrollableList *peopleList;    // 0x10063238: the people in the room, on the screen
extern UIScrollbar *peopleScrollbar;    // 0x10063034: the scrollbar of peopleList
extern bool scrollToCurrentRoom;        // 0x10057fca: the list of rooms has to show the room we are in

// texts, read from a file
#include "LocalizedText.h"

int __cdecl askToBuyLegends();
void __cdecl openChatLogFile();
void __cdecl toggleChatLogFile();
void __cdecl writeChatMessageToFile(const wchar_t *text);
void __cdecl writeJournalLine(wchar_t *text);
void __cdecl showTimeInChat();
void __cdecl clearTypedLines();
void __cdecl addReplyName(const wchar_t *name);
wchar_t * __cdecl getLastReplyName();
wchar_t * __cdecl getNextReplyName();
void __cdecl updateRoomList();
void __cdecl sortPeopleByName(short count);
void __cdecl sortPeopleByNumber(short count);
void __cdecl sortPeople(short count, int method);
void __cdecl updatePeopleList();
short __cdecl handleChatServerMessages();
void __cdecl addTypedLine(const wchar_t *text);
void __cdecl clearReplyNames();
void __cdecl normalizeSpaces(wchar_t *text);
void __cdecl lowerCaseIfShouting(wchar_t *text);
void __cdecl processReplyCommand(wchar_t *text);
void __cdecl processVersionCommand(const wchar_t *text);
bool __cdecl enterChatServer(short *next);
void __cdecl leaveChatServer(short *next);
short __cdecl displayChatScreen(bool chatServer);

// outside this module
void __cdecl showWaitScreen(const wchar_t *text);

#endif
