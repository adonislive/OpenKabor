# The compiler, linker and assembler of the eqgfx_dx8.dll build

Everything the build needs, so that this folder builds by itself. VC6 SP5: `cl.exe` 12.00.8804
with `c2.dll` 12.00.8966, `link.exe` 6.00.8447, MASM 6.13.7299 (`masm613\`). `include\` is the
system headers. `tools\quick_verify_gfx.py` names this folder (`TOOLCHAIN`), so the checker, `link_gfx.py`, `build_gfx.py` and
`find_object_order_gfx.py` all use these. The libraries the link reads are in `..\libs\` (list in `..\libs\readme.md`).

| File | MD5 |
|---|---|
| `cl.exe` | 5a4ec02b439a0e623abe80a6023e3b31 |
| `c1.dll` | 8e0954ca3dfaa384ba5096773436daef |
| `c1xx.dll` | 90b6789d3facaf549b002bf8285ca788 |
| `c2.dll` | 4a52c159d7eae2f4c5063c49908d2383 |
| `MSPDB60.DLL` | 81f220e337b1696323d8eb7fb321f50d |
| `link.exe` | 24323f3eb0d1afa112ee63b100288547 |
| `masm613\ML.EXE` | 2c6183857c6b692fa75d3967b875e4f9 |
| `masm613\ML.ERR` | 8d73e3ce0fa664683460c96e0cd4e3e2 |
| `include\` | 989 files |
