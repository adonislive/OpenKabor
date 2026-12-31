#include <windows.h>
#include <io.h>      // _open, _lseek
#include <fcntl.h>   // _O_BINARY
#include <stdio.h>   // SEEK_SET
#include "SharedString.h"
#include "_PackFSData.h"
#include "FilePath.h"
#include "PackFile.h"
#include "_PackFileData.h"

#pragma bss_seg(".datz$1005e228")
static std::map<unsigned long, Share<_PackFSData> > _pfsMap;       // 0x1005e228: the open packs by tag; file-local, as in PackFS_data.cpp
#pragma bss_seg()

inline SharedString& SharedString::operator=(const SharedString& src)   // 0x1000a0a0, expanded here
{
    m_pfs = src.m_pfs;   // 0x10013590, 0x1000aa80
    tag = src.tag;
    return *this;
}

static inline const char* textOf(const SharedString& string)   // name ours: a shared string's characters, or 0
{
    if (string.m_pfs.shared && string.m_pfs.shared->length() > 0) return string.m_pfs.shared->array;
    return 0;
}

// 0x10012100 -- opens a file inside a pack that 0x10011a90 has read. Returns true when it could. The same function as eqgfx 0x10082d90, without its
// checks.
// Mistake of the DLL: when the first block can't be read, the pack's handle stays open. Whether the pack could be opened again is
// not tested either, but then readBlock can't read and returns 0.
// The bytes match only with the map static in this file and the test written end() != found.
bool PackFile::open(FilePath packPath, FilePath filePath)
{
    bool success;
    EnterCriticalSection(&_packfsCS);   // 0x1005e210
    close();
    Share<_PackFSData> pack;
    _PackFileData* file = 0;
    packPath._updateTag();
    std::map<unsigned long, Share<_PackFSData> >::iterator found = _pfsMap.find(packPath.tag);   // 0x1005e228, 0x10012ca0
    if (_pfsMap.end() != found) {   // 0x1005e228
        pack = (*found).second;   // 0x10012580, 0x10013d30
        filePath._updateTag();
        StdFileMap::const_iterator entry = pack->files->find(filePath.tag);   // 0x10012e00
        if (entry != pack->files->end()) {
            file = new _PackFileData((*entry).second.offset);
            file->file = _open(textOf(pack->name), _O_BINARY);
            file->fileSize = (*entry).second.size;
            _lseek(file->file, file->packOffset, SEEK_SET);
        }
    }
    if (file && (int)file->readBlock() > 0) {   // (int): the DLL tests the size as a signed number
        file->currentOffset = 0;
        file->bufferPos = 0;
        file->fileName = filePath;
        success = true;
        inner = file;
    } else {
        delete file;
        success = false;
    }
    LeaveCriticalSection(&_packfsCS);   // 0x1005e210
    return success;
}
