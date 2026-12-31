/* rdplib_commons.c -- rdplib's zero-filled data after the C runtime's .bss (eqgame 0x0080a740..0x0080b0b3), as C
   tentative definitions: commons, which the linker allocates after every object's .bss (the runtime's too) and
   before the runtime's own commons (___mbcodepage at 0x0080b0b4) -- eqgame's order. A C++ file cannot make a common.
   Three objects, as eqgame's alignment shows: the pool fields at 0x0080afcc / 0x0080b018 are only 4 / 8-aligned, so
   they are inside one 224-byte array, not commons of their own. Not in the order file (an ordered common goes
   ahead of every .bss contribution). Label: the three are char arrays here because their types (rdp_stat,
   fast_malloc_pool_t[4], list_t) live in rdplib.h, which is C++ and cannot be included in this C file; the C++ files
   declare them with those types and use their rdplib.h names. */
char g_0x0080a740[2176];   /* 0x0080a740..0x0080afbf  rdp_stat_struct: the rdp_stat (0x880 bytes); g_rdp_stat points at it */
char g_0x0080afc0[224];    /* 0x0080afc0..0x0080b09f  g_fast_malloc_pool: the four 0x38-byte fast_malloc_pool_t */
char g_0x0080b0a0[20];     /* 0x0080b0a0..0x0080b0b3  g_malloc_memory: the list_t of the big allocations */
