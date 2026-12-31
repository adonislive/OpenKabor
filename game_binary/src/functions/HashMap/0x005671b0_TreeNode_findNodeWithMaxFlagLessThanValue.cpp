
// 0x005671b0 TreeNode_findNodeWithMaxFlagLessThanValue
// The same shape as 0x00566da0 RedBlackTree_findLowerBoundNodeInRedBlackTree
// Sentinel: 0x0080996c (0x00566da0 uses 0x00809960)

struct Node_RB {
    Node_RB* left;        // +0x00
    Node_RB* parent;      // +0x04
    Node_RB* right;       // +0x08
    unsigned int key;     // +0x0C
};

extern "C" Node_RB* g_0x0080996c;

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
struct CS_t {   // the slot the std::_Lockit is built in (explicit ctor / dtor calls below)
    int handle;
};

struct RBTree_t {
    int cs_field;
    Node_RB* header;
    Node_RB* findNodeWithMaxFlagLessThanValue(unsigned int* keyPtr);   // 0x005671b0
};

#pragma optimize("t", on)

Node_RB* RBTree_t::findNodeWithMaxFlagLessThanValue(unsigned int* keyPtr)   // 0x005671b0
{
    CS_t lockit;
    ((std::_Lockit*)&lockit)->_Lockit::_Lockit();  // 0x005d7f90

    Node_RB* h = header;
    Node_RB* cur = h->parent;
    Node_RB* result = h;
    Node_RB* nil = g_0x0080996c;

    if (cur != nil) {
        unsigned int searchKey = *keyPtr;
        do {
            if (cur->key < searchKey) {
                cur = cur->right;
            } else {
                result = cur;
                cur = cur->left;
            }
        } while (cur != nil);
    }

    ((std::_Lockit*)&lockit)->~_Lockit();  // 0x005d802c
    return result;
}
