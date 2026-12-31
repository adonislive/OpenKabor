// 0x00567620 TreeManagerremoveTreeNode
// x is TWO variables: `replacementNode` (unlink half) and `fx` (fixup half) -- that split put x in
// EDI and the walker in ESI (the original's assignment).
// p->left CSE broken with a shifted pointer alias (orig: cmp edi,[eax] + a re-load in the else).
// Source shape: no `goto SHARED` at all -- the one-child arm is the THEN, the two-child body is
// the ELSE, and both of the two-child early exits FALL OUT of the else into SHARED.

extern "C" {
    extern void* g_0x0080996c;            // nil node sentinel (defined in HashMap_data.cpp)
}

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
typedef std::_Lockit FCLock;

struct Node {
    Node* links[3];
    char  value[0x10]; // +0xc .. +0x1c
    int   color;       // +0x1c
};

struct TreeNode;   // the definer's parameter type (0x00566820)
void __fastcall TreeNode_getNextNodeInTree(TreeNode** it);   // the definer's declaration (?TreeNode_getNextNodeInTree@@YIXPAPAUTreeNode@@@Z, 0x00566820 TreeNode_getNextNodeInTree)

#define NIL ((Node*)g_0x0080996c)



struct TreeManager {
    int   field0;      // +0
    Node* header;      // +4
    int   field8;      // +8
    int   count;       // +0xc
    Node** removeTreeNode(Node** resultBuffer, Node* nodeToRemove);   // 0x00567620
    __forceinline void setLmost(Node* n) { header->links[0] = n; }
    __forceinline Node* minNodeM(Node* x)
    {
        FCLock lock;
        while (x->links[0] != NIL) x = x->links[0];
        return x;
    }
};

#define ROTATE_LEFT(X)                                              \
{                                                                   \
    FCLock lock;                                                    \
    Node* y = (X)->links[2];                                        \
    (X)->links[2] = y->links[0];                                    \
    if (y->links[0] != NIL) y->links[0]->links[1] = (X);            \
    y->links[1] = (X)->links[1];                                    \
    Node* hh = this->header; if ((X) == hh->links[1]) hh->links[1] = y;  \
    else if ((X) == (X)->links[1]->links[0]) (X)->links[1]->links[0] = y; \
    else (X)->links[1]->links[2] = y;                               \
    y->links[0] = (X);                                              \
    (X)->links[1] = y;                                              \
}

#define ROTATE_RIGHT(X)                                             \
{                                                                   \
    FCLock lock;                                                    \
    Node* y = (X)->links[0];                                        \
    (X)->links[0] = y->links[2];                                    \
    if (y->links[2] != NIL) y->links[2]->links[1] = (X);            \
    y->links[1] = (X)->links[1];                                    \
    Node* hh = this->header; if ((X) == hh->links[1]) hh->links[1] = y;  \
    else if ((X) == (X)->links[1]->links[2]) (X)->links[1]->links[2] = y; \
    else (X)->links[1]->links[0] = y;                               \
    y->links[2] = (X);                                              \
    (X)->links[1] = y;                                              \
}

static __forceinline void setLmostFn(TreeManager* m, Node* n)
{
    m->header->links[0] = n;
}

#pragma optimize("t", on)
static __forceinline Node* minNode(Node* x)
{
    FCLock lock;
    while (x->links[0] != NIL) x = x->links[0];
    return x;
}

static __forceinline Node* maxNode(Node* x)
{
    FCLock lock;
    while (x->links[2] != NIL) x = x->links[2];
    return x;
}

