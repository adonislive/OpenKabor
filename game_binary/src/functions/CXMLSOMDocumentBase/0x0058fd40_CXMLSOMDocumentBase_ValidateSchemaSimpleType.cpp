// 0x0058fd40 CXMLSOMDocumentBase::ValidateSchemaSimpleType -- parses one simple type and appends it to the schema
// The members are the real CXStr (CXStr close-out)
// the inline cost is set by the 32 dead reads in CXMLSOMSimpleType's inline ctor below (moved there; 30-34 identical).
// (kept-copy check): CXMLSOMDocumentBase.h (and with it ArrayClass2.h's ArrayClass2<CXStr>::Reset) under
// #pragma optimize("t", on), CXStr.h first, as in the producer 0x005ad890, so the Reset copy this file emits takes the
// binary's form (0x0058a260); the declarations below stay in the default state as before, "t" again at the function.
// (Was: the header first, "t" only at the function.)
#include "CXStr.h"
#pragma optimize("t", on)
#include "CXMLSOMDocumentBase.h"
#pragma optimize("", on)
// The local is the real CXMLSOMSimpleType (was the view ParseLocals_fd40, same members in the same
// order), its ctor / dtor inline here as the original inlines both in this function; the dtor's out-of-line copy (the EH
// unwind's) is then ??1CXMLSOMSimpleType 0x0058ff40 from this file -- eqgame has it right after this main. The ctor stays in
// the default state where the view's ctor was; the dtor under "t" as the view's implicit one was made (the file ends under "t").
inline CXMLSOMSimpleType::CXMLSOMSimpleType() : EnumValues(0x20) { (void)(((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31]); }   // (placement): dead reads = the inline cost; 30-34 give identical code
#pragma optimize("t", on)
inline CXMLSOMSimpleType::~CXMLSOMSimpleType() {}   // 0x0058ff40
bool CXMLSOMDocumentBase::ValidateSchemaSimpleType()   // 0x0058fd40
{
    CXMLSOMSimpleType L;
    if (!ValidateSchemaSimpleTypeNode(*(CXMLSOMSimpleType*)(&L.Name)))   // 0x0058e8d0
        return 0;
    ArrayClass2<CXMLSOMSimpleType>* arr = &Schema.SimpleTypes;   // the schema's simple types
    int idx = arr->Count;
    if (idx >= 0) {
        arr->Assure(idx + 1); // 0x00592920
        if (arr->Valid)
            arr->Count = idx + 1;
        if (arr->Valid) {
            CXMLSOMSimpleType* rec = &arr->Pages[idx >> arr->PageShift][arr->PageMask & idx];
            rec->Name = L.Name;   // 0x00576140
            rec->Base = L.Base;   // 0x00576140
            rec->EnumValues = L.EnumValues;   // 0x005924b0
            rec->Unknown24 = L.Unknown24;   // 0x00576140
            rec->Unknown28 = L.Unknown28;   // 0x00576140
        }
    }
    return 1;
}
// (placement): the file ends under "t", so the ~ArrayClass2<CXStr> copy instantiated at the end of the file takes the binary's form (Reset inlined, 0x0058a260)
