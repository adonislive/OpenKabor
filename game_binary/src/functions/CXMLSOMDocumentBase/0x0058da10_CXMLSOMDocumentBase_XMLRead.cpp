#include "CXStr.h"   // the shared CXStr (CXStr checklist item 12), before any optimize pragma
#pragma inline_depth(0)
void tu_context_0058da10(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file: CXStr's copy ctor compiled out of line first (as 0x0058d2b0)
#pragma inline_depth()
// 0x0058b070 Init / 0x00590b20 ValidateSchema / 0x0058dc90 XMLProcessComposite: declared on CXMLSOMDocumentBase below with the definers' names (CXMLSOMDocumentBase.h)
// 0x0058da10 CXMLSOMDocumentBase::XMLRead (Mac XMLRead(CXStr, CXStr, CXStr); MMOBUGS XMLRead(CXStr*, CXStr*, CXStr*) at 0x58DA10;
// Zeal hooks it as XMLReadNoValidate, 0x0058d640's name): CSidlManager::LoadSidl 0x005992c0 reads the UI file with it. Empties the
// document (Init 0x0058b070) and reads the skin directory + the file name (::XMLRead 0x005ad890; when it is missing, a warning
// (LogUIError 0x00435eae) and the default-skin directory + the name), then its Composite includes (XMLProcessComposite 0x0058dc90),
// then checks the schema (ValidateSchema 0x00590b20); returns whether all of it passed
// Source shape: eqgame inlines ~CXStr on the failure paths and calls it (0x00402247) for all four strings on the success path, and
// inlines only the default-skin directory's copy for XMLProcessComposite 0x0058dc90; the three parameters are this file's CXStr, and CXStrV is
// only XMLProcessComposite 0x0058dc90's parameter type here, built by its inline copy, whose 22 reads that do nothing set the inlining; /Ot (the
// pragma) is needed
#include "Interlocked.h"
#include "EQMisc.h"   // DoesFileExist 0x004f2aa1


extern "C" void __cdecl LogUIError(char* msg);    // 0x00435eae; LogUIError

// out-of-line copy ctor type (copies call 0x0040221d, a separate COMDAT)
// operator+= is called as x.operator+=(...): with both += overloads declared, the infix form x += y gives other code (89 bytes more in XMLReadNoValidate 0x0058d640; measured).

// inline copy ctor type (its reference count raised inline) -- for the inline-copied param defaultPath
// Left on purpose (measured): CXStrV is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies (with their dead-read knobs) that this function's code expands.
struct CXStrV {
    int rep;
    CXStrV(const CXStr& src) { (void)(((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21]);   // inline-cost knob (dead reads, DCE'd; passing range 20-24)
        int p = src.rep;
        if (p) {
            int* volatile vp = (int*)p;
            int zero;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = src.rep;
    }
    ~CXStrV() { if (rep) ((CXStr*)this)->FreeRep(rep); rep = 0; }   // 0x00575dc0
};

CXStr operator+(const CXStr& a, const CXStr& b);   // 0x004136f2

#include "CXMLSOMDocumentBase.h"

bool XMLRead(CXStr xmlFilePath, CXMLSOMDocumentBase& xmlDocument);   // the definer's C++ declaration (0x005ad890_XMLRead.cpp) // 0x005ad890

#pragma optimize("t", on)
// 0x0058da10
bool CXMLSOMDocumentBase::XMLRead(CXStr directoryPath, CXStr defaultPath, CXStr filename)
{
    Init();   // 0x0058b070
    CXStr filePath = directoryPath + filename;   // 0x004136f2
    if (!DoesFileExist((const char*)((char*)filePath))) {   // 0x00577e80
        CXStr errStr;
        errStr = "Warning: file ";   // 0x00576190; 0x005fcc68
        errStr.operator+=(*(CXStr*)&filename);   // 0x005770d0
        errStr.operator+=(" not found in directory ");   // 0x00577310; 0x005fcc4c
        errStr.operator+=(*(CXStr*)&directoryPath);   // 0x005770d0
        errStr.operator+=(".  Attempting to use file from Default skin.");   // 0x00577310; 0x005fcc1c
        LogUIError((char*)errStr);   // 0x00435eae; 0x00577e80
        filePath = *(CXStr*)&defaultPath + filename;   // 0x00576140, 0x004136f2
    }
    if (!((char (__cdecl*)(CXStr, CXMLSOMDocumentBase*))::XMLRead)(filePath, this)) {   // 0x005ad890 (called in this file's own char (CXStr, CXMLSOMDocumentBase*) form)
        return 0;
    }
    if (!(this->*(char (CXMLSOMDocumentBase::*)(CXStr, CXStrV))&CXMLSOMDocumentBase::XMLProcessComposite)(directoryPath, defaultPath)) {   // 0x0058dc90 (definer: bool (CXStr, CXStr); defaultPath still copied as CXStrV)
        return 0;
    }
    if (!this->ValidateSchema()) {   // 0x00590b20
        return 0;
    }
    return 1;
}
#pragma optimize("", on)
