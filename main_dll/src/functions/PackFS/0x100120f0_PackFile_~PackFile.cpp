#include "FilePath.h"
#include "PackFile.h"

// 0x100120f0 -- the destructor: closes the file. The same code as eqgfx 0x10082d80.
PackFile::~PackFile()
{
    close();
}
