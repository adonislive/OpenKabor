// COMPILE_FLAGS: /O2 /DMSDOS vc5
/* Verant's two calls into libdes, between rdplib and libdes in the DLL. Like libdes they give the DLL's bytes only with VC5.
   new_dll_main calls the first; what sends logins, codes, PINs and registrations calls the second. */
#include <string.h>
#include "des.h"
#include "libdes.h"

#pragma bss_seg(".datz$102a5d68")   /* the link puts zero-filled variables in order by this name */
des_cblock encryption_key; /* 0x102a5d68 (the Mac client's name): the key that 0x1003d3a0 makes from its text */
#pragma bss_seg()

// 0x1003d3a0 SetEcryptionKey (the Mac client's name) -- makes the key for encryptData from a text
void __cdecl SetEcryptionKey(char *str)
	{
	des_string_to_key(str, &encryption_key); /* 0x102a5d68 */
	}

// 0x1003d3c0 encryptData (our name) -- encrypts length bytes with DES in CBC mode; the key is also the first block's start value.
// output gets a multiple of 8 bytes
void __cdecl encryptData(void *input, void *output, long length)
	{
	des_cblock key;
	des_key_schedule ks;

	memcpy(key, encryption_key, sizeof(key)); /* 0x102a5d68 */
	des_set_key(&key, ks);
	des_ncbc_encrypt(input, output, length, ks, &key, DES_ENCRYPT); /* 0x1003d530 */
	}
