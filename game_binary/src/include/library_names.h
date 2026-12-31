// library_names.h -- library (C runtime) functions the game code calls, at their eqgame.exe addresses (
//). data_names.txt points at these lines so the name map knows their library names; the real definitions
// come from the C runtime library at link time. No game file needs to include it.
#ifndef LIBRARY_NAMES_H
#define LIBRARY_NAMES_H

void* __cdecl operator new(unsigned int);   // 0x005c675d  ??2@YAPAXI@Z
void __cdecl operator delete(void*);        // 0x005c63b3  ??3@YAXPAX@Z

// C runtime functions (libcmt.lib, verified by comparing the library's code with the original's bytes) and
// IMM32 linker stubs (jmp [import slot], verified against the import table). row 3.
extern "C" void __cdecl _chkstk(void);                                      // 0x005c6c20  __chkstk  stack probe; libcmt code == original (the callgraph label malloc is wrong)
extern "C" int __cdecl toupper(int);                                        // 0x005c950e  _toupper  libcmt code == original
extern "C" double __cdecl fmod(double, double);                             // 0x005c7770  _fmod  libcmt code == original
extern "C" double __cdecl ceil(double);                                     // 0x005c76a1  _ceil  libcmt code == original
extern "C" double __cdecl floor(double);                                    // 0x005c75d2  _floor  libcmt code == original
extern "C" int __cdecl _except_handler3(void*, void*, void*, void*);        // 0x005ca77c  __except_handler3  libcmt code == original
extern "C" char* __cdecl strcpy(char*, const char*);                        // 0x005c63c0  _strcpy  libcmt code == original
extern "C" int __cdecl sprintf(char*, const char*, ...);                    // 0x005c5f6c  _sprintf  libcmt code == original
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);          // 0x005c6c50  _memcpy  libcmt code == original
extern "C" char* __cdecl _itoa(int, char*, int);                            // 0x005d65ab  __itoa  libcmt code == original
extern "C" long __cdecl time(long*);                                        // 0x005c664d  _time  libcmt code == original
extern "C" char* __cdecl strncpy(char*, const char*, unsigned int);         // 0x005c6f90  _strncpy  libcmt code == original
extern "C" unsigned int __cdecl strlen(const char*);                        // 0x005c69d0  _strlen  libcmt code == original
extern "C" int __cdecl _strnicmp(const char*, const char*, unsigned int);   // 0x005d6660  __strnicmp  libcmt code == original
extern "C" void* __stdcall ImmAssociateContext(void*, void*);               // 0x005c5f30  _ImmAssociateContext@8  linker stub jmp [IAT] -> IMM32!ImmAssociateContext
extern "C" int __stdcall ImmReleaseContext(void*, void*);                   // 0x005c5f36  _ImmReleaseContext@8  linker stub jmp [IAT] -> IMM32!ImmReleaseContext
extern "C" int __stdcall ImmNotifyIME(void*, unsigned long, unsigned long, unsigned long);// 0x005c5f3c  _ImmNotifyIME@16  linker stub jmp [IAT] -> IMM32!ImmNotifyIME
extern "C" int __stdcall ImmSetOpenStatus(void*, int);                      // 0x005c5f42  _ImmSetOpenStatus@8  linker stub jmp [IAT] -> IMM32!ImmSetOpenStatus
extern "C" void* __stdcall ImmGetContext(void*);                            // 0x005c5f48  _ImmGetContext@4  linker stub jmp [IAT] -> IMM32!ImmGetContext

