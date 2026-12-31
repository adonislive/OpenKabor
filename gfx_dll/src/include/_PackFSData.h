// _PackFSData.h -- an open pack file: its name, the map of the files in it, and its neighbours in the list of open pack files.
// Name: the DLL's own; its text "new _PackFSData" (0x100f9a6c) and the type record of Share<_PackFSData>::SharedT (0x100f9bc0) have it. The
// names of the members are ours.
#ifndef _PACKFSDATA_H
#define _PACKFSDATA_H

#include "Share.h"
#include "SharedString.h"

struct _PackFSData {                // 0x14 bytes
    _PackFSData();                  // inline, in addFileSystem 0x100825d0
    SharedString name;              // +0x00  the path of the pack file
    Share<StdFileMap> files;        // +0x08  the files in it, by the CRC-32 of their names (_FileMap, FileMap.h)
    Share<_PackFSData> next;        // +0x0c
    Share<_PackFSData> previous;    // +0x10
};

// Share<_PackFSData> once more, with two of its members only declared. A file that calls a member of Share itself writes out a copy of it, and
// the linker then keeps the copy of such a file, which is not at the DLL's place. One call each through this class, in PackFSMap::erase
// 0x10083b40 and PackFS::removeFileSystem 0x10082b50, makes it keep the copies in the two members' own files.
class PackFSDataShare {
public:
    ~PackFSDataShare();                         // 0x10085270
    _PackFSData* operator->() const;            // 0x100851a0
    Share<_PackFSData>::SharedT* shared;        // +0x00
};

extern "C" Share<_PackFSData> _pfsList;   // 0x10a4fab4  the first of the open pack files; the one opened last

#endif
