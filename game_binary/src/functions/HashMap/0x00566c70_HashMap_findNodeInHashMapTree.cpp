// 0x00566c70 HashMap_findNodeInHashMapTree
struct Node {
    Node* left;        // +0x00
    Node* parent;      // +0x04
    Node* right;       // +0x08
    unsigned int key;  // +0x0C
};

extern "C" Node* g_0x0080996c;  // sentinel pointer

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
struct HMLock {   // the slot a std::_Lockit is built in (explicit ctor / dtor calls below)
    int field0;
};

struct ResultPair {
    Node* first;
    bool second;
};

struct HMData {
    int cs_field;   // +0x00
    Node* node;     // +0x04
    char active;    // +0x08

    ResultPair findNodeInHashMapTree(unsigned int* keyPtr);   // 0x00566c70
};
class HashMap {   // definer's declaration (?insertNodeIntoRedBlackTree@HashMap@@QAEPAHPAHH0PAI@Z, HashMap.h)
public:
    int* insertNodeIntoRedBlackTree(int*, int, int*, unsigned int*);   // 0x00566eb0
};

struct Node;
void __fastcall TreeNode_GetPreviousNodeInTree(Node** iter);   // definer's C++ declaration; 0x005672b0

#pragma optimize("t", on)
ResultPair HMData::findNodeInHashMapTree(unsigned int* keyPtr)   // 0x00566c70
{
    Node* h = node;
    Node* trynode = h->parent;
    Node* wherenode = h;
    bool wasLess = true;

    HMLock lk;
    ((std::_Lockit*)&lk)->_Lockit::_Lockit();  // 0x005d7f90

    if (trynode != g_0x0080996c) {
        unsigned int key = *keyPtr;
        do {
            wherenode = trynode;
            wasLess = (key < trynode->key);
            if (wasLess) trynode = trynode->left;
            else         trynode = trynode->right;
        } while (trynode != g_0x0080996c);
    }

    ((std::_Lockit*)&lk)->~_Lockit();  // 0x005d802c

    if (active != 0) {
        Node* node2;
        ResultPair r;
        r.first = *(((HashMap*)this)->*(Node** (HashMap::*)(Node**, Node*, Node*, unsigned int*))&HashMap::insertNodeIntoRedBlackTree)(&node2, trynode, wherenode, keyPtr);   // 0x00566eb0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        r.second = true;
        return r;
    }

    Node* prev = wherenode;
    if (wasLess) {
        if (wherenode == node->left) {
            Node* node2;
            ResultPair r;
            r.first = *(((HashMap*)this)->*(Node** (HashMap::*)(Node**, Node*, Node*, unsigned int*))&HashMap::insertNodeIntoRedBlackTree)(&node2, trynode, wherenode, keyPtr);   // 0x00566eb0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
            r.second = true;
            return r;
        }
        TreeNode_GetPreviousNodeInTree(&prev);   // 0x005672b0
    }

    if (prev->key < *keyPtr) {
        Node* node2;
        Node** ret = (((HashMap*)this)->*(Node** (HashMap::*)(Node**, Node*, Node*, unsigned int*))&HashMap::insertNodeIntoRedBlackTree)(&node2, trynode, wherenode, keyPtr);   // 0x00566eb0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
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
