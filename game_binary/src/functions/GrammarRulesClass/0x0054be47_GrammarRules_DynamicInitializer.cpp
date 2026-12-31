#include "GrammarRulesClass.h"   // the ctor 0x0054be67 is GrammarRulesClass's

// 0x0054be47 GrammarRules_DynamicInitializer
// The old label and file name were InitializeGrammarRules.
struct Fwd_0x0054be47 {
};

extern "C" Fwd_0x0054be47 g_GrammarRules;   // 0x007f9c58

extern "C" void __cdecl GrammarRules_DynamicInitializer() {   // 0x0054be47
    ((GrammarRulesClass*)(&g_GrammarRules))->GrammarRulesClass::GrammarRulesClass();   // 0x007f9c58; 0x0054be67
}
