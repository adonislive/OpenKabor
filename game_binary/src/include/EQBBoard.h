// EQBBoard.h -- shared class header.
// No base found (the ctor 0x0049c140 calls no known class ctor); `new 0x58`.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). The constructor 0x0049c140 and the data members are
// declared (Remaining objects item). Not declared yet: the destructor (its definer and callers use the
// stand-in EQBBoard_l), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQBBOARD_H
#define EQBBOARD_H

#include "CXStr.h"
#include "CXRect.h"

class EQBBoard {
public:
    EQBBoard(EQBBoard* src);   // 0x0049c140 (??0EQBBoard@@QAE@PAV0@@Z): pushes the new board onto g_pBBoardList and copies src's fields

    EQBBoard* prev;        // +0x00  the list's previous entry (EQBBoard::EQBBoard pushes new boards at the head, g_pBBoardList)
    EQBBoard* next;        // +0x04  the next entry
    short id;              // +0x08  sendHdr::id (HandleWorldMessage, message 0x410A)
    char time[16];         // +0x0A  sendHdr::time
    char author[30];       // +0x1A  sendHdr::author, cut to 30
    char language;         // +0x38  sendHdr::language's low byte
    char subject[31];      // +0x39  sendHdr::subject
};                                                                // 0x58 bytes

#define g_pBBoardList           g_0x007f94b0   // 0x007f94b0  the head of the bulletin-board list; EQBBoard::EQBBoard pushes each new board here, ~EQBBoard unlinks it (as g_pMissileList)

#endif // EQBBOARD_H
