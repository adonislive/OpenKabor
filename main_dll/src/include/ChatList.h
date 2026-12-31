// ChatList.h -- the chat's two lists, the rooms and the people in ours (0x100317c0..0x10031b17). The names are ours.
#ifndef CHATLIST_H
#define CHATLIST_H

#include <stddef.h>

// for setValue
#define CHATLIST_KINDS 0
#define CHATLIST_FLAGS 1
#define CHATLIST_NUMBERS 2

// The bits of a person's flags. The names are ours and say only what updatePeopleList does with them: the server sends them, and nothing in the
// DLL says who these people are. Without any of the four colors a person is black
#define CHATPERSON_RED 1
#define CHATPERSON_BLUE 4
#define CHATPERSON_HIDDEN 8             // leaves out a red one, and a blue one that isn't dimmed; no effect on the others
#define CHATPERSON_DIMMED 0x10          // pale red with CHATPERSON_RED, else gray
#define CHATPERSON_WHITE 0x20           // only without the other three colors
class ChatList {                        // 0x68b8 bytes
public:
    ChatList();
    ~ChatList() { count = 0; }
    void clearChatData();
    unsigned short addChatEntry(const wchar_t *name, const wchar_t *color, int kind, int flag, int number);
    void updateChatEntry(short index, const wchar_t *name, const wchar_t *color, int kind, int flag, int number);
    void updateChatEntry(short index, const wchar_t *name, const wchar_t *color, int kind);
    void removeChatEntry(short index);
    short findChatEntryIndex(const wchar_t *name);
    void setValue(int which, short index, int value)    // always called with a constant, so only one write is left of it
    {
        switch (which) {
        case CHATLIST_KINDS:
            kinds[index] = value;
            break;
        case CHATLIST_FLAGS:
            flags[index] = value;
            break;
        case CHATLIST_NUMBERS:
            numbers[index] = value;
            break;
        }
    }

    wchar_t names[100][64];             // +0x0000
    wchar_t colors[100][64];            // +0x3200: a room's color code, such as <o>; empty for a person
    int kinds[100];                     // +0x6400: a room's kind, a CHATROOM_ word (Comms.h); 0 for a person
    int flags[100];                     // +0x6590: a person's CHATPERSON_ bits; for a room how
                                        // its people are sorted: 0 by name, 1 by number
    int numbers[100];                   // +0x6720: a person's number, for sorting; 0 for a room
    unsigned short count;               // +0x68b0
    short selected;                     // +0x68b2: the place of the room we are in, -1 none; nothing reads it
    bool changed;                       // +0x68b4: set when entries come or go and when the list is emptied; nothing reads it
};


#endif
