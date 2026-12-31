// 0x10083200 PackFile::seek: moves the place of the next read by offset, no further than the end and the start; gives the
// new place. The DLL's own mistakes: a move back to a block that is not the first gives the one in front of it; and the block in
// buffer is taken for the one the place is in, which it is not after a move to the end or a read up to a block's end. A block that cannot
// be read ends the program (__verify 0x10085580).
#include <io.h>   // _lseek, _read, _tell (the real C runtime header)
#include "Verify.h"
#include "PackFile.h"
#include "_PackFileData.h"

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

int PackFile::seek(int offset)   // 0x10083200
{
    int position = inner->currentOffset + offset;
    if (position >= inner->fileSize) {
        inner->currentOffset = inner->fileSize;
        return inner->currentOffset;
    }
    if (position < 0)
        position = 0;
    int block = position >> 13;   // a block is 0x2000 bytes, unpacked
    int rest = position & 0x1fff;
    int current = (unsigned int)inner->currentOffset >> 13;
    if (block == current) {
        inner->bufferPos = rest;
        inner->currentOffset = position;
    } else {
        if (block < current) {
            _lseek(inner->file, inner->packOffset, 0);   // 0: from the start
            current = 0;
        }
        for (current++; current < block; current++) {
            int size;
            _read(inner->file, &size, 4);
            _lseek(inner->file, size + 4, 1);   // 1: from here; over the unpacked size (4) and the packed bytes
        }
        LOGLINE(955);
        __verify(inner->readBlock() != 0, "Error reading %s", GetArg(inner->fileName));
        inner->currentOffset = position;
        inner->bufferPos = rest;
    }
    inner->filePosition = _tell(inner->file);
    return inner->currentOffset;
}
