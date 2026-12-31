/* 0x1002ff60 t3dParseReadWorld: reads a world file, from a pack or, without one, from the disk. _t3dLoadBinaryWorld 0x1002ac00 gets it first;
   only a file that is no binary world (-49830) goes through the parser. Gives what _t3dLoadBinaryWorld gave; after the parser 0, or -49858
   when the file is neither kind of world file or has an error in it.
   palette: where the parser looks up the pen for a color given as red, green and blue; a binary world doesn't need it.
   flags: with any but 0, the objects of a binary world stay when the world is emptied (flag 0x10, _t3dFlushList 0x10022da0).
   callback: called after each object that was read; data goes to it.
   When no lexer can be made, as for a file of neither kind, its record of the file is freed, but the file stays open: the DLL's own
   mistake. */
#include "T3dparse.h"

extern unsigned int Persistant;        /* 0x102089c4 */

int __cdecl t3dParseReadWorld(const char* name, T3D_WORLD* world, FastFilePack* pack, void* palette, unsigned int flags,
                              WorldLoadCallback callback, void* data)   /* 0x1002ff60 */
{
    int result = _t3dLoadBinaryWorld(name, world, pack, flags, callback, data);

    if (result == -49830) {
        T3D_PARSECONTEXT* parser = _t3dParseCreateContext(world, pack);
        ParseFile* file;
        T3D_LEXCONTEXT* lex;

        if (!parser)
            return -49858;
        parser->palette = palette;
        Persistant = flags;
        parser->loadFlags = flags;
        if (callback) {
            parser->callback = callback;
            parser->callbackData = data;
        }
        file = _t3dParseFileOpen(name, pack);
        if (!file) {
            _t3dParseError(parser, "cannot open world file: %s", name);
            _t3dParseDestroyContext(parser);
            Persistant = 0;
            return -49858;
        }
        lex = _t3dLexCreateContext(parser, file, NULL);
        if (!lex) {
            _t3dParseDestroyContext(parser);
            _t3dParseFileDestroy(file);
            Persistant = 0;
            return -49858;
        }
        _t3dParseTokenStream(parser, lex);
        result = parser->numErrors ? -49858 : 0;
        _t3dParseFileClose(file);
        _t3dParseFileDestroy(file);
        _t3dLexDestroyContext(lex);
        _t3dParseDestroyContext(parser);
    }
    Persistant = 0;
    return result;
}
