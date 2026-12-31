// CMemoryStream.h -- shared class header.
// The stream the CXMLData classes read and write in GetStreamSize / ReadFromStream / WriteToStream. No vtable; no ctor in
// our code (the stream is made outside these classes). Method names and parameters from the Mac symbol table
// (CMemoryStream::GetString(CXStr&), GetString(), PutString(CXStr&), GetStringSize(CXStr&) and the ArrayClass2 forms);
// the size functions take no stream (cdecl, one argument), so they are static. A string in the stream is one length byte,
// the characters, then a NUL; an array is its count (4 bytes), then its elements.
#ifndef CMEMORYSTREAM_H
#define CMEMORYSTREAM_H

#include "CXStr.h"
#include "ArrayClass2.h"

class CMemoryStream {
public:
    static int GetStringSize(CXStr& s);                  // 0x005c4b40 the string's size in the stream: its length + 2
    static int GetStringSize(ArrayClass2<CXStr>& a);     // 0x005c4c90 4 for the count + each string's size
    // Left on purpose (measured): the three UInt32 members take ArrayClass2<int>& (Mac: ArrayClass2<unsigned
    // int>&); with Mac's type here and in their definitions, the callers unchanged, the build stops before the link.
    static int GetUInt32Size(ArrayClass2<int>& a);       // 0x005c4e50 4 for the count + 4 per value
    void  GetString(CXStr& s);                           // 0x005a9330 reads a string into s
    CXStr GetString();                                   // 0x005c4bf0 reads a string
    void  GetString(ArrayClass2<CXStr>& a);              // 0x005c4d30 reads the count, then each string
    void  GetUInt32(ArrayClass2<int>& a);                // 0x005c4ec0 reads the count, then each value
    void  PutString(CXStr& s);                           // 0x005c4b60 writes a string (cut to 0xFF characters first)
    void  PutString(ArrayClass2<CXStr>& a);              // 0x005c4ce0 writes the count, then each string
    void  PutUInt32(ArrayClass2<int>& a);                // 0x005c4e60 writes the count, then each value

    int   Unknown00;                                     // +0x00 unknown: no access found in our code
    char* Cursor;                                        // +0x04 the position: every Get and Put reads or writes at it and moves it on
};                                                       // 0x08 bytes

#endif // CMEMORYSTREAM_H
