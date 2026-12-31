// 0x00591ad0 CXMLSOMNode::FreeAllAllocs -- frees every block of the node pool (the list at 0x00809d28)
extern "C" int g_0x00809d28;  // Mac / MMOBUGS's CXMLSOMNode::pAllAlloc (the blocks)
#include "CXMLSOMNode.h"
#pragma optimize("t", on)
// (#12 / the c3 triple): the node pool's cleanup object -- a static object (empty ctor, dtor frees the pool),
// as eqgame's static-init code 0x00591a90..0x00591ac0 shows (init calls an empty ctor part, then registers the dtor part with
// atexit). VC6 makes its four functions here: _$E4 0x00591a90 (init, in .CRT$XCU 0x005fb1c0), _$E1 0x00591aa0 (the empty
// ctor part, c3), _$E3 0x00591ab0 (atexit), _$E2 0x00591ac0 (jmp FreeAllAllocs). They replace the four hand-written thunk
// files; as _$E functions link 8447's fold gate never folds them, so 0x00591aa0 keeps its own copy, as in eqgame. The class
// has no name in the binary (no data, dtor inlined) and none in Mac, MMOBUGS or Zeal: a descriptive name (it frees
// CXMLSOMNode::pAllAlloc's blocks at exit).
class CXMLSOMNodePoolCleanup {
public:
    CXMLSOMNodePoolCleanup() {}
    ~CXMLSOMNodePoolCleanup() { CXMLSOMNode::FreeAllAllocs(); }
};
static CXMLSOMNodePoolCleanup s_CXMLSOMNodePoolCleanup;
#pragma optimize("", on)

#pragma optimize("t", on)
void __cdecl CXMLSOMNode::FreeAllAllocs()   // 0x00591ad0
{
    if (g_0x00809d28) {
        int* next;
        do {
            int* p = (int*)g_0x00809d28;
            // Left on purpose: the node pool's own block layout, not CXMLSOMNode fields: a block (0x5004 bytes) is a 4-byte link to the previously
            // allocated block (g_0x00809d28 heads that list), then 256 slots of 0x50 bytes (sizeof CXMLSOMNode); a free slot's first word links to the
            // next free slot (g_0x00809d24 heads that list). No node lives in a free slot, so these words have no CXMLSOMNode name.
            next = (int*)*p;
            ::operator delete(p);  // 0x005c63b3
            g_0x00809d28 = (int)next;
        } while (next);
    }
}
#pragma optimize("", on)
