/* 0x100370d0 _t3dLexGetCurrentLine: the line the lexer is at; 0 in a binary file. */
#include "T3dparse.h"

int __cdecl _t3dLexGetCurrentLine(T3D_LEXCONTEXT* lex)   /* 0x100370d0 */
{
    return lex->scanner->line;
}
