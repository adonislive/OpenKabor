/* 0x100370c0 _t3dLexGetCurrentFile: the file the lexer is in. */
#include "T3dparse.h"

ParseFile* __cdecl _t3dLexGetCurrentFile(T3D_LEXCONTEXT* lex)   /* 0x100370c0 */
{
    return lex->scanner->file;
}