// C runtime functions (prototypes as vc6\include declares
// them, header in the comment)
extern "C" char * __cdecl strcat(char *, const char *);                     // 0x005c63d0  _strcat  <string.h>  two names, usage decides (#38 identification); strcat, not _mbscat: char* callers, as the byte test
extern "C" int __cdecl _stricmp(const char *, const char *);                // 0x005ca3d0  __stricmp  <string.h>  two names, usage decides (#38 identification); _stricmp, not _strcmpi: as the byte test
extern "C" int __cdecl atoi(const char *);                                  // 0x005c67f6  _atoi  <stdlib.h>  decided by what it calls (#38 identification)
extern "C" void * __cdecl memset(void *, int, size_t);                      // 0x005c6810  _memset  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl strcmp(const char *, const char *);                  // 0x005c6940  _strcmp  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl fclose(FILE *);                                      // 0x005c72c1  _fclose  <stdio.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" FILE * __cdecl fopen(const char *, const char *);                // 0x005c7486  _fopen  <stdio.h>  decided by what it calls (#38 identification)
extern "C" size_t __cdecl fread(void *, size_t, size_t, FILE *);            // 0x005c733e  _fread  <stdio.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl strncmp(const char *, const char *, size_t);         // 0x005c87b0  _strncmp  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" void __cdecl free(void *);                                       // 0x005c7bed  _free  <stdlib.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" void __cdecl exit(int);                                          // 0x005c8e8b  _exit  <stdlib.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl sscanf(const char *, const char *, ...);             // 0x005c6729  _sscanf  <stdio.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" char * __cdecl strstr(const char *, const char *);               // 0x005c7100  _strstr  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" void * __cdecl malloc(size_t);                                   // 0x005c8414  _malloc  <stdlib.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl rand(void);                                          // 0x005c71c0  _rand  <stdlib.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl abs(int);                                            // 0x005c7180  _abs  <stdlib.h>  two names, usage decides (#38 identification); abs, not labs: every stand-in declares int(int)
extern "C" int __cdecl fseek(FILE *, long, int);                            // 0x005c7b34  _fseek  <stdio.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" char * __cdecl strchr(const char *, int);                        // 0x005c7cf0  _strchr  <string.h>  decided by what it calls (#38 identification)
extern "C" size_t __cdecl fwrite(const void *, size_t, size_t, FILE *);     // 0x005c7499  _fwrite  <stdio.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl isdigit(int);                                        // 0x005c85a4  _isdigit  <ctype.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl fprintf(FILE *, const char *, ...);                  // 0x005c7a06  _fprintf  <stdio.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl isspace(int);                                        // 0x005c85cc  _isspace  <ctype.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl iswspace(wint_t);                                    // 0x005ca2d1  _iswspace  <ctype.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl _stat(const char *, struct _stat *);                 // 0x005c99a7  __stat  <sys/stat.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl wcscmp(const wchar_t *, const wchar_t *);            // 0x005cb4be  _wcscmp  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" char * __cdecl ctime(const time_t *);                            // 0x005c788d  _ctime  <time.h>  decided by what it calls (#38 identification)
extern "C" void __cdecl qsort(void *, size_t, size_t, int (__cdecl *) (const void *, const void *));// 0x005c6a4b  _qsort  <stdlib.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" char * __cdecl strrchr(const char *, int);                       // 0x005c7090  _strrchr  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl isalpha(int);                                        // 0x005c854e  _isalpha  <ctype.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl isprint(int);                                        // 0x005c85f4  _isprint  <ctype.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl _read(int, void *, unsigned int);                    // 0x005cac88  __read  <io.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl vsprintf(char *, const char *, va_list);             // 0x005ca003  _vsprintf  <stdio.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" char * __cdecl fgets(char *, int, FILE *);                       // 0x005c9649  _fgets  <stdio.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" long __cdecl atol(const char *);                                 // 0x005c676b  _atol  <stdlib.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl _unlink(const char *);                               // 0x005ca2a7  __unlink  <stdio.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl memcmp(const void *, const void *, size_t);          // 0x005ca2f0  _memcmp  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" double __cdecl atof(const char *);                               // 0x005c92a0  _atof  <stdlib.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" char * __cdecl _strlwr(char *);                                  // 0x005c9da4  __strlwr  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" size_t __cdecl strcspn(const char *, const char *);              // 0x005c70c0  _strcspn  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl iswdigit(wint_t);                                    // 0x005ca2c3  _iswdigit  <ctype.h>  decided by what it calls (#38 identification)
extern "C" wchar_t __cdecl towupper(wchar_t);                               // 0x005c77a2  _towupper  <ctype.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" unsigned int __cdecl _control87(unsigned int,unsigned int);      // 0x005c864a  __control87  <float.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" long __cdecl ftell(FILE *);                                      // 0x005c911d  _ftell  <stdio.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" struct tm * __cdecl localtime(const time_t *);                   // 0x005c78a6  _localtime  <time.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl wcscoll(const wchar_t *, const wchar_t *);           // 0x005cb4f3  _wcscoll  <string.h>  decided by what it calls (#38 identification)
extern "C" void __cdecl srand(unsigned int);                                // 0x005c71b3  _srand  <stdlib.h>  decided by what it calls (#38 identification)
extern "C" long __cdecl _filelength(int);                                   // 0x005c96b4  __filelength  <io.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl _open(const char *, int, ...);                       // 0x005cb07e  __open  <io.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl _getdrive(void);                                     // 0x005c90da  __getdrive  <direct.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" char * __cdecl _getdcwd(int, char *, int);                       // 0x005c8fa5  __getdcwd  <direct.h>  decided by what it calls (#38 identification)
extern "C" char * __cdecl strncat(char *, const char *, size_t);            // 0x005c9ee0  _strncat  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl iswalpha(wint_t);                                    // 0x005ca2b2  _iswalpha  <ctype.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" wchar_t __cdecl towlower(wchar_t);                               // 0x005ca4c1  _towlower  <ctype.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" double __cdecl pow(double, double);                              // 0x005ca079  _pow  <math.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl remove(const char *);                                // 0x005ca27d  _remove  <stdio.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl iscntrl(int);                                        // 0x005c8622  _iscntrl  <ctype.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" char * __cdecl asctime(const struct tm *);                       // 0x005c7a42  _asctime  <time.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" wchar_t * __cdecl wcsstr(const wchar_t *, const wchar_t *);      // 0x005cb73d  _wcsstr  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" void * __cdecl realloc(void *, size_t);                          // 0x005c80e5  _realloc  <stdlib.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" double __cdecl fabs(double);                                     // 0x005c92f7  _fabs  <math.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" double __cdecl cos(double);                                      // 0x005c9474  _cos  <math.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" double __cdecl sin(double);                                      // 0x005c93c4  _sin  <math.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl _access(const char *, int);                          // 0x005d8048  __access  <io.h>  decided by what it calls (#38 identification)
extern "C" long __cdecl _lseek(int, long, int);                             // 0x005cafa6  __lseek  <io.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl _close(int);                                         // 0x005caec6  __close  <io.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" char * __cdecl setlocale(int, const char *);                     // 0x005c87e8  _setlocale  <locale.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl iswalnum(wint_t);                                    // 0x005ca2df  _iswalnum  <ctype.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" char * __cdecl _ltoa(long, char *, int);                         // 0x005d6634  __ltoa  <stdlib.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" char * __cdecl _strupr(char *);                                  // 0x005d808e  __strupr  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl _mkdir(const char *);                                // 0x005d81c2  __mkdir  <direct.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);          // 0x005c71e2  __wcsicmp  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" unsigned long __cdecl strtoul(const char *, char **, int);       // 0x005cb99a  _strtoul  <stdlib.h>  decided by what it calls (#38 identification)
extern "C" size_t __cdecl wcslen(const wchar_t *);                          // 0x005cb4a1  _wcslen  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl strcoll(const char *, const char *);                 // 0x005cb5c2  _strcoll  <string.h>  decided by what it calls (#38 identification)
extern "C" wchar_t * __cdecl wcschr(const wchar_t *, wchar_t);              // 0x005cb714  _wcschr  <string.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" long __cdecl strtol(const char *, char **, int);                 // 0x005cb77e  _strtol  <stdlib.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl fscanf(FILE *, const char *, ...);                   // 0x005ca39c  _fscanf  <stdio.h>  decided by what it calls (#38 identification)
extern "C" void __cdecl _exit(int);                                         // 0x005c8e9c  __exit  <stdlib.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl setvbuf(FILE *, char *, int, size_t);                // 0x005cabc8  _setvbuf  <stdio.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" long __cdecl _tell(int);                                         // 0x005cac77  __tell  <io.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl fgetc(FILE *);                                       // 0x005c9878  _fgetc  <stdio.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" double __cdecl atan2(double, double);                            // 0x005c9d90  _atan2  <math.h>  decided by what it calls (#38 identification)
extern "C" wchar_t * __cdecl fgetws(wchar_t *, int, FILE *);                // 0x005ca716  _fgetws  <stdio.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" int __cdecl vfprintf(FILE *, const char *, va_list);             // 0x005ca9ea  _vfprintf  <stdio.h>  decided by what it calls (#38 identification)
extern "C" int __cdecl fflush(FILE *);                                      // 0x005ca5b0  _fflush  <stdio.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" unsigned long __cdecl _beginthreadex(void *, unsigned, unsigned (__stdcall *) (void *), void *, unsigned, unsigned *);// 0x005caa25  __beginthreadex  <process.h>  libcmt code == original (#38 identification: one library function matches)
extern "C" void * __cdecl calloc(size_t, size_t);                           // 0x005cb364  _calloc  <stdlib.h>  libcmt code == original (#38 identification: one library function matches)

