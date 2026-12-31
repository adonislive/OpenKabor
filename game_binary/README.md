# eqgame.exe

The TAKP client.
This source builds the original program byte for byte, in four editions.

## Build

You need Windows and Python 3. In this folder, run

    py -3 build.py

The last line must say `RESULT: 4 of 4 outputs equal their editions`.
The first build takes about 10 minutes. The programs are then in the `TAKPv*` folders.

## Find something

- A function: `src\functions\<class or module>\0xADDRESS_Name.cpp`
- Functions the compiler makes by itself: `src\compiler_generated.txt`
- A variable: the `<folder>_data.cpp` files in `src\functions\`
- A class or struct: `src\include\`
- What changed in each edition: `VersionChanges.txt` in the `TAKPv*` folders
