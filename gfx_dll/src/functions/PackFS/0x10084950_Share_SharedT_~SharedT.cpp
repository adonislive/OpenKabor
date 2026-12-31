// COMPILE_FLAGS: /O2 /GR
// The same code as eqgame 0x00567420 (functions/SharedPointer/0x00567420_SharedPointer__SharedPointer.cpp).
// 0x10084950 Share<T>::SharedT::~SharedT for the map of the files in a pack: destroys the map: all its nodes, the end node, with the last map
// of the kind the nil node, and the map itself.
#include "Share.h"
#include "FileMap.h"

// 0x100b975d, declared as in the library's <new>: it throws nothing, so the compiler makes no exception state for it
void __cdecl operator delete(void *) throw();

static inline void _Freenode(FileMapNode* node) { ::operator delete(node); }   // the library's; 0x100b975d

template<>
Share<StdFileMap>::SharedT::~SharedT()   // 0x10084950
{
    _FileMap* map = (_FileMap*)object;
    if (map) {
        FileMapNode* next;
        map->erase(&next, map->begin(), map->end());   // 0x10084a20
        _Freenode(map->header);
        map->header = 0;
        map->count = 0;
        {
            std::_Lockit lock;
            if (--_FileMap_Nilrefs == 0) {   // 0x10a4fac0
                _Freenode(_FileMap_Nil);   // 0x10a4fac4
                _FileMap_Nil = 0;   // 0x10a4fac4
            }
        }
        ::operator delete(map);  // 0x100b975d
    }
}
