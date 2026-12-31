
// 0x0054c04c GrammarRulesClass::RuleEn1
// A tail-merged strcpy 0x005c63c0: each branch pushes its article as an imm32.
// Two separate strcpy() calls trigger c2.dll tail-merge: keeps push imm32, shares the rest.

#include <string.h>  // strcpy (the real C runtime header)
#include "StringTable.h"   // the constants this file now names
#include <ctype.h>  // isalpha (the real C runtime header)


#include "GrammarRulesClass.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void GrammarRulesClass::RuleEn1(char* output, char* input)   // 0x0054c04c
{
    if (isalpha(*input) != 0) {  // 0x005c854e
        char c = *input;
        switch (c) {
        case 'a': case 'A': case 'E':
        case 'H': case 'I': case 'O': case 'U':
        case 'e': case 'h': case 'i': case 'o': case 'u':
            strcpy(output, "an");  // 0x005c63c0; 0x0060fb20
            break;
        default:
            strcpy(output, "a");  // 0x005c63c0; 0x0060cbb8
            break;
        }
    } else {
        build_token_string_PARAM(output, (int)(STR_BAD_SYNTAX_IN_GRAMMAR_RULE), (char*)("1"), 0, 0, 0, 0, 0, 0, 0, 0);   // 0x005fd284
    }
}
