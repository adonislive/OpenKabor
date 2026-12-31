// 0x0054bebb GrammarRulesClass::~GrammarRulesClass
// Mac __ZN17GrammarRulesClassD1Ev, PPC __dt__17GrammarRulesClassFv.

#include "GrammarRulesClass.h"   // on the header class

// 0x0054bebb
GrammarRulesClass::~GrammarRulesClass() {   // the compiler stores the vtable (0x005e8dc8)
    for (int i = 0; i < 10; i++) {
        delete[] buffers[i];  // 0x005c63b3 (operator delete)
        buffers[i] = 0;
    }
}
