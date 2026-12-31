// _PackFileData.h -- an open file inside a pack file (the open pack file is _PackFSData). The same code as eqgame's _PackFileData.h.
// Name: the DLL's own type record .?AU_PackFileData@@ (0x100f9af0). eqgame's _PackFileDataRawFile is not in this DLL.
#ifndef _PACKFILEDATA_H
#define _PACKFILEDATA_H

#include "SharedString.h"

// The +0x2018 member's type, as in eqgame's _PackFileData.h: a SharedString with an inline constructor.
struct PackSP : public SharedString {
    PackSP(int z) : SharedString((const char*)z) {}   // 0x1002a410 with a null path
};

struct _PackFileData {   // vtable 0x100c77fc
    _PackFileData(int offset)           // inline, in PackFile::open 0x10082d90
        : file(-1), fileSize(0), currentOffset(0), bufferPos(0), packOffset(offset), fileName(0), filePosition(0) {}
    virtual unsigned int readBlock();   // 0x100824f0  unpacks the next block into buffer; its size, 0 after an error
    void decrementReferenceCount();     // 0x100830a0  gives fileName back
    int  file;                          // +0x0004  the file handle
    char buffer[0x2000];                // +0x0008  the block
    int  fileSize;                      // +0x2008  the size of the file, unpacked
    int  currentOffset;                 // +0x200c  where the next read is, in the unpacked file
    int  bufferPos;                     // +0x2010  the same place, in buffer
    int  packOffset;                    // +0x2014  where its first block is, in the pack file
    PackSP fileName;                    // +0x2018  its name
    int  filePosition;                  // +0x2020  where the next block is, in the pack file (_tell)
};

#endif
