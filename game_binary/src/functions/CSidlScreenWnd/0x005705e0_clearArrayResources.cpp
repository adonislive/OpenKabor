
// 0x005705e0 clearArrayResources
// member function, no stack args
// if (data) operator_delete(data); data=0; alloc=0; count=0;

#pragma optimize("t", on)

// Left on purpose: this is the out-of-line copy of ArrayClass<T>'s inline clear for a 4-byte element (free the data, zero data / alloc /
// count: ArrayClass.h's dtor body). name_va.txt puts the folded dtors of the ArrayClass<T*> members at this address (compiler_generated.txt
// fold lines), and DeleteContents 0x005975a0 calls it for ScreenPieceTemplates where it expands the same clear inline for its other arrays.
// An inline member under ArrayClass's own name would be expanded at that call too, so the copy keeps the link name name_va.txt gives it
// (?clearArrayResources@ArrayRes_t@@QAEXXZ), on ArrayRes_t, ArrayClass's first three fields (data, count, alloc).
struct ArrayRes_t {
    void* data;   // +0
    int count;    // +4
    int alloc;    // +8
    void clearArrayResources();   // 0x005705e0
};

// inline, so its out-of-line copy is pick-any (ICF folds it with the ArrayClass<T*> dtor copies);
// tu_context_005705e0 below makes VC6 compile it out of line in this file
inline void ArrayRes_t::clearArrayResources()   // 0x005705e0
{
    if (data != 0) {
        ::operator delete(data);  // 0x005c63b3
    }
    data = 0;
    alloc = 0;
    count = 0;
}
#pragma inline_depth(0)
void tu_context_005705e0(ArrayRes_t* p) { p->clearArrayResources(); }   // 0x005705e0; unreferenced: this file's out-of-line copy
#pragma inline_depth()
