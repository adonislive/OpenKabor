// PackFS.h -- opens and closes pack files (.pak: many files in one). It holds nothing itself: the open ones are in _pfsMap and _pfsList
// (PackFS_data.cpp). The same class as eqgfx's and eqgame's. It has no destructor: delete on a PackFS only calls operator delete.
#ifndef PACKFS_H
#define PACKFS_H

struct FilePath;

class PackFS {
public:
    PackFS();                               // 0x10011a60
    char addFileSystem(FilePath path);      // 0x10011a90  1, or 0 when it is open already, can't be opened or read, or is empty
    void removeFileSystem(FilePath path);   // 0x10011ec0  does nothing when it isn't open
};

#endif
