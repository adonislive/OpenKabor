/* 0x10036fc0 _t3dLexOpenIncludeFile: opens a file that the current one includes and makes it the current one. With a pack it is looked for only
   there; without one on the disk, by its name and then in the lexer's folders. Gives 0, or 1 when the file can't be opened or is neither
   kind of world file; one of neither kind stays open: the DLL's own mistake. */
#include <windows.h>
#include "T3dparse.h"

extern char szFoundFile[MAX_PATH + 1];   /* 0x10209a04: the file's full name */

static __inline char* findFile(const char* folders, const char* name)
{
    char* end;

    if (SearchPathA(folders, name, NULL, MAX_PATH + 1, szFoundFile, &end))
        return szFoundFile;
    return NULL;
}

int __cdecl _t3dLexOpenIncludeFile(T3D_LEXCONTEXT* lex, const char* name)   /* 0x10036fc0 */
{
    ParseFile* file = _t3dParseFileOpen(name, lex->parser->packFile);
    T3D_SCANCONTEXT* scan;

    if (!file) {
        if (!lex->parser->packFile && lex->includePath) {
            char* found = findFile(lex->includePath, name);

            if (found)
                file = _t3dParseFileOpen(found, NULL);
        }
        if (!file) {
            _t3dParseError(lex->parser, "could not open include file: %s", name);
            return 1;
        }
    }
    scan = t3dLexCreateScannerContext(lex, file);
    if (!scan)
        return 1;
    scan->includedFrom = lex->scanner;
    lex->scanner = scan;
    return 0;
}
