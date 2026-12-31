// 0x00567b40 TreeNode_freeTreeNodeRecursive
extern "C" {
    extern void* g_0x0080996c;                    // nil node sentinel (defined in HashMap_data.cpp)
}

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
typedef std::_Lockit FCLock;

struct TreeNode {
    TreeNode* next;    // +0
    int field4;        // +4
    TreeNode* child;   // +8
    void freeTreeNodeRecursive(TreeNode* rootNode);   // 0x00567b40
};

#pragma optimize("t", on)
void TreeNode::freeTreeNodeRecursive(TreeNode* rootNode)   // 0x00567b40
{
    FCLock lock;
    TreeNode* scan = rootNode;
    if (rootNode != (TreeNode*)g_0x0080996c) {
        do {
            freeTreeNodeRecursive(scan->child);   // 0x00567b40
            scan = scan->next;
            ::operator delete(rootNode);  // 0x005c63b3
            rootNode = scan;
        } while (scan != (TreeNode*)g_0x0080996c);
    }
}
#pragma optimize("", on)
