// FilePath.h -- a path in lower case with / between its parts. The same class as eqgame's FilePath.
#ifndef FILEPATH_H
#define FILEPATH_H

#include "SharedString.h"

struct FilePath : public SharedString {
    FilePath() : SharedString(0) {}
    FilePath(const char* path) : SharedString(0)   // always expanded; the same function as eqgame 0x004d5659
    {
        SharedString source(path);
        *this = FilePath(source);
    }
    FilePath(const SharedString& source);          // 0x1002a8a0
};

#endif
