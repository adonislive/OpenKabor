#include "SharedPointer.h"
struct Node;
struct TreeNode { void recursiveDeleteTreeNode(TreeNode* currentNode); };   // 0x005668d0; definer's declaration (?recursiveDeleteTreeNode@TreeNode@@QAEXPAU1@@Z)
struct RedBlackTree { void* removeNode(void* resultPtr, Node* nodeToRemove); };   // 0x00566100; definer's declaration (?removeNode@RedBlackTree@@QAEPAXPAXPAUNode@@@Z)
// 0x00566610 RedBlackTree_clearRedBlackTreeNodes

struct Node_RB {
    Node_RB* left;     // +0
    Node_RB* parent;   // +4
    Node_RB* right;    // +8
    unsigned int key;  // +0xc
    int ref;           // +0x10
};

extern "C" Node_RB* g_0x00809960;  // nil

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
typedef std::_Lockit CSLock;

struct RefCounted { void DestroySharedPointer(); };     // 0x00567c90, the folded destructor this file calls as ~SP_t (a member function, this in ECX, 0 args)
struct TreeNode;
void __fastcall RedBlackTree_advanceIterator(TreeNode** nodeIterator);   // definer's C++ declaration; 0x00567200

struct RBTree {
    int f0;
    Node_RB* header;   // +4
    int f8;
    int count;         // +0xc

    void recursiveDeleteTreeNode(int node);                                 // 0x005668d0 TreeNode::recursiveDeleteTreeNode (a member function)
    void removeNode(Node_RB** result, Node_RB* node);          // 0x00566100; removeNodeFromRedBlackTree
    Node_RB** clearRedBlackTreeNodes(Node_RB** result, Node_RB* startNode, Node_RB* endNode);   // 0x00566610
};

struct SP_t { ~SP_t(); };   // the by-value SharedPointer's dtor 0x00567c90 (??1SP_t@@QAE@XZ, compiler_generated, 0x00567bd0's view; declared only: a call, as eqgame)
#pragma optimize("t", on)
Node_RB** RBTree::clearRedBlackTreeNodes(Node_RB** result, Node_RB* startNode, Node_RB* endNode)   // 0x00566610
{
    if (count != 0 && startNode == header->left && endNode == header) {
        CSLock cs1;
        endNode = header->parent;
        {
            CSLock cs2;
            Node_RB* walker = endNode;
            while (endNode != g_0x00809960) {
                ((TreeNode*)this)->recursiveDeleteTreeNode((TreeNode*)((int)walker->right));   // 0x005668d0
                walker = walker->left;
                ((SP_t*)(((RefCounted*)&endNode->ref)))->~SP_t(); // 0x00567c90 (the pick-any group's name)
                ::operator delete(endNode);  // 0x005c63b3
                endNode = walker;
            }
        }
        header->parent = g_0x00809960;
        count = 0;
        header->left = header;
        header->right = header;
        Node_RB* hh = header;
        Node_RB* lv = hh->left;
        *result = lv;
        return result;
    }

    Node_RB* tempNodeBuffer;
    if (startNode != endNode) {
        do {
            Node_RB* nextNode = startNode;
            RedBlackTree_advanceIterator((TreeNode** )(&startNode));   // 0x00567200
            ((RedBlackTree*)this)->removeNode(&tempNodeBuffer, (Node*)(nextNode));   // 0x00566100
        } while (startNode != endNode);
    }
    *result = startNode;
    return result;
}
#pragma optimize("", on)
