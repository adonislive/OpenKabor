#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// XMLRead (0x005ad890) -- parses the file into the document (CXMLSOMParser::ParseFile 0x005ad590); on a failure the document takes
// the parser's error (SetErrorMsg 0x0058e2a0) and it returns false
// Left on purpose (a local class, see below): this file keeps its own CParseTokXML / CParseTokensXML / CXMLSOMParser copies,
// with the headers' field names; Head_ad3c0 is the tokenizer's first five fields (TokenType .. TokenFloat) as the original
// constructs them with their own ctor (so an EH state), a part with no attested class name.
// (Mac XMLRead(CXStr, CXMLSOMDocumentBase&), a free function.) The parser's ctors / dtors are
// inline: this file also emits the out-of-line copies 0x005ad770 (~CXMLSOMParser), 0x005ad660 (~CParseTokensXML),
// 0x005ada30 / 0x005ada50 (CParseTokXML's scalar deleting dtor / dtor), 0x0058a260 (~ArrayClass2<CXStr>) and 0x00592840
// (ArrayClass2's page-size init, called by the parser's inlined ctor). The speed pragma comes before the headers and the
// frame-pointer one only around XMLRead 0x005ad890, as those copies need.
// (R7 local-class route, as StartFileBased 0x005ad3c0): the original's CParseTokXML starts with a
// 0x14-byte head object (type, text, three ints) whose dtor the unwind funclets of 0x005ad660 / 0x005ad770 / 0x005ada50
// jump to (0x00579950); the shared CParseTokXML.h has those members flat, so this file declares its own CParseTokXML /
// CParseTokensXML / CXMLSOMParser with the real names and the headers' members (their symbols agree with the headers')
#pragma optimize("t", on)
#include "CXMLSOMDocumentBase.h"
// Left on purpose (measured): Head_ad3c0 is CParseTokXML (the tokenizer's token head) in this file's own form; as CParseTokXML (its header's fields at
// the same offsets) the file does not compile (C2460: 'hdr' : uses 'CParseTokXML', which is being defined).
// It also carries inline member bodies that this function's code expands.
struct Head_ad3c0 {                         // the tokenizer's first 0x14 bytes (StartFileBased 0x005ad3c0's type; its dtor: 0x00579950)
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
// Left on purpose (measured): this file's own CParseTokXML, with the members it uses named as CParseTokXML.h; with CParseTokXML.h in its place this object's code changes.
class CParseTokXML {                        // local (see above; CParseTokXML.h's members, the first five as the head)
public:
    ~CParseTokXML()                         // inline; its out-of-line copy 0x005ada50 (scalar deleting dtor 0x005ada30)
    {
        if (Buffer)
            delete Buffer;
    }
    Head_ad3c0    hdr;                      // +0x00 the token type / text / int / bool / float
    int           Line;                // +0x14 the line
    unsigned char HasPushback;                // +0x18 a token is pushed back
    unsigned char PushbackChar;                // +0x19 the pushed-back character
    char*         Buffer;                // +0x1C the buffer
    int           BufferSize;                // +0x20 its size
    int           Position;                // +0x24 the position
};
// Left on purpose (measured): this file's own CParseTokensXML, with the members it uses named as CParseTokensXML.h; with CParseTokensXML.h in its place the file does not compile (C2011: 'CParseTokXML': 'class' type redefinition).
class CParseTokensXML {                     // local (see above; CParseTokensXML.h's members)
public:
    CParseTokensXML()                       // inline (CXMLSOMParser's ctor)
    {
        HasError = false;
        Tokenizer = 0;
    }
    ~CParseTokensXML()                      // inline; its out-of-line copy 0x005ad660
    {
        delete Tokenizer;
    }
    CParseTokXML*      Tokenizer;           // +0x00 the tokenizer
    bool               HasError;           // +0x04 set by SetError
    CXStr              ErrorMsg;           // +0x08 the error message
    ArrayClass2<CXStr> Unknown0C;           // +0x0C
    CXStr              CurFile;           // +0x28 the current file
};
// Left on purpose (measured): this file's own CXMLSOMParser, with the members it uses named as CXMLSOMParser.h; with CXMLSOMParser.h in its place the file does not compile (C2011: 'CParseTokXML': 'class' type redefinition).
class CXMLSOMParser : public CParseTokensXML {   // local (see above; CXMLSOMParser.h's members)
public:
    CXMLSOMParser(CXMLSOMDocumentBase& doc)
    {
        Document = &doc;
    }
    ~CXMLSOMParser() {}                     // inline; its out-of-line copy 0x005ad770
    bool ParseFile(CXStr file);             // 0x005ad590
    CXStr                StartTagName;         // +0x2C
    CXMLSOMDocumentBase* Document;         // +0x30 the document
};
// Link-steering item, NOT recovered source: an unreferenced helper defined BEFORE
// XMLRead that calls the two parser dtors out of line, so VC6 emits their copies (0x005ad660 ~CParseTokensXML, 0x005ad770
// ~CXMLSOMParser) here, ahead of XMLRead as in eqgame; /OPT:REF drops this function itself.
#pragma inline_depth(0)
bool tu_context_005ad890_1()
{
    ((CParseTokensXML*)0)->~CParseTokensXML();
    ((CXMLSOMParser*)0)->~CXMLSOMParser();
    return false;
}
#pragma inline_depth()
#pragma optimize("y", off)

bool XMLRead(CXStr xmlFilePath, CXMLSOMDocumentBase& xmlDocument)   // 0x005ad890
{
    CXMLSOMParser parser(xmlDocument);
    if (parser.ParseFile(xmlFilePath) == 0) {                         // 0x005ad590
        xmlDocument.SetErrorMsg(parser.ErrorMsg);                    // 0x0058e2a0
        return 0;
    }
    return 1;
}
#pragma optimize("y", on)
