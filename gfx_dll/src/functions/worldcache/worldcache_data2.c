/* COMPILE_FLAGS: /O2 */
/* The two names worldcache keeps. They stand behind the C runtime's variables: the linker puts those there that a C file defines without a
   value and without a section name. The linker orders them by their names: as g_szTextureCacheFileName or g_szTextureCacheFile the
   second came first. */
#include <windows.h>

char g_szTextureCachePath[MAX_PATH];      /* 0x10a510e0: the folder of the cache files */
char g_szTextureCacheName[MAX_PATH];      /* 0x10a51200: the name of the open one; both sizes are our reading: 0x104 bytes, and the
                                              next one begins at a multiple of 0x20, 0x120 further on, as the variable
                                              after this one does (0x10a51320) */
