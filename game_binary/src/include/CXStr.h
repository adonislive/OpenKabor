// CXStr.h -- shared class header.
// Names: Mac / PPC symbols checked against eqgame's bytes;
// types are still the definers' (the PPC types are noted per line). Member lines were renamed in place, never added
// (the member COUNT of this header changes code). A new type name does too: Mac / PPC's EStringEncoding, CompareCode or CStrRep, each alone, makes CTrackingWnd::CTrackingWnd 0x00437f45 0x352 bytes, not 0x350, and CDisplay::MovePlayer 0x00504765 0xD87, not 0xD7F, so those parameters stay int / int*.
// Forms taken from the survey of 228 local CXStr definitions: the destructor body most files inline
// (`if (rep) FreeRep(rep); rep = 0;`; out-of-line copy 0x00402247), the inline copy ctor with the
// interlocked increment (out-of-line copy 0x0040221d), the const char* ctor declared (0x00575f30).
#ifndef CXSTR_H
#define CXSTR_H

#include "Interlocked.h"

class CXStr {
public:
    int rep;                              // +0x00  CStrRep* (reference-counted)

    CXStr() : rep(0) {}
    CXStr(const char* s);                 // 0x00575f30
    CXStr(const CXStr& src)               // out-of-line copy at 0x0040221d
    {
        int* p = (int*)src.rep;
        if (p) {
            int zero;
            int* volatile vp = p;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = src.rep;
    }
    ~CXStr()                              // out-of-line copy at 0x00402247
    {
        if (rep)
            FreeRep(rep);
        rep = 0;
    }
    void FreeRep(int r);                  // 0x00575dc0 (Mac / PPC / MMOBUGS FreeRep(CStrRep*); as FreeRep(int*), with the destructor above passing (int*)rep, CTrackingWnd::CTrackingWnd 0x00437f45 is 0x352 bytes and CDisplay::MovePlayer 0x00504765 0xD87)
    CXStr& operator=(const CXStr& o);     // 0x00576140
    CXStr& operator=(const char* s);      // 0x00576190
    void operator+=(const char* s);       // 0x00577310 (Zeal's Append and MMOBUGS's void operator+=(const char*))
    void SetEncoding(int enc);            // 0x00577e50 (PPC SetEncoding(EStringEncoding))
    void BlankPreAllocate(int n);         // 0x005770b0
    int PrintString(const char* fmt, ...);    // 0x00578110 (varargs; callgraph CXStr_PrintString)
    operator char*() const;               // 0x00577e80 (Mac / PPC operator char*() const)
    int Compare(const CXStr& other, int mode) const;   // 0x00576380 (PPC Compare(const CXStr&, CompareCode) const; renamed in place)
    int operator==(unsigned char* s) const;   // 0x00576cc0 (Mac / PPC operator==(const char*) const; the parameter stays)
    void operator+=(const CXStr& s);      // 0x005770d0 (callgraph CXStr_operator+=, name shared x4)
    int operator==(const CXStr& o) const; // 0x00576a70 (Mac / PPC operator==(const CXStr&) const)
    char GetStringCharacterAtIndex(int idx);   // 0x005ab0e0 (renamed in place; the label's name; no source names it)
    CXStr(int value, int targetLen, char padChar);            // 0x005760a0 (callgraph CXStr_CXStr, name shared x3)
    void operator+=(char c);              // 0x00577430 (callgraph CXStr_operator+=, name shared x4)
    char GetChar(long idx) const;         // 0x00576210 (Mac / PPC GetChar(long) const)
    int CompareN(const CXStr& other, int n, int flag) const;   // 0x00576950 (Mac / PPC CompareN(const CXStr&, int, CompareCode) const)
    unsigned short GetUnicode(long idx) const;   // 0x005762c0 (MMOBUGS / Mac / PPC GetUnicode(long) const)
    void Delete(long pos, long len);      // 0x00577510 (Mac / PPC Delete(long, long))
    bool Find(char c, int& pos); bool Find(unsigned short c, int& pos);   // 0x00578250, 0x005782d0 (PPC Find(char, int&), Find(wchar_t, int&); one line: this header's line count changes code)
    bool FindLast(char c, int& pos);      // 0x005781d0 (MMOBUGS bool FindLast(char, int&))
    CXStr Right(int n);                   // 0x0041c1ff (PPC and MMOBUGS's list: Right(int) const; Mac has no CXStr::Right)
    long GetLength() const;               // 0x00589360 (MMOBUGS long GetLength() const; PPC GetLength() const)
    CXStr Mid(int start, int count);      // 0x004136d5 (PPC Mid(int, int) const)
    CXStr Left(int n);                    // 0x0041c1e3 (PPC and MMOBUGS's list: Left(int) const; Mac has no CXStr::Left)
    unsigned short SetUnicode(long pos, unsigned short character);   // 0x00576310 (MMOBUGS / Mac / PPC SetUnicode(long, wchar_t))
    void Empty();                         // 0x00570af0 (PPC Empty__5CXStrFv; renamed in place)
    void AddCr();                         // 0x00578530
    int GetEncoding() const;              // 0x00577e40 (Mac / PPC GetEncoding() const)
    bool Find(const CXStr& s, int& pos);  // 0x00578370 (Mac / PPC Find(const CXStr&, int&))
    CXStr Copy(long start, long count) const;   // 0x00577a60 (Mac / PPC Copy(long, long) const)
    void StripAll(char c);                // 0x00577d90
    void SetUpperCase();                  // 0x00577f00
    void operator+=(unsigned short character);   // 0x005774c0 (PPC operator+=(wchar_t); VC6 wchar_t = unsigned short; renamed in place)
    CXStr(char c);                        // 0x00575ef0 (Mac / PPC CXStr(char))
    void Insert(long pos, const CXStr& str);  // 0x005776d0 (Mac / PPC Insert(long, const CXStr&); renamed in place)
    void Insert(long pos, char character);       // 0x005775e0 (Mac / PPC Insert(long, char); renamed in place)
    int operator>(const CXStr& other) const;   // 0x00576e70 (Mac / PPC operator>(const CXStr&) const)
    CXStr(const unsigned short* wstr);    // 0x00576030 (Mac / PPC CXStr(const wchar_t*); VC6's wchar_t is unsigned short)
    CXStr(const char* str, int maxLen);   // 0x00575fa0 (Mac / PPC CXStr(const char*, int))
    char SetChar(long index, char value); // 0x00576250 (Mac / PPC SetChar(long, char))
    void AssureCopy();                    // 0x00575a40 (MMOBugs AssureCopy())
    void Assure(long len, int enc);       // 0x00575a60 (Mac / PPC Assure(long, EStringEncoding))
    int* AllocRepNoLock(long len, int enc);  // 0x00575ce0 (PPC AllocRepNoLock(long, EStringEncoding) -> CStrRep*)
    void FreeRepNoLock(int* r);           // 0x00575e70 (PPC FreeRepNoLock(CStrRep*))
    void CopySelf(long start, long count);   // 0x00577ba0 (Mac / PPC CopySelf(long, long))
    void StripTrailing(char c);           // 0x00577c70 (PPC StripTrailing(char))
    void StripLeading(char c);            // 0x00577d00 (PPC StripLeading(char))
    void Strip(char c);                   // 0x00577e20 (Mac / PPC Strip(char))
    operator unsigned short*() const;     // 0x00577ec0 (Mac / PPC operator wchar_t*() const; VC6 wchar_t = unsigned short. Spelled out here: a wchar_t typedef in this header tips ArrayClass<CListboxColumnTemplate>::Assure 0x00580c00's count effect)
    void SetLowerCase();                  // 0x00577f70 (PPC SetLowerCase())
    int ConvertToInt();                   // 0x00577fe0 (PPC ConvertToInt())
    static int Utf8ToUnicode(const char* src, unsigned short* dst, int cap);      // 0x00578560 (Mac / PPC Utf8ToUnicode(const char*, wchar_t*, int))
    static int UnicodeToUtf8(const unsigned short* src, char* dst, int cap);      // 0x00578700 (PPC UnicodeToUtf8(const wchar_t*, char*, int))
    static int LenUnicodeToUtf8(const unsigned short* src);   // 0x005786c0 (MMOBUGS LenUnicodeToUtf8(const unsigned short*); the label's name; takes the member slot line 47 freed)
};

CXStr operator+(const char* s, const CXStr& src);       // 0x00408195
CXStr operator+(const CXStr& source, const char* str);  // 0x00408208

#endif // CXSTR_H
