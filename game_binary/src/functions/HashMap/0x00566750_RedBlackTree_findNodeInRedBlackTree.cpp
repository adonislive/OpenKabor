// 0x00566750 RedBlackTree_findNodeInRedBlackTree

struct RBNode {
    RBNode* left;        // +0x00
    RBNode* parent;      // +0x04
    RBNode* right;       // +0x08
    unsigned int key;    // +0x0C
};

struct iterator {
    RBNode* _Ptr;
    iterator() {}
    iterator(RBNode* p) { _Ptr = p; }
    iterator(const iterator& o) { _Ptr = o._Ptr; }
};

struct Node_RB;
struct RBTree_t {   // definer's declaration (?findLowerBoundNodeInRedBlackTree@RBTree_t@@QAEPAUNode_RB@@PAI@Z)
    Node_RB* findLowerBoundNodeInRedBlackTree(unsigned int* keyPtr);   // 0x00566da0
};
struct RedBlackTree {
    int field_0;         // +0x00
    RBNode* header;      // +0x04
    RBNode* findLowerBoundNodeInRedBlackTree(unsigned int* key);   // 0x00566da0
    iterator findNode(unsigned int* key);
};

#pragma optimize("t", on)

iterator RedBlackTree::findNode(unsigned int* key)
{
    iterator it((RBNode*)((RBTree_t*)this)->findLowerBoundNodeInRedBlackTree(key));   // 0x00566da0
    RBNode* end = this->header;
    return (it._Ptr != end && *key >= it._Ptr->key) ? it : iterator(end);
}

#pragma optimize("", on)
