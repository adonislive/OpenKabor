# The compiler, linker and resource compiler of the eqmain.dll build

Everything the build needs, so that this folder builds by itself. VC6 SP5: `cl.exe` 12.00.8804 with `c2.dll` 12.00.8966, `link.exe` 6.00.8447.
`include\` is the system headers. `tools\quick_verify_main.py` names this folder (`TOOLCHAIN`), so the checker, `link_main.py` and `build_main.py` all use these.
The libraries the link reads are in `..\libs\` (list in `..\libs\readme.md`).

- **The build needs:** the files at the top, `include\`, and `vc5_sp3\`: libdes's files (`// COMPILE_FLAGS: ... vc5`) are compiled with VC5 SP3's passes.
- **The build does not need:** `other_c2\` (only the checker's `--c2` option) and `masm613\` (the checker names it; eqmain has no `.asm` file).

| File | MD5 |
|---|---|
| `cl.exe` | 5a4ec02b439a0e623abe80a6023e3b31 |
| `c1.dll` | 8e0954ca3dfaa384ba5096773436daef |
| `c1xx.dll` | 90b6789d3facaf549b002bf8285ca788 |
| `c2.dll` | 4a52c159d7eae2f4c5063c49908d2383 |
| `MSPDB60.DLL` | 81f220e337b1696323d8eb7fb321f50d |
| `link.exe` | 24323f3eb0d1afa112ee63b100288547 |
| `cvtres.exe` | df46eef3aef83b226e309dede91a57f2 |
| `RC.EXE` | 348493a159d4f2063a62097c41d99b53 |
| `RCDLL.DLL` | a6060e5c881865daa6f1b406b050bb5a |
| `masm613\ML.EXE` | 2c6183857c6b692fa75d3967b875e4f9 |
| `masm613\ML.ERR` | 8d73e3ce0fa664683460c96e0cd4e3e2 |
| `vc5_sp3\c1.dll` | 60ecef0625b07cc7b41f18fc38f7c2ed |
| `vc5_sp3\c1xx.dll` | 9ff7b22ca94b32dc6e46ca125e471405 |
| `vc5_sp3\c2.exe` | 36158db152313acf3e0031216114b419 |
| `vc5_sp3\mspdb50.dll` | e79b2e4071a605cb6e730b00814618ae |
| `other_c2\rtm_8168\c1.dll` | 5ce8216709217161df2a122c9d5a4a1f |
| `other_c2\rtm_8168\c1xx.dll` | 3762ac207e212add684e560c61b8f699 |
| `other_c2\rtm_8168\c2.dll` | 4aaf40294ca129dad892fc06a4ecfd50 |
| `other_c2\procpack_9044\c2.dll` | 02f6918d2058ad1739cdd9fe32784e99 |
| `include\` | 989 files |
