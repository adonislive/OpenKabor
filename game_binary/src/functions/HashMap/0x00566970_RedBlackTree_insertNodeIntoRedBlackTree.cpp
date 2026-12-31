// 0x00566970 RedBlackTree_insertNodeIntoRedBlackTree
// Source shape: the condition<->else CSE of grandparent->left is broken WITHOUT volatile, by
//      two different expression FORMS: the condition uses the named `grandparent->left`,
//      the else the inline `parentNodeCopy->parent->parent->left`: a condition memory
//      operand + a fresh else load, with a clean (non-tainted) uncle->color.
extern "C" {
    void  copyKeyAndAddRef(void* dest, void* src);    // 0x00567d60
    extern void* g_0x00809960;                           // nil node sentinel (defined in HashMap_data.cpp)
}

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
typedef std::_Lockit FCLock;

struct Node {
    Node* left;        // +0
    Node* parent;      // +4
    Node* right;       // +8
    unsigned int key;  // +0xc
    int pad10;         // +0x10
    int color;         // +0x14
};

struct RedBlackTree {
    int field0;        // +0
    Node* header;      // +4
    int field8;        // +8
    int count;         // +0xc
    void rotateLeft(Node* x);
    void rotateRight(Node* x);
    Node** insertNode(Node** outNodePtr, int nullNodeIndicator, Node* parentNode, unsigned int* keyValue);   // 0x00566970
};

#pragma optimize("t", on)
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

Node** RedBlackTree::insertNode(Node** outNodePtr, int nullNodeIndicator, Node* parentNode, unsigned int* keyValue)   // 0x00566970
{
    FCLock lock;

    Node* newNode = (Node*)::operator new(0x18);  // 0x005c675d
    Node* parentNodeCopy = parentNode;
    unsigned int* keyValueCopy = keyValue;

    newNode->parent = parentNode;
    newNode->color = 0;
    newNode->left = (Node*)g_0x00809960;
    newNode->right = (Node*)g_0x00809960;
    copyKeyAndAddRef(&newNode->key, keyValue);   // 0x00567d60
    this->count = this->count + 1;

    if ((parentNodeCopy == this->header) || (nullNodeIndicator != (int)g_0x00809960) ||
        (*keyValueCopy < parentNodeCopy->key)) {
        parentNodeCopy->left = newNode;
        if (parentNodeCopy == this->header) {
            this->header->parent = newNode;
            this->header->right = newNode;
        } else if (parentNodeCopy == this->header->left) {
            this->header->left = newNode;
        }
    } else {
        parentNodeCopy->right = newNode;
        if (parentNodeCopy == this->header->right) {
            this->header->right = newNode;
        }
    }

    parentNodeCopy = newNode;
    while (parentNodeCopy != this->header->parent && parentNodeCopy->parent->color == 0) {
        Node* grandparent = parentNodeCopy->parent->parent;
        if (parentNodeCopy->parent == grandparent->left) {
            Node* uncleNode = grandparent->right;
            if (uncleNode->color == 0) {
                parentNodeCopy->parent->color = 1;
                uncleNode->color = 1;
                parentNodeCopy->parent->parent->color = 0;
                parentNodeCopy = parentNodeCopy->parent->parent;
            } else {
                if (parentNodeCopy == parentNodeCopy->parent->right) {
                    parentNodeCopy = parentNodeCopy->parent;
                    rotateLeft(parentNodeCopy);
                }
                parentNodeCopy->parent->color = 1;
                parentNodeCopy->parent->parent->color = 0;
                rotateRight(parentNodeCopy->parent->parent);
            }
        } else {
            Node* uncleNode = parentNodeCopy->parent->parent->left;
            if (uncleNode->color == 0) {
                parentNodeCopy->parent->color = 1;
                uncleNode->color = 1;
                parentNodeCopy->parent->parent->color = 0;
                parentNodeCopy = parentNodeCopy->parent->parent;
            } else {
                if (parentNodeCopy == parentNodeCopy->parent->left) {
                    parentNodeCopy = parentNodeCopy->parent;
                    rotateRight(parentNodeCopy);
                }
                parentNodeCopy->parent->color = 1;
                parentNodeCopy->parent->parent->color = 0;
                rotateLeft(parentNodeCopy->parent->parent);
            }
        }
    }

    this->header->parent->color = 1;
    *outNodePtr = newNode;
    return outNodePtr;
}
#pragma optimize("", on)
