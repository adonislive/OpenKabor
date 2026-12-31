/* 0x10036f60 _t3dLexGetToken: the next token. At the end of an included file it goes on in the file that includes it; 0 at the end
   of the first one. A token below 0 (one that is too long) counts as the end of the file too. */
#include "T3dparse.h"

int __cdecl _t3dLexGetToken(T3D_LEXCONTEXT* lex)   /* 0x10036f60 */
{
    int token;

    token = lex->scanner->getToken(lex->scanner);
    if (token > 0)
        return token;
    while (lex->scanner->includedFrom) {
        closeIncludeFile(lex);
        token = lex->scanner->getToken(lex->scanner);
        if (token > 0)
            return token;
    }
    return 0;
}
