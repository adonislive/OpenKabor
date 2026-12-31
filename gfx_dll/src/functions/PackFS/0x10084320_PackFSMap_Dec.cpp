// The same code as eqgame 0x00566df0 (functions/HashMap/0x00566df0_RedBlackTreeNode_getNextNodeInRedBlackTree.cpp).
// 0x10084320 PackFSMap_Dec: std::_Tree::const_iterator::_Dec, to the node before (the VC6 library;
// RedBlackTreeNode_getNextNodeInRedBlackTree here before), for _pfsMap, the map of open pack files.
#include "PackFSTree.h"

static inline PackFSMapNode* _Max(PackFSMapNode* node)   // the library's: the last node of those from this one down
{
    std::_Lockit lock;
    while (_Right(node) != _pfsMap_Nil)   // 0x10a4fab8
        node = _Right(node);
    return node;
}

void __fastcall PackFSMap_Dec(PackFSMapNode** nodeIterator)   // 0x10084320
{
    std::_Lockit lock;
    if (_Color(*nodeIterator) == 0 && _Parent(_Parent(*nodeIterator)) == *nodeIterator)     // the end node
        *nodeIterator = _Right(*nodeIterator);
    else if (_Left(*nodeIterator) != _pfsMap_Nil)   // 0x10a4fab8
        *nodeIterator = _Max(_Left(*nodeIterator));
    else {
        PackFSMapNode* parent;
        while (*nodeIterator == _Left(parent = _Parent(*nodeIterator)))
            *nodeIterator = parent;
        *nodeIterator = parent;
    }
}
