# eqmain.dll

The part of the TAKP client before you enter the game: start menu, login, server list and options.
This source builds the original DLL byte for byte.

## Build

You need Windows and Python 3. In this folder, run

    py -3 build_main.py

The last line must end in `THE SAME -> build\full\eqmain.dll`.

## Find something

- A function: `src\functions\<folder>\0xADDRESS_name.c` or `.cpp`
- All functions by name and address: `function_map\functions.csv`
- A variable: `function_map\data_names.csv`
- A struct: `src\include\`
