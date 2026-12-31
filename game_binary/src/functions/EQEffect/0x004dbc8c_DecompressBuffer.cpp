
// Test DecompressBuffer @ 0x004dbc8c (105B, __cdecl)
// Writes z_stream fields to global at 0x006f0748, calls inflateInit2_/inflate/inflateEnd

#include "zlib.h"   // zlib 1.1.3's (include/): z_stream, inflateInit2_ 0x00568020, inflate 0x00568150, inflateEnd 0x00567fd0

extern "C" z_stream g_stream;

extern "C" int __cdecl DecompressBuffer(Bytef* input, Bytef* output, uInt inputSize, uInt outputSize)   // 0x004dbc8c
{
    g_stream.next_in = input;
    g_stream.avail_in = inputSize;
    g_stream.total_in = 0;
    g_stream.next_out = output;
    g_stream.avail_out = outputSize;
    g_stream.total_out = 0;
    g_stream.data_type = 0;
    inflateInit2(&g_stream, 15);  // inflateInit2_ 0x00568020; ZLIB_VERSION "1.1.3" 0x00609370, sizeof(z_stream) 0x38
    inflate(&g_stream, Z_FINISH);  // 0x00568150; Z_FINISH = 4
    int total = g_stream.total_out;
    inflateEnd(&g_stream);
    return total;
}
