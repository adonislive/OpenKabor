
// 0x0054be67 GrammarRulesClass::GrammarRulesClass
// The constructor (Mac and PPC have no symbol for it); the old label and file name were initializeBufferArray.
// thiscall, 0 stack params, returns this
// EBX=this, EBP=10 counter, ESI=ptr, EDI=0x400 constant
// vtable = 0x5e8dc8, allocates 10 buffers of 0x400 each

extern "C" void* __cdecl memset(void*, int, unsigned int);  // 0x005c6810 _memset (the library_names.h prototype)

#include "GrammarRulesClass.h"   // on the header class

// 0x0054be67
GrammarRulesClass::GrammarRulesClass()   // the compiler stores the vtable (0x005e8dc8)
{
    int size = 0x400;
    for (int i = 0; i < 10; i++) {
        buffers[i] = new char[size];  // 0x005c675d (operator new)
        memset(buffers[i], 0, size);  // 0x005c6810
    }
}
