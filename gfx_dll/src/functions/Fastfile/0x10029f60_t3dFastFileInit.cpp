// 0x10029f60 t3dFastFileInit: opens a pack file (.s3d): reads the list of the files in it and gives a handle for t3dFastFileOpen. 0 when it
// can't be opened, has no files in it, or is open already. A file that is not a pack ends the program (__verify 0x10085580).
// eqgame gives a second argument, 0x14, that this function does not have.
#include "FastFile.h"
#include "PackFS.h"

// 0x1002a850, expanded below
inline SharedString& SharedString::operator=(const SharedString& src)
{
    m_pfs = src.m_pfs;
    tag = src.tag;
    return *this;
}

extern "C" FastFilePack* __cdecl t3dFastFileInit(const char* name)   // 0x10029f60
{
    PackFS packs;
    FastFilePack* result = 0;
    if (packs.addFileSystem(FilePath(name))) {
        result = new FastFilePack;
        if (result)
            result->path = FilePath(name);
        else
            packs.removeFileSystem(FilePath(name));
    }
    return result;
}
