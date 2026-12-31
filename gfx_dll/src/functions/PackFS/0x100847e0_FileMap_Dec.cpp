// The same code as eqgame 0x005672b0 (functions/HashMap/0x005672b0_TreeNode_GetPreviousNodeInTree.cpp).
// 0x100847e0 _FileMap_Dec: std::_Tree::const_iterator::_Dec, to the node before (the VC6 library; TreeNode_GetPreviousNodeInTree here
// before), for _FileMap, the map of the files in a pack.
#include "FileMap.h"

static inline FileMapNode* _Max(FileMapNode* node)   // the library's: the last node of those from this one down
{
    std::_Lockit lock;
    while (_Right(node) != _FileMap_Nil)   // 0x10a4fac4
        node = _Right(node);
    return node;
}

void __fastcall _FileMap_Dec(FileMapNode** nodeIterator)   // 0x100847e0
{
    std::_Lockit lock;
    if (_Color(*nodeIterator) == 0 && _Parent(_Parent(*nodeIterator)) == *nodeIterator)     // the end node
        *nodeIterator = _Right(*nodeIterator);
    else if (_Left(*nodeIterator) != _FileMap_Nil)   // 0x10a4fac4
        *nodeIterator = _Max(_Left(*nodeIterator));
    else {
        FileMapNode* parent;
        while (*nodeIterator == _Left(parent = _Parent(*nodeIterator)))
            *nodeIterator = parent;
        *nodeIterator = parent;
    }
}
