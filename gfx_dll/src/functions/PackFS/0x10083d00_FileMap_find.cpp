// The same code as eqgame 0x005667d0 (functions/HashMap/0x005667d0_TreeNode_findNodeByMaxFlag.cpp).
// 0x10083d00 _FileMap::find: std::_Tree::find (the VC6 library; findNodeByMaxFlag here before), for _FileMap, the map of the files in
// a pack.
// The end node when the key is not there.
#include "FileMap.h"

struct iterator {
    FileMapNode* _Ptr;
    iterator() {}
    iterator(FileMapNode* node) : _Ptr(node) {}
    bool operator==(const iterator& other) const { return _Ptr == other._Ptr; }
};

iterator _FileMap::find(unsigned int* keyPtr)   // 0x10083d00
{
    iterator place = iterator(_Lbound(keyPtr));   // 0x100846e0
    return (place == iterator(end()) || *keyPtr < place._Ptr->key) ? iterator(end()) : place;
}
