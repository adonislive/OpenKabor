#include <string.h>  // strcpy (the real C runtime header)
#include "StringTable.h"   // the constants this file now names
#include <ctype.h>  // isalpha (the real C runtime header)

// 0x0054c0dd GrammarRulesClass::RuleEn2
// The same structure as RuleEn1 0x0054c04c. Capitalized articles "A"/"An".



#include "GrammarRulesClass.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void GrammarRulesClass::RuleEn2(char* output, char* input)   // 0x0054c0dd
{
    if (isalpha(*input) != 0) {  // 0x005c854e
        char c = *input;
        switch (c) {
        case 'a': case 'A': case 'E':
        case 'H': case 'I': case 'O': case 'U':
        case 'e': case 'h': case 'i': case 'o': case 'u':
            strcpy(output, "An");  // 0x005c63c0; 0x0061a338
            break;
        default:
            strcpy(output, "A");  // 0x005c63c0; 0x00600cb0
            break;
        }
    } else {
        build_token_string_PARAM(output, (int)(STR_BAD_SYNTAX_IN_GRAMMAR_RULE), (char*)("2"), 0, 0, 0, 0, 0, 0, 0, 0);   // 0x0060c118
    }
}
