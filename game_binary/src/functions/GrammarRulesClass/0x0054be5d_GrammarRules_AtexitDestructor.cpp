#include "GrammarRulesClass.h"   // the dtor 0x0054bebb is GrammarRulesClass's
extern "C" char g_GrammarRules[];   // 0x007f9c58

// 0x0054be5d GrammarRules_AtexitDestructor
// The old file name was SendCommand_thunk.
void GrammarRules_AtexitDestructor() { ((GrammarRulesClass*)((g_GrammarRules)))->GrammarRulesClass::~GrammarRulesClass(); }   // 0x0054be5d; 0x0054bebb; 0x007f9c58
