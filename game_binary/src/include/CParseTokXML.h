// CParseTokXML.h -- shared class header.
// The XML tokenizer (XMLParse.o on the Mac): NextToken reads the next token from the buffer; GetEntityRef decodes an
// entity. Members, types and access from MMOBUGS (EQClasses.h) and the Mac. Layout from its ctor (inline in
// CParseTokensXML::StartFileBased 0x005ad3c0), its dtor 0x005ada50 and GetEntityRef 0x005abd00: the token type at +0x00,
// its text at +0x04, the pushed-back character at +0x19, the buffer / its size / the position at +0x1C / +0x20 / +0x24.
// The ctor and dtor are inline (StartFileBased and ~CParseTokensXML inline them); the dtor's out-of-line copy 0x005ada50
// and the scalar deleting dtor 0x005ada30 are XMLRead's. SetBuffer (Mac) is inline too.
#ifndef CPARSETOKXML_H
#define CPARSETOKXML_H

#include <string.h>
#include "CXStr.h"

enum ETokTypeXML { TKxmlNULL };                                 // the token type (values not modelled; "TKxmlNULL***" is its first name)

// The entity table GetEntityRef 0x005abd00 searches (g_0x0062b6a0 in CParseTokXML_data.cpp): one record per entity,
// {name, character}, ended by {0, 0}. Struct and field names chosen for this project (not attested).
struct EntityEntry { const char* name; int character; };

// The token-name table getXmlTokenName 0x005ac5d0 searches (g_0x0062b600 in CParseTokensXML_data.cpp): one record per
// token, {name, token}, ended by {0, 0}. Struct and field names chosen for this project (not attested).
struct TokenEntry { const char* name; int token; };

class CParseTokXML {
public:
    CParseTokXML();                                             // Mac CParseTokXML(); inline on the PC: StartFileBased 0x005ad3c0
                                                                // builds it in its own file (its 0x14-byte head's class is unnamed)
    ~CParseTokXML()                                             // inline; its out-of-line copy 0x005ada50 (scalar deleting dtor
    {                                                           // 0x005ada30)
        if (Buffer)
            delete Buffer;
    }
    ETokTypeXML NextToken();                                    // 0x005abe50
    bool SetBuffer(const char* buffer, int size)                // Mac SetBuffer; inline (StartFileBased inlines it)
    {
        bool ok = 0;
        if (Buffer != 0) {
            operator delete((void*)Buffer);
        }
        void* newBuf = operator new(size + 1);
        Buffer = (char*)newBuf;
        if (Buffer != 0) {
            ok = 1;
            memcpy(newBuf, buffer, size);
            ((char*)(int)Buffer)[size] = 0;
            BufferSize = size;
            Position = 0;
            Line = 0;
        }
        return ok;
    }
private:
    bool GetEntityRef(char& outChar);                                // 0x005abd00
public:
    int           TokenType;                                    // +0x00 the token type (NextToken stores the TKxml value)
    CXStr         TokenText;                                    // +0x04 the token text
    int           TokenInt;                                     // +0x08 the token as an int (NextToken's atoi)
    int           TokenBool;                                    // +0x0C the token as a bool (1 / 0)
    float         TokenFloat;                                   // +0x10 the token as a float (atof)
    int           Line;                                         // +0x14 the line (SetError prints it + 1; ParseDocument stores it + 1 in each node)
    unsigned char HasPushback;                                  // +0x18 a character is pushed back
    unsigned char PushbackChar;                                 // +0x19 the pushed-back character
    char*         Buffer;                                       // +0x1C the buffer
    int           BufferSize;                                   // +0x20 its size
    int           Position;                                     // +0x24 the position in it
};                                                              // 0x28 bytes

#endif // CPARSETOKXML_H