// Compiler helpers called by compiler-generated code; no C++ declaration exists (libcmt.lib code == original, whole function):
// 0x005c6868  ??_L@YGXPAXIHP6EX0@Z1@Z  eh vector constructor iterator
// 0x005c64b0  ??_M@YGXPAXIHP6EX0@Z@Z  eh vector destructor iterator

// Library-code linker names (library match; appended here so the lines cited above keep their numbers):
extern "C" void * __cdecl memmove(void *, const void *, size_t);           // 0x005c7db0  _memmove  <string.h>  second copy of the memcpy code (_memcpy is 0x005c6c50)
extern "C" int __cdecl islower(int);                                        // 0x005c857c  _islower  <ctype.h>  libcmt code == original (lib_ident: one library function matches; the label said isupper)
extern "C" wchar_t * __cdecl wcsrchr(const wchar_t *, wchar_t);             // 0x005cb6d4  _wcsrchr  <string.h>  libcmt code == original (lib_ident: one library function matches)
extern "C" int __cdecl atexit(void (__cdecl *)(void));                      // 0x005c660c  _atexit  <stdlib.h>  libcmt code == original (lib_ident: one library function matches; the label said pushCommandToBuffer)
extern "C" int __stdcall ImmGetProperty(void*, unsigned long);              // 0x005c5f4e  _ImmGetProperty@8  linker stub jmp [IAT 0x005e304c] -> IMM32!ImmGetProperty (library match)
extern "C" long __stdcall ImmGetCompositionStringW(void*, unsigned long, void*, unsigned long);// 0x005c5f66  _ImmGetCompositionStringW@16  linker stub jmp [IAT 0x005e3034] -> IMM32!ImmGetCompositionStringW (library match)
namespace std { class _Lockit { public: _Lockit();                         // 0x005d7f90  ??0_Lockit@std@@QAE@XZ  std::_Lockit::_Lockit (library match)
    ~_Lockit(); }; }                                                        // 0x005d802c  ??1_Lockit@std@@QAE@XZ  std::_Lockit::~_Lockit (library match)

