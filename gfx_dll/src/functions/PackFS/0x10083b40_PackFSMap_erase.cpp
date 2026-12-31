// The same code as eqgame 0x00566610 (functions/HashMap/0x00566610_RedBlackTree_clearRedBlackTreeNodes.cpp).
// 0x10083b40 PackFSMap::erase: std::_Tree::erase, from one node to another (the VC6 library; clearRedBlackTreeNodes here before), for
// _pfsMap, the map of open pack files.
// All at once when that is the whole map, else node by node; gives back the end of the range.
#include "PackFSTree.h"
#include "_PackFSData.h"

void __fastcall PackFSMap_Inc(PackFSMapNode** nodeIterator);   // 0x10084730

PackFSMapNode** PackFSMap::erase(PackFSMapNode** result, PackFSMapNode* startNode, PackFSMapNode* endNode)   // 0x10083b40
{
    if (count != 0 && startNode == begin() && endNode == end()) {
        std::_Lockit lock;
        PackFSMapNode* node = _Parent(header);
        {                                       // _Erase 0x10083e00, expanded
            std::_Lockit eraseLock;
            for (PackFSMapNode* next = node; next != _pfsMap_Nil; node = next) {   // 0x10a4fab8
                _Erase(_Right(next));   // 0x10083e00
                next = _Left(next);
                ((PackFSDataShare&)node->value).PackFSDataShare::~PackFSDataShare();   // 0x10085270
                ::operator delete(node);  // 0x100b975d
            }
        }
        _Parent(header) = _pfsMap_Nil;   // 0x10a4fab8
        count = 0;
        _Left(header) = header;
        _Right(header) = header;
        *result = begin();
        return result;
    }

    while (startNode != endNode) {
        PackFSMapNode* node = startNode;
        PackFSMapNode* next;
        PackFSMap_Inc(&startNode);   // 0x10084730
        erase(&next, node);   // 0x10083630
    }
    *result = startNode;
    return result;
}
