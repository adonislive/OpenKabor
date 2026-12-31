// The same code as eqgame 0x00564e60 (functions/PackFS/0x00564e60_PackFileData_readBlock.cpp).
// 0x100824f0 _PackFileData::readBlock: unpacks the file's next block into buffer; its size, 0 after an error. The packed size is not
// compared with the room there is for it, 0x4000 bytes: the DLL's own mistake.

#include <io.h>  // _tell, _read (the real C runtime header)
#include "zlib.h"  // zlib 1.1.2's (include/): uncompress 0x100856a0

#include "_PackFileData.h"

unsigned int _PackFileData::readBlock()   // 0x100824f0
{
    char packed[0x4000];
    unsigned int packedSize;
    uLong dataSize;   // unpacked; uncompress takes it as the room there is and sets it to what it filled

    _read(this->file, &packedSize, 4);  // 0x100bb274
    _read(this->file, &dataSize, 4);  // 0x100bb274

    if (dataSize > 0x2000) return 0;

    int bytesRead = _read(this->file, packed, packedSize);  // 0x100bb274
    this->filePosition = _tell(this->file);  // 0x100bb263

    if ((unsigned int)bytesRead != packedSize) return 0;

    unsigned int error = uncompress((Bytef*)this->buffer, &dataSize, (const Bytef*)packed, packedSize);  // 0x100856a0
    return error ? 0u : dataSize;
}