Node** TreeManager::removeTreeNode(Node** resultBuffer, Node* nodeToRemove)   // 0x00567620
{
    Node* nodeA;
    Node* tmpc;
    Node* fx;
    Node* node;
    Node* nodeB;
    Node* replacementNode;
    Node* currentNode = nodeToRemove;
    TreeNode_getNextNodeInTree((TreeNode**)&nodeToRemove);   // 0x00566820 (the definer's fastcall free function, &iter in ECX as before)
    Node* nodeToDelete = currentNode;

    FCLock lock1;

    replacementNode = currentNode->links[0];
    if (replacementNode == NIL) {
        replacementNode = currentNode->links[2];
    } else {
        node = currentNode->links[2];
        if (node != NIL) {
            {
                FCLock lock3;
                while (node->links[0] != NIL) {
                    node = node->links[0];
                }
            }
            replacementNode = node->links[2];
            nodeToDelete = node;
            if (node != currentNode) {
                currentNode->links[0]->links[1] = node;
                node->links[0] = currentNode->links[0];
                if (node == currentNode->links[2]) {
                    replacementNode->links[1] = node;
                } else {
                    replacementNode->links[1] = node->links[1];
                    tmpc = node->links[1];
                    tmpc->links[0] = replacementNode;
                    node->links[2] = currentNode->links[2];
                    currentNode->links[2]->links[1] = node;
                }
                if (this->header->links[1] == currentNode) {
                    this->header->links[1] = node;
                } else if (currentNode->links[1]->links[0] == currentNode) {
                    currentNode->links[1]->links[0] = node;
                } else {
                    currentNode->links[1]->links[2] = node;
                }
                nodeToDelete = currentNode;
                node->links[1] = currentNode->links[1];
                {
                    int t1 = node->color;
                    node->color = currentNode->color;
                    currentNode->color = t1;
                }
                goto LAB_dc;
            }
        }
    }
    replacementNode->links[1] = nodeToDelete->links[1];
    nodeB = this->header;
    if (nodeB->links[1] == currentNode) {
        nodeB->links[1] = replacementNode;
    } else {
        fx = currentNode->links[1];
        if (fx->links[0] == currentNode) fx->links[0] = replacementNode;
        else fx->links[2] = replacementNode;
    }
    if (this->header->links[0] == currentNode) {
        if (currentNode->links[2] == NIL) {
            this->header->links[0] = currentNode->links[1];
        } else {
            node = replacementNode;
            {
                FCLock lock4;
                while (node->links[0] != NIL) node = node->links[0];
            }
            nodeB = this->header;
            nodeB->links[0] = node;
        }
    }
    nodeA = this->header;
    if (nodeA->links[2] == currentNode) {
        if (currentNode->links[0] == NIL) {
            nodeA->links[2] = currentNode->links[1];
        } else {
            node = replacementNode;
            {
                FCLock lock2;
                while (node->links[2] != NIL) {
                    node = node->links[2];
                }
            }
            this->header->links[2] = node;
        }
    }
LAB_dc:
    if (nodeToDelete->color == 1) {
        fx = replacementNode;
        while (fx != this->header->links[1] && fx->color == 1) {
            {
                node = fx->links[1];
                if (fx == node->links[0]) {
                    node = node->links[2];
                    if (node->color == 0) {
                        node->color = 1;
                        fx->links[1]->color = 0;
                        nodeA = fx->links[1];
                        ROTATE_LEFT(nodeA);
                        node = fx->links[1]->links[2];
                    }
                    if (node->links[0]->color != 1 || node->links[2]->color != 1) {
                        if (node->links[2]->color == 1) {
                            node->links[0]->color = 1;
                            node->color = 0;
                            ROTATE_RIGHT(node);
                            node = fx->links[1]->links[2];
                        }
                        node->color = fx->links[1]->color;
                        fx->links[1]->color = 1;
                        node->links[2]->color = 1;
                        nodeA = fx->links[1];
                        ROTATE_LEFT(nodeA);
                        goto FIXUP_DONE;
                    }
                    node->color = 0;
                    fx = fx->links[1];
                } else {
                    Node** q = node->links + 1;
                    node = q[-1];
                    if (node->color == 0) {
                        node->color = 1;
                        fx->links[1]->color = 0;
                        nodeA = fx->links[1];
                        ROTATE_RIGHT(nodeA);
                        nodeB = fx->links[1];
                        node = nodeB->links[0];
                    }
                    if (node->links[2]->color != 1 || node->links[0]->color != 1) {
                        if (node->links[0]->color == 1) {
                            node->links[2]->color = 1;
                            node->color = 0;
                            ROTATE_LEFT(node);
                            node = fx->links[1]->links[0];
                        }
                        nodeB = fx->links[1];
                        node->color = nodeB->color;
                        fx->links[1]->color = 1;
                        node->links[0]->color = 1;
                        node = fx->links[1];
                        ROTATE_RIGHT(node);
                        goto FIXUP_DONE;
                    }
                    node->color = 0;
                    fx = fx->links[1];
                }
            }
        }
FIXUP_DONE:
        fx->color = 1;
    }

    ::operator delete(nodeToDelete);  // 0x005c63b3
    this->count = this->count - 1;
    *resultBuffer = nodeToRemove;
    return resultBuffer;
}
#pragma optimize("", on)
