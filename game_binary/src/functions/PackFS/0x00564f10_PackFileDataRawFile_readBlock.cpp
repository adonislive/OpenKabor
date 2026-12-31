
// 0x00564f10 _PackFileDataRawFile::readBlock
// The raw-file class's readBlock, beside _PackFileData::readBlock 0x00564e60.
// Reads a fixed 0x2000-byte block from this->file into this->buffer (at +0x8).

#include <io.h>  // _read (the real C runtime header)
#pragma optimize("t", on)


#include "_PackFileData.h"   // eqgame RTTI _PackFileDataRawFile: _PackFileData, readBlock (Mac)

unsigned int _PackFileDataRawFile::readBlock()   // 0x00564f10
{
    char* buf = this->buffer;
    return _read(this->file, buf, 0x2000);  // 0x005cac88
}
