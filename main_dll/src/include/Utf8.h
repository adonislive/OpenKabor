// Utf8.h -- UTF-8 to wide text and back (0x1002c6a0..0x1002c92c). The Mac client's names: IncommingConvert (spelled so), OutgoingConvert,
// UTF8_charSize, UTF8_valid, UTF8_charSizeArray, in_buffer and out_buffer. UTF8_charValid is the PPC client's name, UTF8_encodeChar ours.
#ifndef UTF8_H
#define UTF8_H

#include <stddef.h>

extern wchar_t emptyWideText[];         // 0x1005e12c: the empty text L"", in UI_data.cpp; nothing writes to it
extern char UTF8_charSizeArray[];       // 0x10059088: how many bytes a character has, by bits 2 to 5 of its first byte
extern wchar_t in_buffer[0x20000];      // 0x1022c990: the text that IncommingConvert returns
extern char out_buffer[0x20000];        // 0x1026ccb8: the text that OutgoingConvert returns

int __cdecl UTF8_charSize(const unsigned char *text);
int __cdecl UTF8_charValid(const unsigned char *text);
int __cdecl UTF8_valid(unsigned char *text);
wchar_t * __cdecl IncommingConvert(const char *text);
int __cdecl UTF8_encodeChar(wchar_t character, char *to);
char * __cdecl OutgoingConvert(const wchar_t *text);

#endif
