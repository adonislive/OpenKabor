// The same code as eqgame 0x005668d0 (functions/HashMap/0x005668d0_TreeNode_recursiveDeleteTreeNode.cpp).
// 0x10083e00 PackFSMap::_Erase: std::_Tree::_Erase (the VC6 library; recursiveDeleteTreeNode here before), for _pfsMap, the map of
// open pack files.
// Frees a node and all below it.
#include "PackFSTree.h"

void PackFSMap::_Erase(PackFSMapNode* rootNode)   // 0x10083e00
{
    std::_Lockit lock;
    for (PackFSMapNode* node = rootNode; node != _pfsMap_Nil; rootNode = node) {   // 0x10a4fab8
        _Erase(_Right(node));   // 0x10083e00
        node = _Left(node);
        rootNode->value.Share<_PackFSData>::~Share();
        ::operator delete(rootNode);  // 0x100b975d
    }
}
