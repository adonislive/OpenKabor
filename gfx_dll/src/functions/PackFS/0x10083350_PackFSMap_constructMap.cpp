// The same code as eqgame 0x00565e30 (functions/PackFS/0x00565e30_FlagContainer_initializeFlagContainer.cpp).
// 0x10083350 PackFSMap::constructMap (our name; the constructor of the library's std::map, for _pfsMap, as _FileMap::_FileMap
// 0x10083430 is for the other map; initializeFlagContainer here before).
// An empty tree: its end node, and the nil node that all maps of this kind share, which the first one makes.
#include "PackFSTree.h"

static inline PackFSMapNode* _Buynode(PackFSMapNode* parent, int color)   // the library's: a new node
{
    PackFSMapNode* node = (PackFSMapNode*)::operator new(sizeof(PackFSMapNode));   // 0x100b9768
    _Parent(node) = parent;
    _Color(node) = color;
    return node;
}

PackFSMap* PackFSMap::constructMap(char* keyCompare, char* allocator)   // 0x10083350
{
    this->allocator = *allocator;
    this->keyCompare = *keyCompare;
    multi = 0;

    std::_Lockit lock;
    if (_pfsMap_Nil == 0) {   // 0x10a4fab8
        _pfsMap_Nil = _Buynode(0, 1);
        _Left(_pfsMap_Nil) = 0;
        _Right(_pfsMap_Nil) = 0;
    }
    ++_pfsMap_Nilrefs;   // 0x10a4fabc
    header = _Buynode(_pfsMap_Nil, 0);
    count = 0;
    _Left(header) = header;
    _Right(header) = header;
    return this;
}
