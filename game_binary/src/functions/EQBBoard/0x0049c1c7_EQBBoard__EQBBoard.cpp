
// 0x0049c1c7 EQBBoard::~EQBBoard + 0x0049c215 filter1 + 0x0049c23a filter2 = 138B

#include "EQBBoard.h"   // g_pBBoardList
extern "C" EQBBoard* g_0x007f94b0;  // pinstEQBBoard

struct EQBBoard_l {   // 0x0049c1c7
    EQBBoard_l* prev;  // 0x0049c1c7; +0x0
    EQBBoard_l* next;  // 0x0049c1c7; +0x4
    ~EQBBoard_l();   // 0x0049c1c7
};

EQBBoard_l::~EQBBoard_l()   // 0x0049c1c7
{
    EQBBoard_l* p = prev;   // 0x0049c1c7
    if (p != 0) {
        if (next != 0) {
            p->next = next;
            next->prev = prev;
            return;
        }
    }
    if (prev == 0) {
        if (next != 0) {
            next->prev = 0;
            g_pBBoardList = (EQBBoard*)next;   // 0x007f94b0
            return;
        }
    }
    if (next == 0 && p != 0) {
        p->next = 0;
    } else {
        next = 0;
        prev = 0;
        g_pBBoardList = 0;   // 0x007f94b0
    }
}
