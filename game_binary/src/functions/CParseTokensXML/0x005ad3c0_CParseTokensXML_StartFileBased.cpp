#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// CParseTokensXML::StartFileBased (0x005ad3c0) -- loads the file (CXFileXML::Load 0x005abbf0), keeps its name and hands its text to a
// new tokenizer (CParseTokXML::SetBuffer, inline here); else the error text "Couldn't open or read <file>"; true when the copy is made
// Left on purpose (a local class, see below): this file keeps its own CParseTokXML / CParseTokensXML copies,
// with the headers' field names; Head_ad3c0 is the tokenizer's first five fields (TokenType .. TokenFloat) as the original
// constructs them with their own ctor (so an EH state), a part with no attested class name.
// (Mac, MMOBUGS EQClasses.h:3642 bool StartFileBased(CXStr); Mac's CParseTokXML::SetBuffer(const char*, int) is the buffer copy inline here)
#include <stdio.h>  // fclose (the real C runtime header)
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)
#pragma optimize("t", on)
void* __cdecl operator new(unsigned int);
void  __cdecl operator delete(void*);
#include "CXFileXML.h"
// Left on purpose (measured): Head_ad3c0 is CParseTokXML (the tokenizer's token head) in this file's own form; as CParseTokXML (its header's fields at
// the same offsets) the file does not compile (C2460: 'hdr' : uses 'CParseTokXML', which is being defined).
// It also carries inline member bodies that this function's code expands.
struct Head_ad3c0 {                         // the tokenizer's first 0x14 bytes, as the original constructs them
    int TokenType;
    CXStr TokenText;
    int TokenInt, TokenBool, TokenFloat;
    Head_ad3c0() {
        TokenType = 0;
        TokenText.BlankPreAllocate(0x1f);           // 0x005770b0
        TokenInt = 0;
        TokenBool = 0;
        TokenFloat = 0;
    }
};
// Left on purpose (measured): this file's own CParseTokXML, with the members it uses named as CParseTokXML.h; with CParseTokXML.h in its place the object's first code section is 368 bytes, not 432.
class CParseTokXML {                        // local (see above)
public:
    CParseTokXML() {
        Line = 0;
        hdr.TokenText.BlankPreAllocate(0x1f);       // 0x005770b0
        PushbackChar = 0;
        HasPushback = 0;
        Buffer = 0;
        Position = 0;
        BufferSize = 0;
    }
    bool SetBuffer(const char* buffer, int size)   // inline here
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
    Head_ad3c0    hdr;                      // +0x00
    int           Line;
    unsigned char HasPushback, PushbackChar;
    char          pad1A[2];
    char*         Buffer;
    int           BufferSize;
    int           Position;
};
// Left on purpose (measured): this file's own CParseTokensXML, with the members it uses named as CParseTokensXML.h; with CParseTokensXML.h in its place the file does not compile (C2011: 'CParseTokXML': 'class' type redefinition).
class CParseTokensXML {                     // local (see above)
public:
    bool StartFileBased(CXStr file);
    CParseTokXML* Tokenizer;                // +0x00
    int           HasError;
    CXStr         ErrorMsg;                // +0x08 the error message
    char          pad0C[0x1c];
    CXStr         CurFile;                // +0x28 the current file
};

bool CParseTokensXML::StartFileBased(CXStr fileName)   // 0x005ad3c0
{
    bool result = 0;
    CXFileXML loader;
    if (loader.Load(fileName.operator char*())) {                   // 0x00577e80; 0x005abbf0
        CurFile = fileName;                                       // 0x00576140
        CParseTokXML* buf = new CParseTokXML;
        Tokenizer = buf;
        if (buf == 0) {
            result = 0;
        } else {
            result = buf->SetBuffer(loader.Buffer, loader.Size);
        }
    } else {
        ErrorMsg.PrintString("Couldn't open or read %s",fileName.operator char*());   // 0x00577e80; 0x00578110; 0x0062b8b0
    }
    return result;
}
#pragma optimize("", on)
