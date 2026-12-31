// The same code as eqgame 0x00565fd0 (functions/HashMap/0x00565fd0_findNodeInRedBlackTree.cpp).
// 0x10083500 PackFSMap::insert: std::_Tree::insert (the VC6 library; findNodeInRedBlackTree here before), for _pfsMap, the map of open
// pack files.
// Gives back the node of the key and whether the pair is new; a key that is there already keeps its value.
// The library has one line for each return; written so, the code is another one, as far as tried. `ret` belongs to that too.
#include "PackFSTree.h"

struct ResultPair {     // std::pair<iterator, bool>
    PackFSMapNode* first;
    bool second;
};

void __fastcall PackFSMap_Dec(PackFSMapNode** nodeIterator);   // 0x10084320

ResultPair PackFSMap::insert(unsigned int* keyPtr)   // 0x10083500
{
    PackFSMapNode* trynode = _Parent(header);
    PackFSMapNode* wherenode = header;
    bool addleft = true;
    {
        std::_Lockit lock;
        while (trynode != _pfsMap_Nil) {   // 0x10a4fab8
            wherenode = trynode;
            addleft = *keyPtr < trynode->key;
            trynode = addleft ? _Left(trynode) : _Right(trynode);
        }
    }

    if (multi) {
        PackFSMapNode* node;
        ResultPair r;
        r.first = *_Insert(&node, trynode, wherenode, keyPtr);   // 0x10083ea0
        r.second = true;
        return r;
    }

    PackFSMapNode* prev = wherenode;
    if (addleft) {
        if (wherenode == _Left(header)) {
            PackFSMapNode* node;
            ResultPair r;
            r.first = *_Insert(&node, trynode, wherenode, keyPtr);   // 0x10083ea0
            r.second = true;
            return r;
        }
        PackFSMap_Dec(&prev);   // 0x10084320
    }

    if (prev->key < *keyPtr) {
        PackFSMapNode* node;
        PackFSMapNode** ret = _Insert(&node, trynode, wherenode, keyPtr);   // 0x10083ea0
        ResultPair r;
        r.first = *ret;
        r.second = true;
        return r;
    }

    ResultPair r;
    r.first = prev;
    r.second = false;
    return r;
}
