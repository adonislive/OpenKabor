#include <string.h>  // strcpy, _stricmp (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)

// 0x0054c1fc GrammarRulesClass::RuleEn4



#include "GrammarRulesClass.h"
void GrammarRulesClass::RuleEn4(char* dest, const char* str, const char* param3, const char* param4)   // 0x0054c1fc
{
    if (_stricmp(str, "one") != 0)  // 0x005ca3d0; 0x0061a33c
        goto label4;
    if (atoi(str) == 1)  // 0x005c67f6
        goto label4;
    strcpy(dest, param3);  // 0x005c63c0
    return;
label4:
    strcpy(dest, param4);  // 0x005c63c0
}
