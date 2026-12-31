
// 0x004d574a SharedString_operator=
// MMOBUGS (EQClasses.cpp:4582, between the constructor and destructor, as here) and Mac (__ZN12SharedStringaSERKS_) make it the
// assignment; ours was copyStringReference(SharedString*). It shares the source's array and copies m_flag. Callers:
// FilePath::FilePath 0x004d5659 and 0x004d5787, PackFS::addFileSystem 0x00564f60.
// thiscall: ECX=this, 1 stack param (RET 4)
// EBP frame, ESI=sourceString, EDI=this
// Pass-by-value CXStr arg to incrementReferenceCount

#pragma optimize("y", off)

#include "SharedString.h"

struct CXStr_csr {
    int ptr;
    CXStr_csr(const CXStr_csr& other) {
        int p = other.ptr;
        ptr = p;
        if (p) {
            (*(int*)(p + 4))++;
        }
    }
    ~CXStr_csr() { ptr = 0; }
};

struct SmartPtrArg_4d6ac6;
struct Holder_4d6ac6 {   // definer's declaration (?assignReference@Holder_4d6ac6@@QAEPAU1@USmartPtrArg_4d6ac6@@@Z)
    Holder_4d6ac6* assignReference(SmartPtrArg_4d6ac6 source);   // 0x004d6ac6
};

SharedString& SharedString::operator=(const SharedString& sourceString)   // 0x004d574a
{
    CXStr_csr* temp = (CXStr_csr*)&sourceString;
    (((Holder_4d6ac6*)this)->*(void (Holder_4d6ac6::*)(CXStr_csr))&Holder_4d6ac6::assignReference)(*temp);   // 0x004d6ac6 (definer's parameter / return types differ)
    m_flag = sourceString.m_flag;
    return *this;
}
