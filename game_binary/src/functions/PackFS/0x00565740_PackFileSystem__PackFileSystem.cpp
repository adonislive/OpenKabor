struct Resource_b { void releaseResource(); };   // 0x00565750; definer's declaration (?releaseResource@Resource_b@@QAEXXZ)
// 0x00565740 PackFileSystem::~PackFileSystem -- a tail-call thunk.
// Original bytes: e9 0b 00 00 00 = jmp 0x00565750 (releaseResource).
// The method's only action is a tail-call to the 0-arg member function releaseResource 0x00565750;
// under /Ot that TCOs to a single `jmp`.
#pragma optimize("t", on)

struct PackFSInner;
struct PackFileSystem {   // the 4-byte pack-file holder (0x005657c0 ReadPackFileData, 0x005657b0 GetPackFileSize; Mac hint: PackFile)
    PackFSInner* inner;   // +0x00 the open PackFS object (as 0x005657c0 names it)
    ~PackFileSystem();    // 0x00565740
};

// 0x00565740
PackFileSystem::~PackFileSystem() { ((Resource_b*)this)->releaseResource(); }   // 0x00565750