// Added (link; library match,
// each re-read from eqgame.exe's import table and found in ' WSOCK32.LIB / dinput8.lib / O2.obj):
extern "C" int __cdecl MSS_auto_cleanup(void);                              // 0x0056cf40  _MSS_auto_cleanup  Miles cleanup.obj = (D _MSS_auto_cleanup, U _atexit, U _AIL_shutdown@0); eqgame bytes: push 0x56cf50; call _atexit; add esp,4; xor eax,eax; ret -- code, not a thunk
extern "C" unsigned short __stdcall ntohs(unsigned short);                  // 0x0056cf66  _ntohs@4  <winsock.h>  linker stub jmp [IAT 0x005e3318] -> WSOCK32!ntohs
extern "C" char * __stdcall inet_ntoa(unsigned long);                       // 0x0056cf6c  _inet_ntoa@4  <winsock.h>  linker stub jmp [IAT 0x005e3314] -> WSOCK32!inet_ntoa (struct in_addr by value, 4 B)
extern "C" int __stdcall bind(unsigned int, const void *, int);             // 0x0056cf72  _bind@12  <winsock.h>  linker stub jmp [IAT 0x005e3310] -> WSOCK32!bind
extern "C" unsigned long __stdcall inet_addr(const char *);                 // 0x0056cf78  _inet_addr@4  <winsock.h>  linker stub jmp [IAT 0x005e330c] -> WSOCK32!inet_addr
extern "C" unsigned long __stdcall htonl(unsigned long);                    // 0x0056cf7e  _htonl@4  <winsock.h>  linker stub jmp [IAT 0x005e3308] -> WSOCK32!htonl
extern "C" unsigned short __stdcall htons(unsigned short);                  // 0x0056cf84  _htons@4  <winsock.h>  linker stub jmp [IAT 0x005e3304] -> WSOCK32!htons
extern "C" int __stdcall getsockopt(unsigned int, int, int, char *, int *); // 0x0056cf8a  _getsockopt@20  <winsock.h>  linker stub jmp [IAT 0x005e3300] -> WSOCK32!getsockopt
extern "C" int __stdcall setsockopt(unsigned int, int, int, const char *, int);// 0x0056cf90  _setsockopt@20  <winsock.h>  linker stub jmp [IAT 0x005e32fc] -> WSOCK32!setsockopt
extern "C" int __stdcall ioctlsocket(unsigned int, long, unsigned long *);  // 0x0056cf96  _ioctlsocket@12  <winsock.h>  linker stub jmp [IAT 0x005e3324] -> WSOCK32!ioctlsocket
extern "C" unsigned int __stdcall socket(int, int, int);                    // 0x0056cf9c  _socket@12  <winsock.h>  linker stub jmp [IAT 0x005e32f4] -> WSOCK32!socket
extern "C" int __stdcall WSAStartup(unsigned short, void *);                // 0x0056cfa2  _WSAStartup@8  <winsock.h>  linker stub jmp [IAT 0x005e32f0] -> WSOCK32!WSAStartup
extern "C" int __stdcall WSACleanup(void);                                  // 0x0056cfa8  _WSACleanup@0  <winsock.h>  linker stub jmp [IAT 0x005e32ec] -> WSOCK32!WSACleanup
extern "C" int __stdcall closesocket(unsigned int);                         // 0x0056cfae  _closesocket@4  <winsock.h>  linker stub jmp [IAT 0x005e32e8] -> WSOCK32!closesocket
extern "C" void * __stdcall gethostbyname(const char *);                    // 0x0056cfb4  _gethostbyname@4  <winsock.h>  linker stub jmp [IAT 0x005e32e4] -> WSOCK32!gethostbyname
extern "C" int __stdcall getsockname(unsigned int, void *, int *);          // 0x0056cfba  _getsockname@12  <winsock.h>  linker stub jmp [IAT 0x005e32e0] -> WSOCK32!getsockname
extern "C" int __stdcall WSAGetLastError(void);                             // 0x0056cfc0  _WSAGetLastError@0  <winsock.h>  linker stub jmp [IAT 0x005e32dc] -> WSOCK32!WSAGetLastError
extern "C" int __stdcall recvfrom(unsigned int, char *, int, int, void *, int *);// 0x0056cfc6  _recvfrom@24  <winsock.h>  linker stub jmp [IAT 0x005e32d8] -> WSOCK32!recvfrom
extern "C" int __stdcall sendto(unsigned int, const char *, int, int, const void *, int);// 0x0056cfcc  _sendto@24  <winsock.h>  linker stub jmp [IAT 0x005e32d4] -> WSOCK32!sendto
extern "C" unsigned long __stdcall ntohl(unsigned long);                    // 0x0056cfd2  _ntohl@4  <winsock.h>  linker stub jmp [IAT 0x005e32f8] -> WSOCK32!ntohl
extern "C" int __stdcall __WSAFDIsSet(unsigned int, void *);                // 0x0056cfd8  ___WSAFDIsSet@8  <winsock.h>  linker stub jmp [IAT 0x005e331c] -> WSOCK32!__WSAFDIsSet
extern "C" int __stdcall select(int, void *, void *, void *, const void *); // 0x0056cfde  _select@20  <winsock.h>  linker stub jmp [IAT 0x005e3320] -> WSOCK32!select
extern "C" void * __stdcall getprotobyname(const char *);                   // 0x0056cfe4  _getprotobyname@4  <winsock.h>  linker stub jmp [IAT 0x005e3328] -> WSOCK32!getprotobyname
extern "C" long __stdcall DirectInput8Create(void *, unsigned long, const void *, void **, void *);// 0x0056cfea  _DirectInput8Create@20  <dinput.h>  linker stub jmp [IAT 0x005e3000] -> DINPUT8!DirectInput8Create

