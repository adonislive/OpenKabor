// The same code as eqgame 0x005671b0 (functions/HashMap/0x005671b0_TreeNode_findNodeWithMaxFlagLessThanValue.cpp).
// 0x100846e0 _FileMap::_Lbound: std::_Tree::_Lbound (the VC6 library; findNodeWithMaxFlagLessThanValue here before), for _FileMap, the
// map of the files in a pack.
// The first node whose key is not less than the one given; the end node without one.
#include "FileMap.h"

FileMapNode* _FileMap::_Lbound(unsigned int* keyPtr)   // 0x100846e0
{
    std::_Lockit lock;
    FileMapNode* node = _Parent(header);
    FileMapNode* found = header;
    while (node != _FileMap_Nil)   // 0x10a4fac4
        if (node->key < *keyPtr)
            node = _Right(node);
        else {
            found = node;
            node = _Left(node);
        }
    return found;
}
