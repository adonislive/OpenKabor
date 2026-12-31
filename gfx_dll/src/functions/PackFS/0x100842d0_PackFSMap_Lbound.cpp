// The same code as eqgame 0x00566da0 (functions/HashMap/0x00566da0_RedBlackTree_findLowerBoundNodeInRedBlackTree.cpp).
// 0x100842d0 PackFSMap::_Lbound: std::_Tree::_Lbound (the VC6 library; findLowerBoundNodeInRedBlackTree here before), for _pfsMap, the
// map of open pack files.
// The first node whose key is not less than the one given; the end node without one.
#include "PackFSTree.h"

PackFSMapNode* PackFSMap::_Lbound(unsigned int* keyPtr)   // 0x100842d0
{
    std::_Lockit lock;
    PackFSMapNode* node = _Parent(header);
    PackFSMapNode* found = header;
    while (node != _pfsMap_Nil)   // 0x10a4fab8
        if (node->key < *keyPtr)
            node = _Right(node);
        else {
            found = node;
            node = _Left(node);
        }
    return found;
}
