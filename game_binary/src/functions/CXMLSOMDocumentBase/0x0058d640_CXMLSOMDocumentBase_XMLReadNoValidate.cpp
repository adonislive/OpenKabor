// 0x0058d640 CXMLSOMDocumentBase::XMLReadNoValidate (Mac, MMOBUGS int XMLReadNoValidate(CXStr, CXStr, CXStr); Zeal hooks it as
// XMLRead, 0x0058da10's name): XMLProcessComposite 0x0058dc90 reads each included file with it. Empties the document (Init
// 0x0058b070) and reads the file (::XMLRead 0x005ad890): the skin directory + the file name, or the name alone when it starts with \ or
// /; when that is missing, a warning (LogUIError 0x00435eae) and the default-skin directory + the name, and in the AVATAR client a
// second warning and -1 when that is missing too. Then its Composite includes (XMLProcessComposite 0x0058dc90); no schema check.
// Returns 1, or 0 when a read failed
// Source shape: as XMLRead 0x0058da10 (the next function of the same source file): the three parameters are this file's CXStr (its
// out-of-line copy 0x0040221d); CXStrV is only XMLProcessComposite 0x0058dc90's parameter type here, built by its inline copy. Reads that do
// nothing set the inlining: 6 in ~CXStr, 20 in that copy (measured: 6 / 16 to 22 and 4 / 40 give eqgame's bytes)
#include "Interlocked.h"
#include "EQMisc.h"   // DoesFileExist 0x004f2aa1


extern "C" void __cdecl LogUIError(char* msg);    // 0x00435eae; LogUIError
char __cdecl IsAvatarClient(void);   // definer's C++ declaration; 0x0043764e

// Left on purpose: CXStrRep is the CXStr rep's layout (the reference count, the allocated size, the length, ...); the source has
// no class for the rep (CXStr.h keeps it as int rep), so this file declares the part it reads.
struct CXStrRep {
    int rc;        // +0x0
    int alloc;     // +0x4
    int len;       // +0x8
    int typ;       // +0xc
    int f10;       // +0x10
    char d[1];     // +0x14
};

