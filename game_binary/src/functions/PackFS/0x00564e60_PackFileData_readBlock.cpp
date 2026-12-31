
// 0x00564e60 _PackFileData::readBlock

#include <io.h>  // _tell, _read (the real C runtime header)
#include "zlib.h"  // zlib 1.1.3's (include/): uncompress 0x00568580
#pragma optimize("t", on)


#include "_PackFileData.h"   // eqgame RTTI _PackFileData, readBlock (Mac)

unsigned int _PackFileData::readBlock()   // 0x00564e60
{
    char buffer[0x4000];
    unsigned int headerSize;
    uLong dataSize;   // uncompress's destLen (both 32-bit unsigned here)

    _read(this->file, &headerSize, 4);  // 0x005cac88
    _read(this->file, &dataSize, 4);  // 0x005cac88

    if (dataSize > 0x2000) return 0;

    int bytesRead = _read(this->file, buffer, headerSize);  // 0x005cac88
    this->filePosition = _tell(this->file);  // 0x005cac77

    if ((unsigned int)bytesRead != headerSize) return 0;

    unsigned int initResult = uncompress((Bytef*)this->buffer, &dataSize, (const Bytef*)buffer, headerSize);  // 0x00568580
    return initResult ? 0u : dataSize;
}
