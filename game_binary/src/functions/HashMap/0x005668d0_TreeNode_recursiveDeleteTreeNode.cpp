// 0x005668d0 TreeNode_recursiveDeleteTreeNode
// The same shape as 0x00567b40 TreeNode_freeTreeNodeRecursive (scanner/anchor split)
extern "C" {
    extern void* g_0x00809960;                    // nil node sentinel (defined in HashMap_data.cpp)
}

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
typedef std::_Lockit FCLock;

struct NodeData {
    virtual void destroy(int) = 0;   // vtable slot 0
    int refCount;                     // +4
    void Release() {
        if (--refCount == 0) {
            if (this) destroy(1);
        }
    }
};

struct TreeNode {
    TreeNode* next;       // +0
    int field4;           // +4
    TreeNode* child;      // +8
    int fieldC;           // +0xC
    NodeData* nodeData;   // +0x10
    void recursiveDeleteTreeNode(TreeNode* currentNode);   // 0x005668d0
};

#pragma optimize("t", on)
void TreeNode::recursiveDeleteTreeNode(TreeNode* currentNode)   // 0x005668d0
{
    FCLock lock;
    TreeNode* scan = currentNode;
    if (currentNode != (TreeNode*)g_0x00809960) {
        do {
            recursiveDeleteTreeNode(scan->child);   // 0x005668d0
            scan = scan->next;
            if (currentNode->nodeData) currentNode->nodeData->Release();
            ::operator delete(currentNode);  // 0x005c63b3
            currentNode = scan;
        } while (scan != (TreeNode*)g_0x00809960);
    }
}
#pragma optimize("", on)
