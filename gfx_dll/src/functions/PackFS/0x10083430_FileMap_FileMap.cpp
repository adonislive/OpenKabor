// The same code as eqgame 0x00565f00 (functions/HashMap/0x00565f00_HashMap_HashMap.cpp).
// 0x10083430 _FileMap::_FileMap: the constructor of the library's std::map, for the map of the files in a pack.
// An empty tree: its end node, and the nil node that all maps of this kind share, which the first one makes.
#include "FileMap.h"

static inline FileMapNode* _Buynode(FileMapNode* parent, int color)   // the library's: a new node
{
    FileMapNode* node = (FileMapNode*)::operator new(sizeof(FileMapNode));   // 0x100b9768
    _Parent(node) = parent;
    _Color(node) = color;
    return node;
}

_FileMap::_FileMap(char* keyCompare, char* allocator)   // 0x10083430
{
    this->allocator = *allocator;
    this->keyCompare = *keyCompare;
    multi = 0;

    std::_Lockit lock;
    if (_FileMap_Nil == 0) {   // 0x10a4fac4
        _FileMap_Nil = _Buynode(0, 1);
        _Left(_FileMap_Nil) = 0;
        _Right(_FileMap_Nil) = 0;
    }
    ++_FileMap_Nilrefs;   // 0x10a4fac0
    header = _Buynode(_FileMap_Nil, 0);
    count = 0;
    _Left(header) = header;
    _Right(header) = header;
}
