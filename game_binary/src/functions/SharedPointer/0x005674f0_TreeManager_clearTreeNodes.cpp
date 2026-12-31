struct Node;
struct TreeNode { void freeTreeNodeRecursive(TreeNode* rootNode); };   // 0x00567b40; definer's declaration (?freeTreeNodeRecursive@TreeNode@@QAEXPAU1@@Z)
struct TreeManager { Node** removeTreeNode(Node** resultBuffer, Node* nodeToRemove); };   // 0x00567620; definer's declaration (?removeTreeNode@TreeManager@@QAEPAPAUNode@@PAPAU2@PAU2@@Z)

// Source shape: a block scope around {parent,count} only, separating them from the
// {left,right,*result} return-construction cluster: it pushes the state=-1 IR to
// the block boundary (after count), so the early slot fills with the result load -> EDI.


struct Node_TM {
    Node_TM* left;
    Node_TM* parent;
    Node_TM* right;
    int key;
};

extern "C" Node_TM* g_0x0080996c;

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)

struct TreeNode;
void __fastcall TreeNode_getNextNodeInTree(TreeNode** nodeIterator);   // definer's C++ declaration; 0x00566820

struct TreeManager_tm {
    int cs_field;
    Node_TM* header;
    int field_8;
    int count;

    Node_TM** clearTreeNodes(Node_TM** result, Node_TM* startNode, Node_TM* endNode);   // 0x005674f0
    void freeTreeNodeRecursive(Node_TM* node);   // 0x00567b40
    void removeTreeNode(Node_TM** outBuf, Node_TM* node);   // 0x00567620
};

#pragma optimize("t", on)
Node_TM** TreeManager_tm::clearTreeNodes(Node_TM** result, Node_TM* startNode, Node_TM* endNode)   // 0x005674f0
{
    if (count && startNode == header->left && endNode == header) {
        std::_Lockit lock1;   // (placement): the real class directly, so the unwind funclet calls ~_Lockit 0x005d802c as the original's does
        Node_TM* cur = header->parent;
        {
            std::_Lockit lock2;   // (placement): the real class directly, so the unwind funclet calls ~_Lockit 0x005d802c as the original's does
            Node_TM* iter = cur;
            if (iter != g_0x0080996c) {
                do {
                    ((TreeNode*)this)->freeTreeNodeRecursive((TreeNode*)(iter->right));   // 0x00567b40
                    iter = iter->left;
                    ::operator delete(cur);  // 0x005c63b3
                    cur = iter;
                } while (iter != g_0x0080996c);
            }
        }
        header->parent = g_0x0080996c;
        count = 0;
        header->left = header;
        header->right = header;
        Node_TM* hh = header;
        Node_TM* lv = hh->left;
        *result = lv;
        return result;
    }

    if (startNode != endNode) {
        do {
            Node_TM* prev = startNode;
            TreeNode_getNextNodeInTree((TreeNode** )(&startNode));   // 0x00566820
            Node_TM* tempBuf;
            ((TreeManager*)this)->removeTreeNode((Node** )(&tempBuf), (Node*)(prev));   // 0x00567620
        } while (startNode != endNode);
    }
    *result = startNode;
    return result;
}
#pragma optimize("", on)
