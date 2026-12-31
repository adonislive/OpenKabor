// 0x0054bf5c GrammarRulesClass::Resolve
// Mac __ZN17GrammarRulesClass7ResolveEiiPcS0_, PPC Resolve__17GrammarRulesClassFiiPcPc. Nested switch(ruleNumber) per locale.



#include "GrammarRulesClass.h"
#include "StringTable.h"   // the constants this file now names
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
char* GrammarRulesClass::Resolve(int localeIndex, int ruleNumber, char* buffer, char* text)   // 0x0054bf5c
{
    char* result = Parse(text); // 0x0054bedd

    switch (localeIndex) {
    case 0:
        switch (ruleNumber) {
        case 1: RuleEn1(buffer, buffers[0]); return result; // 0x0054c04c
        case 2: RuleEn2(buffer, buffers[0]); return result; // 0x0054c0dd
        case 3: RuleEn3(buffer, buffers[0], buffers[1], buffers[2]); return result; // 0x0054c16e
        case 4: RuleEn4(buffer, buffers[0], buffers[1], buffers[2]); return result; // 0x0054c1fc
        }
        break;
    case 1:
        switch (ruleNumber) {
        case 1: RuleKo1(buffer, buffers[0], buffers[1], buffers[2]); return result; // 0x0054c278
        }
        // fall through
    case 5:
        switch (ruleNumber) {
        case 1: RuleFr1(buffer, buffers[0], buffers[1], buffers[2]); return result; // 0x0054c37f
        }
        // fall through
    case 4:
        switch (ruleNumber) {
        case 1: RuleDe1(buffer, buffers[0]); return result; // 0x0054c4ac
        }
        break;
    }

    build_token_string_PARAM(buffer, (int)(STR_BAD_SYNTAX_IN_GRAMMAR_RULE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return result;
}
