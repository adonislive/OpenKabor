// The same code as eqgame 0x005657b0 (functions/PackFS/0x005657b0_PackFileSystem_GetPackFileSize.cpp).
// 0x100830c0 PackFile::length: the size of the open file.
#include "PackFile.h"
#include "_PackFileData.h"

int PackFile::length() { return inner->fileSize; }   // 0x100830c0
