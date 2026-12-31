// TextFileReader.h -- shared class header.
// No base found (the ctor 0x0055623a calls no known class ctor); `new 0x1000c`.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). The data members are the constructor 0x0055623a's own
// layout and names (after the Remaining objects item's check 4). Not declared yet: overrides of base
// virtuals.
#ifndef TEXTFILEREADER_H
#define TEXTFILEREADER_H

#include "CXStr.h"
#include "CXRect.h"

class TextFileReader {
public:
    TextFileReader(char*, char);                                               // 0x0055623a (the ctor)
    ~TextFileReader();                                                         // 0x005562a9
    int ReadLine();                                                           // 0x005562b7
    void GetLine(char* dest, int maxLen);                                     // 0x00556334 (copies buffer out with UTF8_strncpy 0x00555b2a)
    int IsOpen();                                                             // 0x0055634b

    struct _iobuf* fileHandle;   // +0x00000  the FILE* the constructor opens (fopen); ReadLine reads it, the destructor closes it
    char   buffer[0x10000];      // +0x00004  the line ReadLine reads; GetLine (0x00556334) copies it out
    char*  bufferPtr;            // +0x10004  the constructor and ReadLine point it at buffer
    char   isUnicode;            // +0x10008  1 when the file starts with the FF FE byte-order mark; ReadLine then reads wide lines
    char   modeFlag;             // +0x10009  the constructor's second argument (SpellManager passes '^'); 2 alignment bytes follow
};                                                                // 0x1000C bytes

#endif // TEXTFILEREADER_H
