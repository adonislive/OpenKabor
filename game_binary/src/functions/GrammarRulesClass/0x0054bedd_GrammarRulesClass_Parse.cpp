// 0x0054bedd GrammarRulesClass::Parse
// PPC Parse__17GrammarRulesClassFPc, in this function's slot; Mac has no such name. Ours was GR_bo::BufferOverrun, on a stand-in
// struct; the old label and file name were GrammarRulesClass_Resolve_buffer_overrun.
// __thiscall, RET 4, ECX=this. Splits input by '|' into this->buffers[0..9],
// truncating to 0x400 chars via StringTable_getString(0x90e) -> strcpy.
// Returns pcVar4 + 1 (one past last consumed input char).

#include <string.h>  // strcpy (the real C runtime header)


#include "StringTable.h"
#include "GrammarRulesClass.h"   // the class: Parse and its ten buffers

char* GrammarRulesClass::Parse(char* text)   // 0x0054bedd
{
    text++;
    int slot = 0;
    int length = 0;
    do {
        char character = *text;
        if (character == ')' || character == '\0') break;
        while (character != '|' && character != ')' && character != '\0') {
            buffers[slot][length] = character;
            length++;
            text++;
            if (length == 0x400) {
                char* _Source = g_pStringTable->getString(STR_ENTRY_DELETED_DUE_TO_BUFFER_OVERRUN, 0); // 0x007f9490; 0x00550efe
                strcpy(buffers[slot], _Source);  // 0x005c63c0
                length = 0x3ff;
            }
            character = *text;
        }
        buffers[slot][length] = 0;
        slot++;
        length = 0;
        if (*text == '|') text++;
    } while (slot < 10);
    return text + 1;
}
