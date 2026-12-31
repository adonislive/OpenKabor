// _PackFileData.h -- an open file inside a pack: the file handle and the block that is unpacked at the moment (the pack itself is _PackFSData).
// Name: the DLL's own type record .?AU_PackFileData@@; the same class as eqgfx's _PackFileData.h, whose field names these are.
#ifndef _PACKFILEDATA_H
#define _PACKFILEDATA_H

#include "FilePath.h"

struct _PackFileData {                  // 0x2024 bytes, vtable 0x100514c0
    _PackFileData(int offset)           // expanded in PackFile::open 0x10012100
        : file(-1), fileSize(0), currentOffset(0), bufferPos(0), packOffset(offset), filePosition(0) {}
    virtual unsigned int readBlock();   // 0x100119b0  unpacks the next block into buffer; its size, 0 after an error
    int  file;                          // +0x0004  the file handle
    char buffer[0x2000];                // +0x0008  the block
    unsigned int fileSize;              // +0x2008  the size of the file, unpacked
    unsigned int currentOffset;         // +0x200c  where the next read is, in the unpacked file
    unsigned int bufferPos;             // +0x2010  the same place, in buffer
    int  packOffset;                    // +0x2014  where its first block is, in the pack file
    FilePath fileName;                  // +0x2018  its name
    int  filePosition;                  // +0x2020  where the next block is, in the pack file (_tell)
};

#endif
