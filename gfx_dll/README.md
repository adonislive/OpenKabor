# eqgfx_dx8.dll

The 3D graphics library of the TAKP client.
This source builds the original DLL byte for byte.

## Build

You need Windows and Python 3. In this folder, run

    py -3 build_gfx.py

The last line must say `RESULT: 5 of 5 outputs equal their editions`.
The DLLs are then in `build\<edition>\`.

## Find something

- A function: `src\functions\<module>\0xADDRESS_name.c` or `.cpp`
- All functions by name and address: `function_map\functions.csv`
- A struct: `src\include\`
- What changed in each edition: `VersionChanges_3dgfx.txt` in the `TAKPv*` folders
