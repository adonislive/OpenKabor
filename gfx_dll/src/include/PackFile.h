// PackFile.h -- an open file inside a pack. The struct is called PackFile in the Mac and PPC clients (PackFile::read and the others,
// code compared); eqgame's source calls it PackFileSystem. One file per member body, in functions/PackFS.
#ifndef PACKFILE_H
#define PACKFILE_H

struct _PackFileData;
struct FilePath;

struct PackFile {
    PackFile() : inner(0) {}
    ~PackFile();                                                // 0x10082d80
    bool open(FilePath packPath, FilePath filePath);            // 0x10082d90  the pack must be open (PackFS::addFileSystem); true when it could
    int read(char* destBuffer, unsigned int bytesToRead);       // 0x100830d0  how many it read
    int seek(int offset);                                       // 0x10083200  moves by offset; the new place
    int length();                                               // 0x100830c0  the size of the file, unpacked
    int tell();                                                 // 0x10083340  where the next read is
    void close();                                               // 0x10083060
    _PackFileData* inner;                                       // +0x00  0 when no file is open; only open and close ask for that
};

#endif
