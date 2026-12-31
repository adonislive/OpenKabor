// CXFileXML.h -- shared class header.
// A file read into memory for the XML parser (Load(char*) on the Mac; CParseTokensXML::StartFileBased uses one as a
// local). Members from MMOBUGS (EQClasses.h). Layout from Load 0x005abbf0 and the dtor 0x005ad570: the file at +0x00, the
// buffer at +0x04, its size at +0x08. The ctor and dtor are inline (StartFileBased inlines them; the dtor's out-of-line
// copy 0x005ad570 is its unwind's).
#ifndef CXFILEXML_H
#define CXFILEXML_H

#include <stdio.h>

class CXFileXML {
public:
    CXFileXML()                                                 // inline
    {
        Buffer = 0;
        File = 0;
    }
    ~CXFileXML()                                                // inline; its out-of-line copy 0x005ad570
    {
        ::operator delete(Buffer);
        if (File)
            fclose(File);
    }
    bool Load(char* file);                                      // 0x005abbf0

    FILE*        File;                                          // +0x00 the file
    char*        Buffer;                                        // +0x04 the buffer (Load skips a UTF-8 byte-order mark in it)
    unsigned int Size;                                          // +0x08 its size
};

#endif // CXFILEXML_H
