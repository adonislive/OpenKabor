/* 0x100370e0 _t3dParseCreateContext: a parser, with its world and the pack its file is in. The NULL for no memory never comes: t3dAllocateMemory
   0x10081140 ends the program instead. */
#include "T3dparse.h"

T3D_PARSECONTEXT* __cdecl _t3dParseCreateContext(T3D_WORLD* world, FastFilePack* pack)   /* 0x100370e0 */
{
    T3D_PARSECONTEXT* parser = (T3D_PARSECONTEXT*)t3dAllocateMemory(sizeof(T3D_PARSECONTEXT));

    if (!parser) {
        _t3dParseError(NULL, "out of memory");
        return NULL;
    }
    parser->world = world;
    parser->packFile = pack;
    parser->numErrors = 0;
    parser->refRegion = 0;
    parser->refRegionNumber = 0;
    parser->palette = 0;
    parser->callback = 0;
    parser->callbackData = 0;
    parser->numDone = 0;
    return parser;
}
