#include <string.h>   // memcpy (expanded here)
#include "FilePath.h"
#include "PackFile.h"
#include "_PackFileData.h"

// 0x10012400 PackFile::read (the Mac client's name) -- reads from the unpacked file. Returns the number of bytes read, 0 at the file's end. The same
// code as eqgfx 0x100830d0, without its check of the block size.
// Mistake of the DLL: an error of readBlock (0) is not noticed, and the old bytes in buffer are given instead.
int PackFile::read(char* destBuffer, unsigned int bytesToRead)
{
    if (inner->fileSize > inner->currentOffset) {
        unsigned int avail = inner->fileSize - inner->currentOffset;
        if (bytesToRead > avail) bytesToRead = avail;

        char* destPtr = destBuffer;
        int total = 0;
        while (bytesToRead != 0) {
            unsigned int chunkSize = sizeof(inner->buffer) - inner->bufferPos;
            if (chunkSize != 0) {
                if (bytesToRead < chunkSize) chunkSize = bytesToRead;
                bytesToRead -= chunkSize;
                memcpy(destPtr, &inner->buffer[inner->bufferPos], chunkSize);
                inner->bufferPos += chunkSize;
                inner->currentOffset += chunkSize;
                total += chunkSize;
                destPtr += chunkSize;
            }
            if (bytesToRead > 0) {
                inner->readBlock();
                inner->bufferPos = 0;
            }
        }
        return total;
    }
    return 0;
}
