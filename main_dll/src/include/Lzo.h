/* Lzo.h -- the LZO library's unpacker (0x10034510). The names are the library's own. */
#ifndef LZO_H
#define LZO_H

#define LZO_E_OK 0
#define LZO_E_INPUT_OVERRUN (-4)
#define LZO_E_INPUT_NOT_CONSUMED (-8)

#ifdef __cplusplus
extern "C" {
#endif
int __cdecl lzo1x_decompress(const unsigned char *in, unsigned int in_len, unsigned char *out, unsigned int *out_len, void *wrkmem);
#ifdef __cplusplus
}
#endif

#endif
