// The same code as eqgame 0x00564df0 (functions/PackFS/0x00564df0_SendCommandEO_trail.cpp).
// 0x10082480 PackFSMap::DestroyTree: destroys the map of open pack files (std::map's destructor): all its
// nodes, the end node, and with the last map of the kind the nil node.
#include "PackFSTree.h"

// 0x100b975d, declared as in the library's <new>: it throws nothing, so the compiler makes no exception state for it
void __cdecl operator delete(void*) throw();
static inline void _Freenode(PackFSMapNode* node) { ::operator delete(node); }   // the library's; 0x100b975d

// erase gets its two places as the library's iterators, by value; with the nodes themselves the code is another one, as far as tried
struct iterator { PackFSMapNode* _Ptr; };
static inline iterator place(PackFSMapNode* node) { iterator it; it._Ptr = node; return it; }

void PackFSMap::DestroyTree()   // 0x10082480
{
    {
        iterator next;
        (this->*(iterator* (PackFSMap::*)(iterator*, iterator, iterator))
            (PackFSMapNode** (PackFSMap::*)(PackFSMapNode**, PackFSMapNode*, PackFSMapNode*))&PackFSMap::erase)(
                &next, place(begin()), place(end()));   // 0x10083b40
    }
    _Freenode(header);
    header = 0;
    count = 0;
    {
        std::_Lockit lock;
        if (--_pfsMap_Nilrefs == 0) {   // 0x10a4fabc
            _Freenode(_pfsMap_Nil);   // 0x10a4fab8
            _pfsMap_Nil = 0;   // 0x10a4fab8
        }
    }
}
