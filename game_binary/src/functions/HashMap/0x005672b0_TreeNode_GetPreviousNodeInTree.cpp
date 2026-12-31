// Source shape: no cur local -- inline (*iter) everywhere -> a different EAX/held allocation
struct Node { Node* left; Node* parent; Node* next; int pad[4]; int flag; };
extern "C" Node* g_0x0080996c;
namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
struct LockCtx {   // the slot a std::_Lockit is built in (explicit ctor / dtor calls below)
    int pad;
};

#pragma optimize("t", on)
void __fastcall TreeNode_GetPreviousNodeInTree(Node** iter)   // 0x005672b0
{
    std::_Lockit lock1;   // (placement): the real class directly, so the unwind funclet calls ~_Lockit 0x005d802c as the original's does
    if ((*iter)->flag == 0 && (*iter)->parent->parent == (*iter)) {
        *iter = (*iter)->next;
    } else {
        if ((*iter)->left != g_0x0080996c) {
            Node* leftChild = (*iter)->left;
            LockCtx cs2;
            ((std::_Lockit*)&cs2)->_Lockit::_Lockit();  // 0x005d7f90
            while (leftChild->next != g_0x0080996c) leftChild = leftChild->next;
            ((std::_Lockit*)&cs2)->~_Lockit();  // 0x005d802c
            *iter = leftChild;
        } else {
            Node* cur = *iter;
            Node* parent = cur->parent;
            if (*(Node* volatile*)iter == parent->left) {
                do { *iter = parent; parent = parent->parent; } while (*iter == parent->left);
            }
            *iter = parent;
        }
    }
}
#pragma optimize("", on)
