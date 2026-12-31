extern int g_0x00809964; // nil refcount
// 0x00564df0 SendCommandEO_trail -- STL iterator-struct-by-value form.
struct Node_RB {
    Node_RB* left;     // +0
    Node_RB* parent;   // +4
    Node_RB* right;    // +8
    unsigned int key;  // +0xc
    int ref;           // +0x10
};

extern "C" Node_RB* g_0x00809960;               // nil

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
struct CSLock {   // the slot the erase result and the std::_Lockit share
};

struct iter { Node_RB* node; };

struct RBTree {
    int f0;
    Node_RB* header;   // +4
    int f8;
    int count;         // +0xc
    Node_RB** clearRedBlackTreeNodes(Node_RB** result, Node_RB* startNode, Node_RB* endNode);   // 0x00566610 (definer's declaration)
    iter begin() { iter i; i.node = header->left; return i; }
    iter end_() { iter i; i.node = header; return i; }
    void DestroyTree();   // 0x00564df0
};

#pragma optimize("t", on)
void RBTree::DestroyTree()   // 0x00564df0
{
    CSLock cs;
    (this->*(iter* (RBTree::*)(iter*, iter, iter))&RBTree::clearRedBlackTreeNodes)((iter*)&cs, begin(), end_());   // 0x00566610 (iterators passed by value); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    ::operator delete(header);  // 0x005c63b3
    header = 0;
    count = 0;
    ((std::_Lockit*)&cs)->_Lockit::_Lockit();  // 0x005d7f90
    if (--g_0x00809964 == 0) {
        ::operator delete(g_0x00809960);  // 0x005c63b3
        g_0x00809960 = 0;
    }
    ((std::_Lockit*)&cs)->~_Lockit();  // 0x005d802c
}
