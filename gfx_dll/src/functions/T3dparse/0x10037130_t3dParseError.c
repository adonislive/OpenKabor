/* 0x10037130 _t3dParseError: puts a message together, with the file and the line when a lexer is at work, counts it and hands it on.
   The text has room for 256 characters; a longer one fills it and gets no end: the DLL's own mistake. */
#include <malloc.h>
#include <stdarg.h>
#include <stdio.h>
#include "T3dparse.h"

void __cdecl _t3dParseError(T3D_PARSECONTEXT* parser, const char* format, ...)   /* 0x10037130 */
{
    char* text = (char*)_alloca(256);
    va_list arguments;

    va_start(arguments, format);
    _vsnprintf(text, 256, format, arguments);
    if (parser) {
        T3D_LEXCONTEXT* lex = parser->lexer;

        if (lex) {
            char* name = _t3dParseFileName(_t3dLexGetCurrentFile(lex));
            int line = _t3dLexGetCurrentLine(lex);
            char* message = text;

            text = (char*)_alloca(256);
            if (line)
                _snprintf(text, 256, "%s\nfile: %s\nline: %d\n", message, name, line);
            else
                _snprintf(text, 256, "%s\nfile: %s\n", message, name);
        }
        parser->numErrors++;
    }
    _t3dParseOnError(parser, text);
}
