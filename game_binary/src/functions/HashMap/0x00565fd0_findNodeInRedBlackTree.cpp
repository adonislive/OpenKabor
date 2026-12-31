
// 0x00565fd0 RedBlackTree::findNodeInRedBlackTree
// Source shape: a Node_RB** ret intermediate controls the deref scheduling

struct Node_RB {
    Node_RB* left;     // +0x00
    Node_RB* parent;   // +0x04
    Node_RB* right;    // +0x08
    unsigned int key;  // +0x0C
};

extern "C" Node_RB* g_0x00809960;

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
struct CS_t {   // the slot the std::_Lockit is built in (explicit ctor / dtor calls below)
    int handle;
};

struct ResultPair {
    Node_RB* first;
    bool second;
};

struct RBTree_t {
    int cs_field;
    Node_RB* header;
    char multi;

    ResultPair findNodeInRedBlackTree(unsigned int* keyPtr);   // 0x00565fd0
};

struct Node;
struct RedBlackTree {   // the definer's declaration (?insertNode@RedBlackTree@@QAEPAPAUNode@@PAPAU2@HPAU2@PAI@Z, 0x00566970)
    Node** insertNode(Node** outNodePtr, int nullNodeIndicator, Node* parentNode, unsigned int* keyValue);   // 0x00566970
};
typedef Node_RB** (RedBlackTree::*insertHelper_c)(Node_RB**, Node_RB*, Node_RB*, unsigned int*);   // called with this file's node types
struct RBNode;
void __fastcall RedBlackTreeNode_getNextNodeInRedBlackTree(RBNode** nodePtr);   // 0x00566df0: the definer's C++ fastcall name

#pragma optimize("t", on)
ResultPair RBTree_t::findNodeInRedBlackTree(unsigned int* keyPtr) {   // 0x00565fd0
    Node_RB* h = header;
    Node_RB* trynode = h->parent;
    Node_RB* wherenode = h;
    bool addleft = true;

    CS_t lock;
    ((std::_Lockit*)&lock)->_Lockit::_Lockit();  // 0x005d7f90

    if (trynode != g_0x00809960) {
        unsigned int val = *keyPtr;
        do {
            wherenode = trynode;
            addleft = (val < trynode->key);
            if (addleft) trynode = trynode->left;
            else         trynode = trynode->right;
        } while (trynode != g_0x00809960);
    }

    ((std::_Lockit*)&lock)->~_Lockit();  // 0x005d802c

    if (multi != 0) {
        Node_RB* node;
        ResultPair r;
        r.first = *(((RedBlackTree*)this)->*(insertHelper_c)&RedBlackTree::insertNode)(&node, trynode, wherenode, keyPtr);   // 0x00566970; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        r.second = true;
        return r;
    }

    Node_RB* prev = wherenode;
    if (addleft) {
        if (wherenode == header->left) {
            Node_RB* node;
            ResultPair r;
            r.first = *(((RedBlackTree*)this)->*(insertHelper_c)&RedBlackTree::insertNode)(&node, trynode, wherenode, keyPtr);   // 0x00566970; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
            r.second = true;
            return r;
        }
        RedBlackTreeNode_getNextNodeInRedBlackTree((RBNode**)&prev);   // 0x00566df0
    }

    if (prev->key < *keyPtr) {
        Node_RB* node;
        Node_RB** ret = (((RedBlackTree*)this)->*(insertHelper_c)&RedBlackTree::insertNode)(&node, trynode, wherenode, keyPtr);   // 0x00566970; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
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
#pragma optimize("", on)
