/* libdes.h -- Verant's two calls into libdes (0x1003d3a0, 0x1003d3c0). The library's own header is des.h. */
#ifndef LIBDES_H
#define LIBDES_H

#ifdef __cplusplus
extern "C" {
#endif
void __cdecl SetEcryptionKey(char *str);
void __cdecl encryptData(void *input, void *output, long length);
#ifdef __cplusplus
}
#endif

#endif
