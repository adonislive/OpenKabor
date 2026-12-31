// The same code as eqgame 0x00566750 (functions/HashMap/0x00566750_RedBlackTree_findNodeInRedBlackTree.cpp).
// 0x10083c80 PackFSMap::find: std::_Tree::find (the VC6 library; findNode here before), for _pfsMap, the map of open pack files.
// The end node when the key is not there.
#include "PackFSTree.h"

struct iterator {
    PackFSMapNode* _Ptr;
    iterator() {}
    iterator(PackFSMapNode* node) : _Ptr(node) {}
    bool operator==(const iterator& other) const { return _Ptr == other._Ptr; }
};

iterator PackFSMap::find(unsigned int* keyPtr)   // 0x10083c80
{
    iterator place = iterator(_Lbound(keyPtr));   // 0x100842d0
    return (place == iterator(end()) || *keyPtr < place._Ptr->key) ? iterator(end()) : place;
}
