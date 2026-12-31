/* A table nothing uses; not recovered code, and the name is ours. The linker sets the size of .reloc (0x77c4 in the DLL) before it drops what
   nothing uses: 2 bytes for each place that holds an address, also in what it drops afterwards, and a share for each page. What the original's
   linker dropped had 459 such places more than our stand-ins for it (the *_unused files) and the unused functions of zlib and libdes. This table
   stands for them: the linker counts its addresses and drops it, so the DLL has nothing of it. If a file with other address places is added, changed
   or taken out, the number has to be found again: add (0x77c4 - the size build_main.py gives for .reloc) / 2 to it. eqgfx has the same: T3dmem_unused3.c. */
#define A8(x)   x, x, x, x, x, x, x, x
#define A64(x)  A8(x), A8(x), A8(x), A8(x), A8(x), A8(x), A8(x), A8(x)

__declspec(selectany) void *unused_reloc_size[459] = {
    A64(unused_reloc_size),
    A64(unused_reloc_size),
    A64(unused_reloc_size),
    A64(unused_reloc_size),
    A64(unused_reloc_size),
    A64(unused_reloc_size),
    A64(unused_reloc_size),
    A8(unused_reloc_size),
    unused_reloc_size,
    unused_reloc_size,
    unused_reloc_size
};
