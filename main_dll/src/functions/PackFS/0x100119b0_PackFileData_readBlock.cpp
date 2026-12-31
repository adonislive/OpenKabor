#include <io.h>     // _read, _tell
#include "zlib.h"   // uncompress 0x100116b0
#include "_PackFileData.h"

// 0x100119b0 -- unpacks the file's next block into buffer. Returns its size, 0 after an error. The same code as eqgfx 0x100824f0. Mistake of the DLL:
// the packed size is not compared with the room there is for it, 0x4000 bytes.
unsigned int _PackFileData::readBlock()
{
    char packed[0x4000];
    unsigned int packedSize;
    uLong dataSize;

    _read(file, &packedSize, 4);
    _read(file, &dataSize, 4);
    if (dataSize > sizeof(buffer)) return 0;

    unsigned int bytesRead = _read(file, packed, packedSize);
    filePosition = _tell(file);
    if (bytesRead != packedSize) return 0;

    int error = uncompress((Bytef*)buffer, &dataSize, (const Bytef*)packed, packedSize);
    return error == Z_OK ? dataSize : 0;
}
