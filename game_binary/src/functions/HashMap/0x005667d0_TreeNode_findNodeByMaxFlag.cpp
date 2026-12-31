// 0x005667d0 TreeNode_findNodeByMaxFlag
// Faithful VC6 STL set::find reconstruction:
//   iterator : const_iterator : _Bidit ; explicit iterator(_Nodeptr).
//   find = ternary (cond ? end() : _Where) -- the actual Dinkumware source.

struct TreeNode;
typedef TreeNode* _Nodeptr;

struct _Bidit {
};

struct const_iterator : public _Bidit {
    _Nodeptr _Ptr;
    const_iterator() {}
    const_iterator(_Nodeptr _P) : _Ptr(_P) {}
    bool operator==(const const_iterator& _X) const { return _Ptr == _X._Ptr; }
    bool operator!=(const const_iterator& _X) const { return _Ptr != _X._Ptr; }
};

struct iterator : public const_iterator {
    iterator() {}
    iterator(_Nodeptr _P) : const_iterator(_P) {}
};

struct Node_RB;
struct RBTree_t {   // definer's declaration (?findNodeWithMaxFlagLessThanValue@RBTree_t@@QAEPAUNode_RB@@PAI@Z, lower_bound)
    Node_RB* findNodeWithMaxFlagLessThanValue(unsigned int* keyPtr);   // 0x005671b0
};

struct TreeNode {
    TreeNode* left;        // +0x00
    TreeNode* sentinel;    // +0x04
    TreeNode* right;       // +0x08
    unsigned int flag;     // +0x0C

    iterator end() { return iterator(sentinel); }
    iterator findNodeByMaxFlag(unsigned int* flagValue);   // 0x005667d0
};

#pragma optimize("t", on)
iterator TreeNode::findNodeByMaxFlag(unsigned int* flagValue)   // 0x005667d0
{
    iterator _Where = iterator((TreeNode*)((RBTree_t*)this)->findNodeWithMaxFlagLessThanValue(flagValue));   // 0x005671b0
    return (_Where == end() || *flagValue < _Where._Ptr->flag) ? end() : _Where;
}
#pragma optimize("", on)
