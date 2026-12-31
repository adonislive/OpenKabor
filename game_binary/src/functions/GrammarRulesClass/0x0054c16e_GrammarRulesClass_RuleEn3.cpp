#include <string.h>  // strcpy (the real C runtime header)
#include "StringTable.h"   // the constants this file now names
#include <ctype.h>  // isalpha (the real C runtime header)

// 0x0054c16e GrammarRulesClass::RuleEn3: a 4-parameter variant of RuleEn1 0x0054c04c.
// Articles are passed in as params 3 (consonant) and 4 (vowel) instead of hardcoded.



#include "GrammarRulesClass.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void GrammarRulesClass::RuleEn3(char* output, char* input, char* consonant_article, char* vowel_article)   // 0x0054c16e
{
    if (isalpha(*input) != 0) {  // 0x005c854e
        char c = *input;
        switch (c) {
        case 'a': case 'A': case 'E':
        case 'H': case 'I': case 'O': case 'U':
        case 'e': case 'h': case 'i': case 'o': case 'u':
            strcpy(output, vowel_article);  // 0x005c63c0
            break;
        default:
            strcpy(output, consonant_article);  // 0x005c63c0
            break;
        }
    } else {
        build_token_string_PARAM(output, (int)(STR_BAD_SYNTAX_IN_GRAMMAR_RULE), (char*)("3"), 0, 0, 0, 0, 0, 0, 0, 0);   // 0x0060c114
    }
}
