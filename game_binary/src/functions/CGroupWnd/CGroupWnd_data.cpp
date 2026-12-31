// CGroupWnd_data.cpp -- CGroupWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Names used by several classes: the class with the most referencing objects gets the datum; a tie
// goes to the class of the lowest-address referencing function.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Stored C-name buffers / strings used by address: a C name carries no type; the datum runs to the next
// spelled address with the binary's bytes.
extern "C" { __declspec(selectany) char strings_False[12] = "false\0" "\0" "\0" "5\0" "\0"; }   // 0x005fb6e8 .data, 12 bytes to the next named address; _strings_False (0x005fb6e8); from 0x00403d93, 0x0041f435, 0x0041f4d4; typed (text)
