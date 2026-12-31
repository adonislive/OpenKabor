// 0x10083340 PackFile::tell: where the next read is, in the unpacked file.
#include "PackFile.h"
#include "_PackFileData.h"

int PackFile::tell()   // 0x10083340
{
    return inner->currentOffset;
}