// DirectInput library data (ledgert; EVIDENCE #15): defined by dinput8.lib's members
// (their object-data records reference GUID_XAxis / YAxis / ZAxis / Key from dxguid.lib, both in the link since).
extern "C" const struct _DIDATAFORMAT c_dfDIMouse;                         // 0x005ea6fc  _c_dfDIMouse  <dinput.h>  dinput8.lib dilib1.obj (.rdata 0x005ea510 + 0x1EC)
extern "C" const struct _DIDATAFORMAT c_dfDIKeyboard;                      // 0x005ea904  _c_dfDIKeyboard  <dinput.h>  dinput8.lib dilib2.obj (.rdata 0x005ea718 + 0x1EC)
extern "C" const struct _GUID GUID_SysKeyboard;                            // 0x005ea91c  _GUID_SysKeyboard  <dinput.h>  dxguid.lib, bytes == original
extern "C" const struct _GUID GUID_SysMouse;                               // 0x005ea92c  _GUID_SysMouse  <dinput.h>  dxguid.lib, bytes == original
extern "C" const struct _GUID IID_IDirectInput8A;                          // 0x005ea97c  _IID_IDirectInput8A  <dinput.h>  dxguid.lib, bytes == original


extern "C" void __cdecl _alloca_probe(void);                               // 0x005c6c20  __alloca_probe  the same code as __chkstk (libcmt chkstk.obj defines both at offset 0 of its .text; checked in lib_files libcmt.lib); the compiler calls it for a large stack frame
#endif // LIBRARY_NAMES_H
