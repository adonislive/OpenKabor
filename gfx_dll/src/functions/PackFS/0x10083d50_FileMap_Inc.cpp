// The same code as eqgame 0x00566820 (functions/HashMap/0x00566820_TreeNode_getNextNodeInTree.cpp).
// 0x10083d50 _FileMap_Inc: std::_Tree::const_iterator::_Inc, to the next node (the VC6 library; TreeNode_getNextNodeInTree here
// before), for _FileMap, the map of the files in a pack.
#include "FileMap.h"

static inline FileMapNode* _Min(FileMapNode* node)   // the library's: the first node of those from this one down
{
    std::_Lockit lock;
    while (_Left(node) != _FileMap_Nil)   // 0x10a4fac4
        node = _Left(node);
    return node;
}

void __fastcall _FileMap_Inc(FileMapNode** nodeIterator)   // 0x10083d50
{
    std::_Lockit lock;
    if (_Right(*nodeIterator) != _FileMap_Nil)   // 0x10a4fac4
        *nodeIterator = _Min(_Right(*nodeIterator));
    else {
        FileMapNode* parent;
        while (*nodeIterator == _Right(parent = _Parent(*nodeIterator)))
            *nodeIterator = parent;
        if (_Right(*nodeIterator) != parent)
            *nodeIterator = parent;
    }
}
