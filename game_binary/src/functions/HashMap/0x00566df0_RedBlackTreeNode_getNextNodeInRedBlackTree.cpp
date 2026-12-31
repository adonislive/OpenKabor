struct RBNode {
    RBNode* left;     // +0
    RBNode* parent;   // +4
    RBNode* right;    // +8
    int field_c;      // +c
    int field_10;     // +10
    int flag14;       // +14
};

extern "C" RBNode* g_0x00809960;

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
struct LockCtx {   // the slot a std::_Lockit is built in (explicit ctor / dtor calls below)
    int pad;
};


#pragma optimize("t", on)
void __fastcall RedBlackTreeNode_getNextNodeInRedBlackTree(RBNode** nodePtr)   // 0x00566df0
{
    std::_Lockit lock1;   // (placement): the real class directly, so the unwind funclet calls ~_Lockit 0x005d802c as the original's does
    if ((*nodePtr)->flag14 == 0 && (*nodePtr)->parent->parent == (*nodePtr)) {
        *nodePtr = (*nodePtr)->right;
    } else {
        if ((*nodePtr)->left != g_0x00809960) {
            RBNode* node = (*nodePtr)->left;
            LockCtx cs2;
            ((std::_Lockit*)&cs2)->_Lockit::_Lockit();  // 0x005d7f90
            while (node->right != g_0x00809960) {
                node = node->right;
            }
            ((std::_Lockit*)&cs2)->~_Lockit();  // 0x005d802c
            *nodePtr = node;
        } else {
            RBNode* cur = *nodePtr;
            RBNode* parent = cur->parent;
            if (*(RBNode* volatile*)nodePtr == parent->left) {
                do {
                    *nodePtr = parent;
                    parent = parent->parent;
                } while (*nodePtr == parent->left);
            }
            *nodePtr = parent;
        }
    }
}
#pragma optimize("", on)
