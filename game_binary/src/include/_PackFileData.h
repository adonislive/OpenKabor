// _PackFileData.h -- the pack-file readers. Names from eqgame's own RTTI (type
// descriptors read through the vtables' complete-object locators): vtable 0x005e97a0 = .?AU_PackFileData@@ (no base),
// vtable 0x005e9798 = .?AU_PackFileDataRawFile@@ (base _PackFileData) -- both structs. The one virtual slot is
// readBlock (Mac symbols: _PackFileData::readBlock(), _PackFileDataRawFile::readBlock()): 0x00564e60 / 0x00564f10.
// 0x005658f0 (CreatePackFileSystem) builds them: _PackFileData for a file found inside a pack, _PackFileDataRawFile
// for a file opened directly. Field names from the files' own field names; the others keep offset names.
#ifndef _PACKFILEDATA_H
#define _PACKFILEDATA_H

#include "SharedString.h"

// The +0x2018 member's type: a SharedString with inline ctors (measured: only this layer gives eqgame's
// order in 0x005658f0 -- the member's address computed before the argument is pushed). eqgame has no name for it;
// PackSP is the name 0x005658f0 already gave it (a stand-in).
struct PackSP : public SharedString {
    PackSP(int z) : SharedString((const char*)z) {}   // 0x004d56df with a null path
    PackSP() {}                                        // SharedString() 0x00565700
};

struct _PackFileData {   // vtable 0x005e97a0
    _PackFileData(int offset)           // inline (0x005658f0, a file inside a pack)
        : file(-1), fileSize(0), field_200c(0), field_2010(0), field_2014(offset), field_2018(0), filePosition(0) {}
    _PackFileData()                     // inline (0x005658f0, the base of _PackFileDataRawFile)
        : file(-1), fileSize(0), field_200c(0), field_2010(0), field_2014(0), filePosition(0) {}
    virtual unsigned int readBlock();   // 0x00564e60 (inflates the next compressed block into buffer)
    int  file;                          // +0x0004 (the file handle)
    char buffer[0x2000];                // +0x0008 (the block)
    int  fileSize;                      // +0x2008
    int  field_200c;                    // +0x200c
    int  field_2010;                    // +0x2010
    int  field_2014;                    // +0x2014 (the offset inside the pack file)
    PackSP field_2018;                  // +0x2018 (the file name)
    int  filePosition;                  // +0x2020
};

struct _PackFileDataRawFile : public _PackFileData {   // vtable 0x005e9798
    _PackFileDataRawFile() {}           // inline (0x005658f0)
    virtual unsigned int readBlock();   // 0x00564f10 (reads the next 0x2000 bytes as they are)
};

#endif // _PACKFILEDATA_H
