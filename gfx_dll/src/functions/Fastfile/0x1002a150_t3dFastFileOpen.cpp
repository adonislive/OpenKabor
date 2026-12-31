// 0x1002a150 t3dFastFileOpen: opens a file inside a pack file for reading; 0 when it is not there or its first block can't be unpacked. How
// the name is spelled, A or a, \ or /, makes no difference (FilePath 0x1002a8a0).
#include <string.h>
#include "FastFile.h"

// 0x1002a410: inline in the original's header, so this file has a copy of its own. Its texts (0x100db420..0x100db46c)
// stand behind this function's.
inline SharedString::SharedString(const char* path)
    : m_pfs(0)
{
    tag = 0;
    if (path) {
        unsigned int length = strlen(path);
        if (length) {
            m_pfs = SharedArray<char>(length + 1);   // 0x1002a710
            strcpy(&m_pfs[0], path);
            tag = 0;
        }
    }
}

// 0x1002a880, which is also FilePath's copy constructor
inline SharedString::SharedString(const SharedString& other)
    : m_pfs(other.m_pfs), tag(other.tag)
{
}

template<>
inline Share<PackFile>::SharedT::SharedT(PackFile* pNewT)
    : object(pNewT)
{
}

extern "C" FastFile* __cdecl t3dFastFileOpen(FastFilePack* pack, const char* name)   // 0x1002a150
{
    FastFile* result = 0;
    if (pack && name) {
        result = new FastFile;
        if (result) {
            result->packedFile = Share<PackFile>(new PackFile);
            if (!result->packedFile.shared || !result->packedFile->open(pack->path, FilePath(name))) {
                delete result;
                result = 0;
            }
        }
    }
    return result;
}
