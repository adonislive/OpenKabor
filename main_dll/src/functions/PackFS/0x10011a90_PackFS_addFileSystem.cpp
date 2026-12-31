#include <windows.h>
#include <io.h>      // _open, _read, _lseek, _close
#include <fcntl.h>   // _O_BINARY
#include <stdio.h>   // SEEK_SET
#include "SharedArray.h"
#include "Share.h"
#include "SharedString.h"
#include "_PackFSData.h"
#include "FilePath.h"
#include "PackFS.h"

// The pack globals are static in the original's file. Ours is split into several files, and each has its own copy, in a section named after its
// address; the build keeps only those of PackFS_data.cpp, with their start-up functions
#pragma bss_seg(".datz$1005e228")
static std::map<unsigned long, Share<_PackFSData> > _pfsMap;      // 0x1005e228
#pragma bss_seg(".datz$1005e23c")
static Share<_PackFSData> _pfsList;                                 // 0x1005e23c
#pragma bss_seg()

// Not the original's code. It compiles to nothing, but its size before optimization uses up a part of the budget that the compiler has for expanding
// calls. Without it path's destructor would be expanded further; with it that destructor calls decrementReferenceCount (0x10009fa0), as in the
// DLL, and the registers are right too. Any number of reads from 18 to 25 does it. eqgame 0x00564f60 and eqgfx 0x100825d0 need the same here.
inline void inlineBudget(const char* p)
{
    (void)(p[0] + p[1] + p[2] + p[3] + p[4] + p[5] + p[6] + p[7] + p[8] + p[9] + p[10] + p[11] + p[12] + p[13] + p[14] + p[15] + p[16] + p[17] + p[18]);
}

// 0x10011a90 -- opens a pack: reads its list of files into a map, and puts the pack into _pfsMap and in front of _pfsList. Returns 1, or 0 when the
// pack is there already, can't be opened or read, or has no files. Unlike eqgfx's 0x100825d0 it looks neither at the mark "PFS " nor at the version.
// The pack file is closed again: each file opened in it gets a handle of its own.
// Mistake of the DLL: whether the first three numbers and the count could be read is not tested. When the file ends before one of them, what stood
// on the stack is taken for it.
char PackFS::addFileSystem(FilePath path)
{
    EnterCriticalSection(&_packfsCS);   // 0x1005e210
    char result = 0;
    path._updateTag();   // 0x10012080
    std::map<unsigned long, Share<_PackFSData> >::iterator found = _pfsMap.find(path.tag);   // 0x1005e228, 0x10012ca0
    if (_pfsMap.end() == found) {   // 0x1005e228
        Share<_PackFSData> fsPtr(new _PackFSData);
        int file = _open(path.m_pfs.getStringLength() > 0 ? path.m_pfs.shared->array : 0, _O_BINARY);   // 0x1000ab20
        if (file != -1) {
            unsigned long listOffset, signature, version, count;
            _read(file, &listOffset, 4);
            _read(file, &signature, 4);
            _read(file, &version, 4);
            _lseek(file, listOffset, SEEK_SET);
            _read(file, &count, 4);
            if (listOffset != 0 && count != 0) {
                SharedArray<_PackFileKey> fileKeys(count);
                unsigned int listSize = count * sizeof(_PackFileKey);
                if (_read(file, &fileKeys[0], listSize) == listSize) {
                    for (int i = count - 1; i >= 0; --i)
                        fsPtr->files->operator[](fileKeys[i].tag) = fileKeys[i];   // 0x10012d10
                    fsPtr->name = path;   // 0x1000a0a0
                    if (_pfsList.shared) {   // 0x1005e23c
                        fsPtr->next = _pfsList;   // 0x1005e23c, 0x10013d20, 0x10013d30
                        _pfsList->previous = fsPtr;   // 0x1005e23c
                    }
                    _pfsList = fsPtr;   // 0x1005e23c
                    path._updateTag();
                    _pfsMap.insert(std::map<unsigned long, Share<_PackFSData> >::value_type(path.tag, fsPtr));   // 0x1005e228, 0x10012640
                    result = 1;
                }
            }
            _close(file);
        }
    }
    inlineBudget((const char*)this);
    LeaveCriticalSection(&_packfsCS);   // 0x1005e210
    return result;
}
