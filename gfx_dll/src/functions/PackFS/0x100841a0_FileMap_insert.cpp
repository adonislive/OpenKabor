// The same code as eqgame 0x00566c70 (functions/HashMap/0x00566c70_HashMap_findNodeInHashMapTree.cpp).
// 0x100841a0 _FileMap::insert: std::_Tree::insert (the VC6 library; findNodeInHashMapTree here before), for _FileMap, the map of the
// files in a pack.
// Gives back the node of the key and whether the pair is new; a key that is there already keeps its value.
// The library has one line for each return; written so, the code is another one, as far as tried. `ret` belongs to that too.
#include "FileMap.h"

struct ResultPair {     // std::pair<iterator, bool>
    FileMapNode* first;
    bool second;
};

void __fastcall _FileMap_Dec(FileMapNode** nodeIterator);   // 0x100847e0

ResultPair _FileMap::insert(unsigned int* keyPtr)   // 0x100841a0
{
    FileMapNode* trynode = _Parent(header);
    FileMapNode* wherenode = header;
    bool addleft = true;
    {
        std::_Lockit lock;
        while (trynode != _FileMap_Nil) {   // 0x10a4fac4
            wherenode = trynode;
            addleft = *keyPtr < trynode->key;
            trynode = addleft ? _Left(trynode) : _Right(trynode);
        }
    }

    if (multi) {
        FileMapNode* node;
        ResultPair r;
        r.first = *_Insert(&node, trynode, wherenode, keyPtr);   // 0x100843e0
        r.second = true;
        return r;
    }

    FileMapNode* prev = wherenode;
    if (addleft) {
        if (wherenode == _Left(header)) {
            FileMapNode* node;
            ResultPair r;
            r.first = *_Insert(&node, trynode, wherenode, keyPtr);   // 0x100843e0
            r.second = true;
            return r;
        }
        _FileMap_Dec(&prev);   // 0x100847e0
    }

    if (prev->key < *keyPtr) {
        FileMapNode* node;
        FileMapNode** ret = _Insert(&node, trynode, wherenode, keyPtr);   // 0x100843e0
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
