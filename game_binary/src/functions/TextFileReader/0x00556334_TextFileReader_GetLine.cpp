
// 0x00556334 TextFileReader::GetLine (Mac, PPC; our earlier form was on the stand-in struct TextFileReader_t)
#include "TextFileReader.h"
void* __cdecl UTF8_strncpy(char* dest, char* src, int maxLen);   // definer's C++ declaration; 0x00555b2a
void TextFileReader::GetLine(char* dest, int maxLen) { UTF8_strncpy(dest, buffer, maxLen); }   // 0x00556334; UTF8_strncpy 0x00555b2a
