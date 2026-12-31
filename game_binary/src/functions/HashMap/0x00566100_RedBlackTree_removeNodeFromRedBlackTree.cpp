// 0x00566100 RedBlackTree_removeNodeFromRedBlackTree
// SGI STL _Rb_tree_rebalance_for_erase, sentinel-based (nil = g_0x00809960).
// The structs and rotateLeft/rotateRight are 0x00566970's (insertNode), verbatim.
// root = header->parent, leftmost = header->left, rightmost = header->right. 0=red,1=black.
//
// WHY THIS SOURCE LOOKS ODD -- the 4 non-obvious constructs are load-bearing. Do not "clean up".
//
// 1. `*(Node* volatile*)&s->parent = z->parent;`
//    c2 hoists a load above a store when same-base/different-offset (provably non-aliasing),
//    REGARDLESS of source order: it lifted `s->color` ([esi+0x14]) above this store ([esi+4])
//    and sank the `y = z` stack store past the swap. All 4 swap forms (one-temp, reversed,
//    both two-temp) still hoisted. Volatile the STORE = scheduling barrier, identical byte.
//    Volatile the local instead and you pin the whole scheduler.
//
// 2. `Node* q = x->parent; w = q->left;` (and q2) in the RIGHT rebalance case, where the LEFT
//    case uses plain `w = x->parent->right;`. The asymmetry is real: each named local is one
//    tick of c2's global register-stack SEQ.
//
// 3. Every re-read pair stays INLINE (`s->right = z->right; z->right->parent = s;`).
//    A reload of the same expression gets a FRESH register (EAX then ECX == original); adding
//    `Node* zr = z->right;` for read #1 re-classifies read #2 as a new IL node -> it grabs the
//    freed slot0/EAX -> WRONG. Ticks must come from locals NOT on a re-read pair.
//
// 4. `Node* p = x->parent;` used by the CONDITION + if-branch, while the else uses inline
//    `x->parent->left`. Two different expression FORMS deliberately break the condition<->else
//    CSE, giving `cmp edi,[eax]` (folded) + a fresh else load. The same form is in
//    0x00566970's (insertNode) header comment.
//
// The frame (SUB ESP 0x10, not 0x14) follows from the top-level `if (y != z)` factoring,
// not from a lock slot.

struct ValueObj {
    virtual void Destroy(int);   // vtable[0]
    int refCount;                // +4
    void Release() {
        if (--refCount == 0)
            if (this) Destroy(1);
    }
};

extern "C" {
    extern void* g_0x00809960;          // nil sentinel (value = nil node address) (defined in HashMap_data.cpp)
}

struct Node {
    Node* left;        // +0
    Node* parent;      // +4
    Node* right;       // +8
    unsigned int key;  // +0xc
    ValueObj* value;   // +0x10
    int color;         // +0x14
};

struct TreeNode;   // the definer's parameter type (0x00567200)
void __fastcall RedBlackTree_advanceIterator(TreeNode** it);   // the definer's declaration (?RedBlackTree_advanceIterator@@YIXPAPAUTreeNode@@@Z, 0x00567200 advanceIterator, ECX = &it)

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
typedef std::_Lockit FCLock;

struct RedBlackTree {
    int field0;        // +0
    Node* header;      // +4
    int field8;        // +8
    int count;         // +0xc
    void rotateLeft(Node* x);
    void rotateRight(Node* x);
    void* removeNode(void* resultPtr, Node* nodeToRemove);   // 0x00566100
};

#pragma optimize("t", on)

__forceinline Node* rbMinimum(Node* p)
{
    FCLock lock;
    while (p->left != (Node*)g_0x00809960) p = p->left;
    return p;
}

__forceinline Node* rbMaximum(Node* p)
{
    FCLock lock;
    while (p->right != (Node*)g_0x00809960) p = p->right;
    return p;
}

__forceinline void RedBlackTree::rotateLeft(Node* x)
{
    FCLock lock;
    Node* y = x->right;
    x->right = y->left;
    if (y->left != (Node*)g_0x00809960) y->left->parent = x;
    y->parent = x->parent;
    if (x == this->header->parent) this->header->parent = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
}

