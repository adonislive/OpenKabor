/* 0x10036ef0 _t3dLexDestroyContext: closes the included files that are still open, and frees the scanners and the lexer. The first
   file stays open; its caller closes it. */
#include "T3dparse.h"

void __cdecl _t3dLexDestroyContext(T3D_LEXCONTEXT* lex)   /* 0x10036ef0 */
{
    while (lex->scanner->includedFrom)
        closeIncludeFile(lex);
    lex->scanner->destroy(lex->scanner);
    if (lex->includePath)
        t3dFreeMemory(lex->includePath);
    t3dFreeMemory(lex);
}
