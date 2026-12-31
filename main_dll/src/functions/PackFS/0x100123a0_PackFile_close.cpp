#include <io.h>   // _close
#include "PackFile.h"
#include "_PackFileData.h"

// 0x100123a0 PackFile::close (the Mac client's name) -- closes the open file and deletes its record. The same code as eqgfx 0x10083060.
// 0x100123e0, the destructor of _PackFileData, is made by the compiler in this file.
void PackFile::close()
{
    if (inner) {
        _close(inner->file);
        delete inner;         // 0x100123e0, then operator delete
        inner = 0;
    }
}
