/* COMPILE_FLAGS: /O2 */
/* A table nothing uses; not recovered code. The linker sets the size of .reloc (0xf05a in the DLL) before it drops what nothing uses: 8
   bytes for each page and 2 for each place that holds an address, also in what it drops afterwards. The functions the original dropped had
   1445 such places more than the ones we know of (the *_unused files). This table stands for them: the linker counts its addresses and
   drops it, so the DLL has nothing of it. If a file with other address places is added or taken out, the number has to be found again:
   half of what the size of .reloc in build_gfx.py's result lacks. */
#define A4(x) x, x, x, x
#define A19(x) A4(x), A4(x), A4(x), A4(x), x, x, x
#define A76(x) A4(A19(x))

/* 19 * 76 + 1 = 1445 */
__declspec(selectany) void* unused_reloc_size[1445] = { A19(A76(unused_reloc_size)), unused_reloc_size };
