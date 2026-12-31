#include "_PackFSData.h"

// 0x1000aa60 -- the destructor of PackName: gives its array up. The same code as the destructor of SharedArray<char>, so the linker keeps one copy
// for both.
// The object file of 0x10011a90 has a copy as well, but it comes after those of 0x10013e40 and 0x10013e80, which have the function in another form.
// The pointer makes the compiler write it out; the linker drops the pointer.
#pragma inline_depth(0)
inline void writeOut_1000aa60(PackName* object)
{
    object->PackName::~PackName();
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_1000aa60p)(PackName*) = writeOut_1000aa60;
