// 0x004ef3bd token_string_to_client


#include "StringTable.h"

#include "CEverQuest.h"

class EQ_Character;   // Mac / PPC parameter type of token_string_to_client
// 0x004ef3bd
void token_string_to_client(EQ_Character* arg1_, int arg2, int arg3, short)   // 0x004ef3bd (was extern C g_0x004ef3bd taking int x3, now the Mac / PPC name and types)
{
    EQ_Character* arg1 = arg1_;   // the body reads it as an int
    g_pEverQuest->dsp_chat(g_pStringTable->getString(arg2, 0), arg3, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
}
