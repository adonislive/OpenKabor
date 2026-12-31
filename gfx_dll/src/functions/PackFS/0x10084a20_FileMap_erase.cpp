// The same code as eqgame 0x005674f0 (functions/SharedPointer/0x005674f0_TreeManager_clearTreeNodes.cpp).
// 0x10084a20 _FileMap::erase: std::_Tree::erase, from one node to another (the VC6 library; clearTreeNodes here before), for _FileMap,
// the map of the files in a pack.
// All at once when that is the whole map, else node by node; gives back the end of the range.
#include "FileMap.h"

void __fastcall _FileMap_Inc(FileMapNode** nodeIterator);   // 0x10083d50

FileMapNode** _FileMap::erase(FileMapNode** result, FileMapNode* startNode, FileMapNode* endNode)   // 0x10084a20
{
    if (count != 0 && startNode == begin() && endNode == end()) {
        std::_Lockit lock;
        FileMapNode* node = _Parent(header);
        {                                       // _Erase 0x10085070, expanded
            std::_Lockit eraseLock;
            for (FileMapNode* next = node; next != _FileMap_Nil; node = next) {   // 0x10a4fac4
                _Erase(_Right(next));   // 0x10085070
                next = _Left(next);
                ::operator delete(node);  // 0x100b975d
            }
        }
        _Parent(header) = _FileMap_Nil;   // 0x10a4fac4
        count = 0;
        _Left(header) = header;
        _Right(header) = header;
        *result = begin();
        return result;
    }

    while (startNode != endNode) {
        FileMapNode* node = startNode;
        FileMapNode* next;
        _FileMap_Inc(&startNode);   // 0x10083d50
        erase(&next, node);   // 0x10084b50
    }
    *result = startNode;
    return result;
}
