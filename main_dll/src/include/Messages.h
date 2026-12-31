// Messages.h -- putting messages together and reading them (0x100307b0..0x10030ab8). pack_begin,
// pack_long, pack_string, unpack_begin, unpack_long and unpack_string are the Mac client's names; the others are ours, in the same style.
#ifndef MESSAGES_H
#define MESSAGES_H

extern char pack_data[0x2000];           // 0x1028cde0: the message being put together
extern char unpackedString[0x2000];      // 0x1028ede0: the text that unpack_string returns; in the Mac client it is a variable inside that function, called s
extern char uncompressedString[0x2000];  // 0x10290de0: the text that unpack_compressed_string returns
extern char *unpack_data;                // 0x10292de0: the message being read
extern int pack_offset;                  // 0x10292de4: length of the message being put together
extern int unpack_offset;                // 0x10292de8: read position

void __cdecl pack_begin(int code);
void __cdecl pack_byte(char value);
void __cdecl pack_long(int value);
void __cdecl pack_string(const char *text);
void __cdecl pack_bytes(const void *data, int size);
void __cdecl unpack_begin(void *message);
char __cdecl unpack_byte();
unsigned short __cdecl unpack_word();
unsigned int __cdecl unpack_long();
char * __cdecl unpack_string();
char * __cdecl unpack_compressed_string();
void __cdecl unpack_bytes(void *to, int size);

// for unpack_compressed_string; at 0x100344e0, far after the others in the DLL
int __cdecl decompressData(const char *from, unsigned short size, char *to);

#endif
