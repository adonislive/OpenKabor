#include <windows.h>
#include "_PackFSData.h"
#include "FilePath.h"
#include "PackFS.h"

#pragma bss_seg(".datz$1005e23c")
static Share<_PackFSData> _pfsList;                                 // 0x1005e23c: the pack opened last; file-local, as in PackFS_data.cpp
#pragma bss_seg()
#pragma bss_seg(".datz$1005e228")
static std::map<unsigned long, Share<_PackFSData> > _pfsMap;       // 0x1005e228: the open packs by tag; file-local, as in PackFS_data.cpp
#pragma bss_seg()

// 0x10011ec0 -- closes a pack: takes it out of _pfsList and _pfsMap; does nothing when it is not there. A file that is open in the pack stays open,
// for it has a handle of its own. The same function as eqgfx 0x10082b50.
// The bytes match only with the map static in this file and the test written end() != found.
void PackFS::removeFileSystem(FilePath path)
{
    EnterCriticalSection(&_packfsCS);   // 0x1005e210
    path._updateTag();   // 0x10012080
    std::map<unsigned long, Share<_PackFSData> >::iterator found = _pfsMap.find(path.tag);   // 0x1005e228, 0x10012ca0
    if (_pfsMap.end() != found) {   // 0x1005e228
        Share<_PackFSData> pack = (*found).second;
        if (pack->previous.shared)
            pack->previous->next = pack->next;   // 0x10013d20, 0x10013d30
        else
            _pfsList = pack->next;   // 0x1005e23c
        if (pack->next.shared)
            pack->next->previous = pack->previous;
        _pfsMap.erase(found);   // 0x1005e228, 0x10012880
    }
    LeaveCriticalSection(&_packfsCS);   // 0x1005e210
}