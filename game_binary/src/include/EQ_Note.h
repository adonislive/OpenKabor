// EQ_Note.h -- shared class header. The Type 2 item, a note or book; `new 0x108`. No vtable.

#ifndef EQ_NOTE_H
#define EQ_NOTE_H

#include "EQ_Item.h"

class EQ_Note : public EQ_Item {   // 0x108 bytes, Type 2
public:
    EQ_Note();                                                                // 0x004ce443
    void SendTextRequestMsg();                                                // 0x004ce45d

    unsigned char IsBook;      // +0x0E4  draw: "The Book is" / "The Note is"; SendTextRequestMsg picks CBookWnd or CNoteWnd; EQ_Book::Activate
    unsigned char IsOpen;      // +0x0E5  draw: "open." / "unrolled."; EQ_Book::Deactivate clears
    unsigned char Language;    // +0x0E6  EQ_Book::loadText 0x0043f7cd tests it against 0x20 languages
    char          File[0x21];  // +0x0E7  SendTextRequestMsg strcpy; Zeal [15]; size = rest of the object (new 0x108)
};                                                                // 0x108 bytes

#endif // EQ_NOTE_H
