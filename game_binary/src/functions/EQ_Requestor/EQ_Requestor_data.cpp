// EQ_Requestor_data.cpp -- EQ_Requestor's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Stored .data strings (DSTR): the bytes are the binary's, up to and including the NUL.
// Names used by several classes: most referencing objects, tie -> lowest-address referencer.
// C names stored in .rdata: extern const inside extern "C" so each lands in .rdata like the binary
// (a C name carries no type or const); type = the one most referencing files declare (tie -> the lowest-address file).
extern "C" {
}
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char strings_Bbcomp1Bmp[40] = "bbcomp1.bmp\0" "outchsel.bmp\0" "\0" "\0" "\0" "main9.bmp\0" "\0"; }   // 0x00600ec4 .data, 40 B no definition of ours covered (after ??_C@_0N@MDPM@bbblank1?4bmp?$AA@); typed (text)
extern "C" { __declspec(selectany) char strings_SpelgemsBmp[80] = "spelgems.bmp\0" "\0" "\0" "\0" "spelicon.bmp\0" "\0" "\0" "\0" "main8.bmp\0" "\0" "\0" "main7.bmp\0" "\0" "\0" "main6.bmp\0" "\0" "\0" "main5.bmp\0" "\0"; }   // 0x00600efc .data, 80 B no definition of ours covered (after ?g_0x00600eec@@3PADA); typed (text)
