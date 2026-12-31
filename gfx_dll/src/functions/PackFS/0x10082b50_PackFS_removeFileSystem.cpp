// The same code as eqgame 0x00565510 (functions/PackFS/0x00565510_PackFS_removeFileSystem.cpp).
// 0x10082b50 PackFS::removeFileSystem: takes a pack file out of _pfsList and _pfsMap; nothing when it is not there. A file that is open
// in it stays open, for it has a handle of its own.
#include "_PackFSData.h"
#include "FilePath.h"
#include "PackFS.h"
#include "PackFSTree.h"

typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);
extern "C" CRITICAL_SECTION _packfsCS;   // 0x10a4fa88

struct iterator {   // in the library each map has an iterator of its own
    PackFSMapNode* _Ptr;
    iterator() {}
    iterator(const iterator& other) { _Ptr = other._Ptr; }
};

void PackFS::removeFileSystem(FilePath path)   // 0x10082b50
{
    EnterCriticalSection(&_packfsCS);   // 0x10a4fa88
    path._updateTag();   // 0x10082d10
    PackFSMapNode* node;
    {
        unsigned int key = path.tag;
        node = _pfsMap.find(&key)._Ptr;   // 0x10a4faa0; 0x10083c80
    }
    if (_pfsMap.header != node) {   // 0x10a4faa4
        Share<_PackFSData> pack(node->value);
        // the pack in front of it, or _pfsList when it is the first, goes on to the one behind it, and that one back to the one in front
        if (pack->previous.shared != 0) {
            pack->previous->next = ((PackFSDataShare&)pack)->next;   // 0x100851a0; 0x100851b0
        } else {
            _pfsList = pack->next;   // 0x10a4fab4
        }
        if (pack->next.shared != 0) {
            pack->next->previous = pack->previous;
        }
        {
            PackFSMapNode* next;
            _pfsMap.erase(&next, node);   // 0x10a4faa0; 0x10083630
        }
    }
    LeaveCriticalSection(&_packfsCS);   // 0x10a4fa88
}
