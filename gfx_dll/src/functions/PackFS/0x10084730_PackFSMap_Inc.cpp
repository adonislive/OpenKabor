// The same code as eqgame 0x00567200 (functions/HashMap/0x00567200_RedBlackTree_advanceIterator.cpp).
// 0x10084730 PackFSMap_Inc: std::_Tree::const_iterator::_Inc, to the next node (the VC6 library; RedBlackTree_advanceIterator here
// before), for _pfsMap, the map of open pack files.
#include "PackFSTree.h"

static inline PackFSMapNode* _Min(PackFSMapNode* node)   // the library's: the first node of those from this one down
{
    std::_Lockit lock;
    while (_Left(node) != _pfsMap_Nil)   // 0x10a4fab8
        node = _Left(node);
    return node;
}

void __fastcall PackFSMap_Inc(PackFSMapNode** nodeIterator)   // 0x10084730
{
    std::_Lockit lock;
    if (_Right(*nodeIterator) != _pfsMap_Nil)   // 0x10a4fab8
        *nodeIterator = _Min(_Right(*nodeIterator));
    else {
        PackFSMapNode* parent;
        while (*nodeIterator == _Right(parent = _Parent(*nodeIterator)))
            *nodeIterator = parent;
        if (_Right(*nodeIterator) != parent)
            *nodeIterator = parent;
    }
}
