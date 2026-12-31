// 0x0049c140 EQBBoard_EQBBoard
// Constructor — linked list insertion at head + field copy from source

#include <string.h>  // strcpy (the real C runtime header)
#include "EQBBoard.h"   // EQBBoard (its members and this constructor), g_pBBoardList
extern "C" {
    extern EQBBoard* g_0x007f94b0;   // defined in EQ_Main_data.cpp
}

// 0x0049c140
EQBBoard::EQBBoard(EQBBoard* src)
{
    EQBBoard* head = g_pBBoardList;   // 0x007f94b0
    int zero = 0;
    if (head == (EQBBoard*)zero) {
        g_pBBoardList = this;   // 0x007f94b0
        next = (EQBBoard*)zero;
        prev = (EQBBoard*)zero;
    } else {
        head->prev = this;
        next = g_pBBoardList;   // 0x007f94b0
        prev = (EQBBoard*)zero;
        g_pBBoardList = this;   // 0x007f94b0
    }
    if (src == (EQBBoard*)zero) {
        id = (short)zero;
        time[0] = (char)zero;
        author[0] = (char)zero;
        language = (char)zero;
        subject[0] = (char)zero;
    } else {
        id = src->id;
        strcpy(time, src->time);  // 0x005c63c0
        strcpy(author, src->author);  // 0x005c63c0
        language = src->language;
        strcpy(subject, src->subject);  // 0x005c63c0
    }
}
