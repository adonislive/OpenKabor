// The same code as eqgame 0x00567b40 (functions/SharedPointer/0x00567b40_TreeNode_freeTreeNodeRecursive.cpp).
// 0x10085070 _FileMap::_Erase: std::_Tree::_Erase (the VC6 library; freeTreeNodeRecursive here before), for _FileMap, the map of the
// files in a pack.
// Frees a node and all below it.
#include "FileMap.h"

void _FileMap::_Erase(FileMapNode* rootNode)   // 0x10085070
{
    std::_Lockit lock;
    for (FileMapNode* node = rootNode; node != _FileMap_Nil; rootNode = node) {   // 0x10a4fac4
        _Erase(_Right(node));   // 0x10085070
        node = _Left(node);
        ::operator delete(rootNode);  // 0x100b975d
    }
}
