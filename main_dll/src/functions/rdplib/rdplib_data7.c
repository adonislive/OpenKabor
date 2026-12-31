/* COMPILE_FLAGS: /O2 */
/* rdplib: three common variables, which only a C file makes. The linker puts them after the C runtime's data; the order of the lines here doesn't
   matter. Only the sizes count here; the types are rdplib.h's. */

char rdp_stat_struct[0x880];       /* 0x102a61a0 (the Mac client's name): an rdp_stat, the counters g_rdp_stat points to */
char g_fast_malloc_pool[4 * 0x3c]; /* 0x102a6a20 (the Mac client's name): four fast_malloc_pool_t */
char g_malloc_memory[0x18];        /* 0x102a6b20 (the Mac client's name): a list_t, the big blocks fast_malloc_raw cuts up */
