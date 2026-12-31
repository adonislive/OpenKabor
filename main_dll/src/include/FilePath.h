// FilePath.h -- a path in lower case with / between its parts. The same class as eqgfx's and eqgame's FilePath.
#ifndef FILEPATH_H
#define FILEPATH_H

#include "SharedString.h"

struct FilePath : public SharedString {
    FilePath() : SharedString(0) {}
    FilePath(const char* path) : SharedString(0)   // out-of-line copy 0x1000a0d0; the same function as eqgame 0x004d5659
    {
        SharedString source(path);
        *this = FilePath(source);
    }
    FilePath(const SharedString& source);          // 0x1000a2f0
};

#endif
