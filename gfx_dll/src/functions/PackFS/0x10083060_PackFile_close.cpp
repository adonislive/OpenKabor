// The same code as eqgame 0x00565750 (functions/PackFS/0x00565750_releaseResource.cpp).
// 0x10083060 PackFile::close: closes the open file; PackFile::close in the Mac client.
#include <io.h>  // _close (the real C runtime header)
#include "PackFile.h"
#include "_PackFileData.h"

void PackFile::close()   // 0x10083060
{
    _PackFileData* p = inner;
    if (p) {
        _close(p->file);  // 0x100bb4b2
        p = inner;
        if (p) {
            p->decrementReferenceCount();   // 0x100830a0
            ::operator delete(p);  // 0x100b975d
        }
        inner = 0;
    }
}
