/* 0x10036d80 _t3dLexCreateContext: a lexer for a world file, with the scanner that fits it (text, or tokens written as bytes). path: the folders
   where include files are looked for; NULL takes those in the environment variable WLDPATH. Gives NULL when the file is of neither
   kind. */
#include <windows.h>
#include <string.h>
#include "T3dparse.h"

extern char* t3dgpszSearchPathEnvVar;   /* 0x100f9320: "WLDPATH" */

static __inline char* getFolders(char* to)
{
    memset(to, 0, MAX_PATH + 1);
    if (t3dgpszSearchPathEnvVar && GetEnvironmentVariableA(t3dgpszSearchPathEnvVar, to, MAX_PATH + 1))
        return to;
    return NULL;
}

T3D_LEXCONTEXT* __cdecl _t3dLexCreateContext(T3D_PARSECONTEXT* parser, ParseFile* file, const char* path)   /* 0x10036d80 */
{
    char folders[MAX_PATH + 1];
    T3D_LEXCONTEXT* lex = (T3D_LEXCONTEXT*)t3dAllocateMemory(sizeof(T3D_LEXCONTEXT));

    if (!lex) {
        _t3dParseError(parser, "out of memory");
        return NULL;
    }
    lex->parser = parser;
    lex->includePath = NULL;
    lex->getToken = _t3dLexGetToken;
    lex->openIncludeFile = _t3dLexOpenIncludeFile;
    lex->scanner = t3dLexCreateScannerContext(lex, file);
    if (!lex->scanner) {
        t3dFreeMemory(lex);
        return NULL;
    }
    if (!path)
        path = getFolders(folders);
    if (path) {
        lex->includePath = (char*)t3dAllocateMemory(strlen(path) + 1);
        if (lex->includePath)
            strcpy(lex->includePath, path);
    }
    return lex;
}
