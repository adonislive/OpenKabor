// PackFile.h -- an open file inside a pack (.pak). The struct is called PackFile in the Mac and PPC clients; eqgfx's has two
// members more, seek and length.
// One file per member body, in functions/PackFS.
#ifndef PACKFILE_H
#define PACKFILE_H

struct _PackFileData;
struct FilePath;

struct PackFile {
    PackFile() : inner(0) {}
    ~PackFile();                                                // 0x100120f0
    bool open(FilePath packPath, FilePath filePath);            // 0x10012100  the pack must be open (PackFS::addFileSystem); true when it could
    void close();                                               // 0x100123a0
    int read(char* destBuffer, unsigned int bytesToRead);       // 0x10012400  how many it read
    _PackFileData* inner;                                       // +0x00  0 when no file is open; only close tests for that
};

#endif
