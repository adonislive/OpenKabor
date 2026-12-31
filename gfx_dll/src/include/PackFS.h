// PackFS.h -- opens and closes pack files (.s3d: many files in one). It holds nothing itself: the open ones are in _pfsMap
// and _pfsList (PackFSTree.h, _PackFSData.h). The same class as eqgame's PackFS.h.
#ifndef PACKFS_H
#define PACKFS_H

struct FilePath;

class PackFS {
public:
    PackFS();                               // 0x100825a0
    char addFileSystem(FilePath path);      // 0x100825d0  1, or 0 when it is open already, can't be opened or read, or is empty
    void removeFileSystem(FilePath path);   // 0x10082b50  does nothing when it isn't open
};

#endif
