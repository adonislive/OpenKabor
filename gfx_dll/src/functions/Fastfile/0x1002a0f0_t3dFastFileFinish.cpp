// 0x1002a0f0 t3dFastFileFinish: closes a pack file and frees its handle; for 0 nothing happens. A file that was opened from it can still be
// read: it has a file handle of its own.
#include "FastFile.h"
#include "PackFS.h"

// 0x1002a880, expanded below
inline SharedString::SharedString(const SharedString& other)
    : m_pfs(other.m_pfs), tag(other.tag)
{
}

extern "C" void __cdecl t3dFastFileFinish(FastFilePack* pack)   // 0x1002a0f0
{
    if (pack) {
        PackFS packs;
        packs.removeFileSystem(pack->path);
        delete pack;
    }
}
