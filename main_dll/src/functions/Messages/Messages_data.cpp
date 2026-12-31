// COMPILE_FLAGS: /O2
// Messages: the zero-filled variables from 0x1028cde0 to 0x10292de8. The section names give them their addresses. "= 0" would put a variable
// elsewhere. What the variables are for: the modules' headers.
#include "Messages.h"

#pragma bss_seg(".datz$1028cde0")
char pack_data[0x2000];                 // 0x1028cde0 (the Mac client's name): the message being put together
#pragma bss_seg(".datz$1028ede0")
char unpackedString[0x2000];            // 0x1028ede0 (our name): the text that unpack_string returns; in the Mac client that function's own variable s
#pragma bss_seg(".datz$10290de0")
char uncompressedString[0x2000];        // 0x10290de0 (our name): the text that unpack_compressed_string returns
#pragma bss_seg(".datz$10292de0")
char *unpack_data;                      // 0x10292de0 (the Mac client's name): the message being read
#pragma bss_seg(".datz$10292de4")
int pack_offset;                        // 0x10292de4 (the Mac client's name): length of the message being put together
#pragma bss_seg(".datz$10292de8")
int unpack_offset;                      // 0x10292de8 (the Mac client's name): read position
#pragma bss_seg()