__forceinline void RedBlackTree::rotateRight(Node* x)
{
    FCLock lock;
    Node* y = x->left;
    x->left = y->right;
    if (y->right != (Node*)g_0x00809960) y->right->parent = x;
    y->parent = x->parent;
    if (x == this->header->parent) this->header->parent = y;
    else if (x == x->parent->right) x->parent->right = y;
    else x->parent->left = y;
    y->right = x;
    x->parent = y;
}

void* RedBlackTree::removeNode(void* resultPtr, Node* nodeToRemove)   // 0x00566100
{
    Node* z = nodeToRemove;
    RedBlackTree_advanceIterator((TreeNode**)&nodeToRemove);   // 0x00567200 (the definer's parameter type, the same pointer)

    Node* y = z;

    FCLock mainLock;

    Node* x;
    if (z->left == (Node*)g_0x00809960) {
        x = z->right;
    } else {
        Node* r = z->right;
        if (r == (Node*)g_0x00809960) {
            x = z->left;
        } else {
            Node* s = rbMinimum(r);
            x = s->right;
            y = s;
            if (s != z) {
                z->left->parent = s;
                s->left = z->left;
                if (s == z->right) {
                    x->parent = s;
                } else {
                    x->parent = s->parent;
                    Node* siblingParent = s->parent;
                    siblingParent->left = x;
                    s->right = z->right;
                    z->right->parent = s;
                }
                if (this->header->parent == z) {
                    this->header->parent = s;
                } else if (z->parent->left == z) {
                    z->parent->left = s;
                } else {
                    z->parent->right = s;
                }
                y = z;
                *(Node* volatile*)&s->parent = z->parent;
                { int c = s->color; s->color = z->color; z->color = c; }
                goto rebalance;
            }
        }
    }

    { Node* yp = y->parent; x->parent = yp; }
    if (this->header->parent == z) {
        this->header->parent = x;
    } else if (z->parent->left == z) {
        z->parent->left = x;
    } else {
        z->parent->right = x;
    }
    if (this->header->left == z) {
        if (z->right == (Node*)g_0x00809960) this->header->left = z->parent;
        else this->header->left = rbMinimum(x);
    }
    if (this->header->right == z) {
        if (z->left == (Node*)g_0x00809960) this->header->right = z->parent;
        else this->header->right = rbMaximum(x);
    }

rebalance:
    if (y->color == 1) {
        while (x != this->header->parent && x->color == 1) {
            Node* p = x->parent;
            if (x == p->left) {
                Node* w = p->right;
                if (w->color == 0) {
                    w->color = 1;
                    x->parent->color = 0;
                    rotateLeft(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == 1 && w->right->color == 1) {
                    w->color = 0;
                    x = x->parent;
                    continue;
                }
                if (w->right->color == 1) {
                    w->left->color = 1;
                    w->color = 0;
                    rotateRight(w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = 1;
                w->right->color = 1;
                rotateLeft(x->parent);
                break;
            }
            {
                Node* w = x->parent->left;
                if (w->color == 0) {
                    w->color = 1;
                    x->parent->color = 0;
                    rotateRight(x->parent);
                    Node* q = x->parent;
                    w = q->left;
                }
                if (w->right->color == 1 && w->left->color == 1) {
                    w->color = 0;
                    x = x->parent;
                    continue;
                }
                if (w->left->color == 1) {
                    w->right->color = 1;
                    w->color = 0;
                    rotateLeft(w);
                    Node* q2 = x->parent;
                    w = q2->left;
                }
                w->color = x->parent->color;
                x->parent->color = 1;
                w->left->color = 1;
                rotateRight(x->parent);
                break;
            }
        }
        x->color = 1;
    }

    if (y->value) y->value->Release();
    ::operator delete(y);  // 0x005c63b3
    this->count = this->count - 1;
    *(Node**)resultPtr = nodeToRemove;
    return resultPtr;
}
