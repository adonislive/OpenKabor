// 0x00566820 TreeNode_getNextNodeInTree. Source shape: the model of 0x00567200 RedBlackTree_advanceIterator:
// __fastcall(TreeNode** nodeIterator), node = *nodeIterator, volatile barrier in the else.
// The pointer-param model makes the volatile force node=EAX + the right else without the this/x swap.
// Only the sentinel differs: 0x0080996c here, 0x00809960 there.

struct TreeNode {
    TreeNode* left;    // +0
    TreeNode* parent;  // +4
    TreeNode* right;   // +8
};

extern "C" TreeNode* g_0x0080996c;  // NIL sentinel pointer

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
struct LockCtx {   // the slot a std::_Lockit is built in (explicit ctor / dtor calls below)
    int pad;
};


#pragma optimize("t", on)
void __fastcall TreeNode_getNextNodeInTree(TreeNode** nodeIterator)   // 0x00566820
{
    std::_Lockit lock1;   // (placement): the real class directly, so the unwind funclet calls ~_Lockit 0x005d802c as the original's does
    TreeNode* rightChild = (*nodeIterator)->right;
    if (rightChild != g_0x0080996c) {
        LockCtx cs2;
        ((std::_Lockit*)&cs2)->_Lockit::_Lockit();  // 0x005d7f90
        while (rightChild->left != g_0x0080996c) {
            rightChild = rightChild->left;
        }
        ((std::_Lockit*)&cs2)->~_Lockit();  // 0x005d802c
        *nodeIterator = rightChild;
    } else {
        TreeNode* parent = (*nodeIterator)->parent;
        if (*(TreeNode* volatile*)nodeIterator == parent->right) {
            do {
                *nodeIterator = parent;
                parent = parent->parent;
            } while (*nodeIterator == parent->right);
        }
        if ((*nodeIterator)->right != parent) {
            *nodeIterator = parent;
        }
    }
}
#pragma optimize("", on)
