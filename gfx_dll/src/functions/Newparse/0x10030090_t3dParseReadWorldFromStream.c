/* 0x10030090 t3dParseReadWorldFromStream: reads a world from a FILE* with the parser only, as text or as tokens written as bytes. The FILE*
   stays open. Gives 0, or -49858 when the file is neither kind of world file or the parser found an error in it. */
#include "T3dparse.h"

int __cdecl t3dParseReadWorldFromStream(void* stream, T3D_WORLD* world, FastFilePack* pack)   /* 0x10030090 */
{
    T3D_PARSECONTEXT* parser = _t3dParseCreateContext(world, pack);
    ParseFile* file;
    T3D_LEXCONTEXT* lex;
    int result;

    if (!parser)
        return -49858;
    file = createParseFileFromStream(stream, "(unknown)", 0, pack);
    if (!file) {
        _t3dParseError(parser, "out of memory");
        _t3dParseDestroyContext(parser);
        return -49858;
    }
    lex = _t3dLexCreateContext(parser, file, NULL);
    if (!lex) {
        _t3dParseDestroyContext(parser);
        _t3dParseFileDestroy(file);
        return -49858;
    }
    _t3dParseTokenStream(parser, lex);
    result = parser->numErrors ? -49858 : 0;
    _t3dLexDestroyContext(lex);
    _t3dParseDestroyContext(parser);
    _t3dParseFileDestroy(file);
    return result;
}