// Left on purpose (measured, see the head comment): this file's own CXStr (the CXStr.h members it uses): its inline dtor's
// dead-read knob and the out-of-line copy constructor give this function's inlining.
// out-of-line copy ctor type (copies call 0x0040221d, a separate COMDAT)
// operator+= is called as x.operator+=(...): with both += overloads declared, the infix form x += y gives other code (89 bytes more; measured).
class CXStr { public:
    int rep;
    CXStr() : rep(0) {}
    CXStr(const CXStr& src) throw();         // 0x0040221d (out of line, defined once)
    void operator+=(const CXStr& rhs);   // 0x005770d0
    void operator+=(const char* s);   // 0x00577310
    CXStr& operator=(const char* s);   // 0x00576190
    CXStr& operator=(const CXStr& src);   // 0x00576140
    operator char*() const;   // 0x00577e80
    void FreeRep(int r);   // 0x00575dc0
    long GetLength() const;   // 0x00589360
    char GetChar(long i) const;   // 0x00576210
    ~CXStr() { (void)(((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5]); if (rep) FreeRep(rep); rep = 0; }   // 0x00575dc0
};

// inline copy ctor type (its reference count raised inline) -- for the inline-copied param defaultPath
// Left on purpose (measured): CXStrV is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct CXStrV {
    int rep;
    CXStrV(const CXStr& src) { (void)(((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19]);
        int p = src.rep;
        if (p) {
            int* volatile vp = (int*)p;
            int zero;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = src.rep;
    }
    ~CXStrV() {
        int d1, d2, d3, d4, d5;
        d1 = rep; d2 = rep; d3 = rep; d4 = rep; d5 = rep;
        if (rep) ((CXStr*)this)->FreeRep(rep);   // 0x00575dc0
        rep = 0;
    }
};

CXStr operator+(const CXStr& a, const CXStr& b);   // 0x004136f2

struct XMLDocument {
};
class CXMLSOMDocumentBase {   // definers' declarations (CXMLSOMDocumentBase.h)
public:
    void Init();                                      // 0x0058b070
    int XMLReadNoValidate(CXStr directoryPath, CXStr defaultPath, CXStr filename);   // 0x0058d640 (this file; the name 0x0058dc90 calls)
protected:
    bool XMLProcessComposite(CXStr directoryPath, CXStr defaultPath); // 0x0058dc90 (protected, as CXMLSOMDocumentBase.h)
    friend struct XMLDocument;                        // XMLDocument: the type this file passes ::XMLRead 0x005ad890 (its own form)
};

bool XMLRead(CXStr xmlFilePath, CXMLSOMDocumentBase& xmlDocument);   // the definer's C++ declaration (0x005ad890_XMLRead.cpp) // 0x005ad890

#pragma optimize("t", on)
int CXMLSOMDocumentBase::XMLReadNoValidate(CXStr directoryPath, CXStr defaultPath, CXStr filename)   // 0x0058d640
{
    this->Init();   // 0x0058b070
    CXStr filePath = directoryPath + filename;   // 0x004136f2
    if (filename.rep != 0 && filename.GetLength() > 0) {   // 0x00589360
        char c;
        if (((CXStrRep*)filename.rep)->typ == 0) c = ((CXStrRep*)filename.rep)->d[0];
        else c = filename.GetChar(0);   // 0x00576210
        if (c == '\\') goto setpath;
    }
    if (filename.rep != 0 && filename.GetLength() > 0) {   // 0x00589360
        char c;
        if (((CXStrRep*)filename.rep)->typ == 0) c = ((CXStrRep*)filename.rep)->d[0];
        else c = filename.GetChar(0);   // 0x00576210
        if (c == '/') goto setpath;
    }
    goto afterpath;
setpath:
    filePath = (filename);   // 0x00576140
afterpath:
    if (!DoesFileExist((const char*)((char*)filePath))) {   // 0x00577e80
        CXStr warning;
        warning = "Warning: file ";   // 0x00576190; 0x005fcc68
        warning.operator+=(*(CXStr*)&filename);   // 0x005770d0
        warning.operator+=(" not found in directory ");   // 0x00577310; 0x005fcc4c
        warning.operator+=(*(CXStr*)&directoryPath);   // 0x005770d0
        warning.operator+=(".  Attempting to use file from Default skin.");   // 0x00577310; 0x005fcc1c
        LogUIError((char*)warning);   // 0x00435eae; 0x00577e80
        filePath = (*(CXStr*)&defaultPath + filename);   // 0x00576140, 0x004136f2
        if (IsAvatarClient() && !DoesFileExist((const char*)((char*)filePath))) {   // 0x0043764e; 0x00577e80
            CXStr warning2;
            warning2 = "Warning: file ";   // 0x00576190; 0x005fcc68
            warning2.operator+=(*(CXStr*)&filename);   // 0x005770d0
            warning2.operator+=(" not found in directory ");   // 0x00577310; 0x005fcc4c
            warning2.operator+=(*(CXStr*)&defaultPath);   // 0x005770d0
            warning2.operator+=(".  Ignoring error in AVATAR client.");   // 0x00577310; 0x0062ada0
            LogUIError((char*)warning2);   // 0x00435eae; 0x00577e80
            return -1;
        }
    }
    if (!((char (__cdecl*)(CXStr, XMLDocument*))XMLRead)(filePath, (XMLDocument*)this)) {   // 0x005ad890 (called in this file's own char (CXStr, XMLDocument*) form)
        return 0;
    }
    if (!(this->*(char (CXMLSOMDocumentBase::*)(CXStr, CXStrV))&CXMLSOMDocumentBase::XMLProcessComposite)(directoryPath, defaultPath)) {   // 0x0058dc90 (definer: bool (CXStr, CXStr); defaultPath still copied as CXStrV)
        return 0;
    }
    return 1;
}
#pragma optimize("", on)
