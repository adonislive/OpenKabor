// CXMLSOMDocumentBase_data.cpp -- CXMLSOMDocumentBase's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Short strings whose callers declare them int: the whole string + NUL lies inside the 4 bytes, so an
// int with the binary's 4 bytes owns all of it (the comment shows the text).
__declspec(selectany) int g_0x0062ae90 = 6581829;   // 0x0062ae90; the bytes are the string "End"; from 0x0058e8d0; SF
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x00809d08 .data zero-fill, 24 bytes to the next named address; _g_0x00809d08; reached at 1 address(es); from 0x00591a10, 0x00591a50, 0x00591b00, 0x00591c40
#pragma bss_seg(".datz$00809d08")
extern "C" { char g_CXMLSOMAllocLock[24]; }   // 0x00809d08 zero-fill: placed by its section name; with g_CXMLSOMAllocLockDepth, Mac / MMOBUGS's CXMLSOMNode::mutexAccess (a CMutexSync)
#pragma bss_seg()
// Stored C-name buffers / strings used by address: a C name carries no type; the datum runs to the next
// spelled address with the binary's bytes.
// Strings the callers once spelled const but the binary keeps writable in .data: callers now spell
// extern char g[]; the datum runs to the next spelled address with the binary's bytes.
__declspec(selectany) char strings_Int[16] = "int\0" "ElementType";   // 0x0062ad10 .data, 16 bytes to the next named address; ?strings_Int (0x0062ad10)@@3PADA; from 0x00590700; typed (text)
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char string_Word[8] = "word\0" "\0" "\0"; }   // 0x0060fc40 .data, 8 B no definition of ours covered (after ?g_0x0060fc38@@3PADA); text 'word'; typed (text)
extern "C" { __declspec(selectany) char strings_EverQuestDataTypes[56] = "EverQuestDataTypes\0" "\0" "xmlns:dt\0" "\0" "\0" "\0" "EverQuestData\0" "\0" "\0" "xmlns\0" "\0"; }   // 0x0062ad68 .data, 56 B no definition of ours covered (after ?g_0x0062ad5c@@3PADA); typed (text)
extern "C" { __declspec(selectany) char strings_XMLMergeExpectedASchemaSectionInOtherDoc[116] = "XMLMerge() Expected a Schema section in other document\0" "\0" "XMLMerge() Expected a Schema section in original document\0" "\0"; }   // 0x0062ae04 .data, 116 B no definition of ours covered (after ?g_0x0062adf8@@3PADA); typed (text)
extern "C" { __declspec(selectany) char strings_SchemaErrorExpectingElementTypeXsdSimple[140] = "Schema error - Expecting ElementType|xsd:simpleType\0" "xsd:simpleType\0" "\0" "Expected xmlns:dt=EverQuestDataTypes\0" "\0" "\0" "\0" "Expected xmlns=EverQuestData\0" "\0" "\0"; }   // 0x0062b258 .data, 140 B no definition of ours covered (after ?g_0x0062b230@@3PADA); RAW POINTERS: 1 address-like words written as numbers; typed (text)
extern "C" {  }   // 0x00809d04 zero-fill, 4 B no definition of ours covered (after ?g_0x00809d01@@3DA)
#pragma bss_seg(".datz$00809d04")
extern "C" { unsigned char g_0x00809d04[4]; }   // 0x00809d04 zero-fill: placed by its section name
#pragma bss_seg()
