// The same code as eqgame 0x005657c0 (functions/PackFS/0x005657c0_PackFileSystem_ReadPackFileData.cpp).
// 0x100830d0 PackFile::read: reads from the unpacked file; the number of bytes read. An error of readBlock (0) is
// not seen, and the old bytes in buffer are given instead: the DLL's own mistake.
// The parameters change their parts below, as the DLL's code has it: destBuffer counts the bytes read, and bytesToRead is the place they go
// to. With variables of their own the code is another one, as far as tried.
#include "PackFile.h"
#include "_PackFileData.h"

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

static inline void LOGLINE(int line)   // the push on the check stack; out-of-line copy 0x1002a550
{
    if ((unsigned int)__vflStackTop < 0x40) {   // 0x10a4fecc
        __vflStack[__vflStackTop].str = "C:\\eq\\FFCREATE2\\ff\\packfs.cpp";   // 0x100f9a8c  this source file's name; 0x10a4fac8; 0x10a4fecc
        __vflStack[__vflStackTop].line = line;   // 0x10a4fac8; 0x10a4fecc
        __vflStackTop++;   // 0x10a4fecc
    }
}

static inline char* GetArg(const SharedString& string)   // a shared string's characters
{
    if (string.m_pfs.shared && (unsigned int)string.m_pfs.shared->arrayLength > 0)
        return string.m_pfs.shared->array;
    return 0;
}

int PackFile::read(char* destBuffer, unsigned int bytesToRead)   // 0x100830d0
{
    unsigned int fileSize = inner->fileSize;
    unsigned int fileOffset = inner->currentOffset;
    if (fileSize > fileOffset) {
        unsigned int avail = fileSize - fileOffset;
        if (bytesToRead > avail) bytesToRead = avail;

        char* srcPtr = destBuffer;
        destBuffer = (char*)0;
        unsigned int remainingBytes = bytesToRead;
        bytesToRead = (unsigned int)srcPtr;

        if (remainingBytes != 0) {
            do {
                _PackFileData* pi = inner;
                int innerPos = pi->bufferPos;
                unsigned int chunkSize = 0x2000 - innerPos;
                if (chunkSize != 0) {
                    if (remainingBytes < chunkSize) chunkSize = remainingBytes;
                    srcPtr = pi->buffer + innerPos;
                    char* destPtr = (char*)bytesToRead;
                    memcpy(destPtr, srcPtr, chunkSize);
                    remainingBytes = remainingBytes - chunkSize;
                    inner->bufferPos += chunkSize;
                    inner->currentOffset += chunkSize;
                    destBuffer = destBuffer + chunkSize;

                    bytesToRead = bytesToRead + chunkSize;
                }
                if (remainingBytes > 0) {
                    int blockSize = inner->readBlock();   // 0x100824f0
                    LOGLINE(893);
                    __verify(blockSize <= 0x2000, "Error reading %s", GetArg(inner->fileName));   // 0x10085580; 0x100f9b38
                    inner->bufferPos = 0;
                }
            } while (remainingBytes != 0);
        }
        return (int)destBuffer;
    }
    return 0;
}
