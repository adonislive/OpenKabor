
// 0x004eef69 SendCommand_trail
// Destructor pattern: SEH-protected, base + 1 member, both Creator/SharedPtr style
// SEH cookie: 0x5daf3c
//
// Disasm:
//   b8 3c af 5d 00         MOV  eax, 0x5daf3c
//   e8 21 74 0d 00         CALL __EH_prolog (0x5c6394)
//   51                     PUSH ecx
//   56                     PUSH esi
//   8b f1                  MOV  esi, ecx          ; this -> esi
//   89 75 f0               MOV  [ebp-0x10], esi
//   83 65 fc 00            AND  [ebp-4], 0        ; state = 0
//   8d 4e 08               LEA  ecx, [esi+8]      ; member at +8
//   e8 6b 7c 06 00         CALL decrementReferenceCount (0x556bf1)
//   83 4d fc ff            OR   [ebp-4], -1       ; state = -1
//   8b ce                  MOV  ecx, esi          ; this (base subobject)
//   e8 60 7c 06 00         CALL decrementReferenceCount (0x556bf1)
//   8b 4d f4               MOV  ecx, [ebp-0xc]
//   5e                     POP  esi
//   64 89 0d 00 00 00 00   MOV  fs:[0], ecx
//   c9                     LEAVE
//   c3                     RET

struct Creator {   // the ref-counted value class (dtor 0x00556bf1 ??1Creator@@QAE@XZ)
    int data[2];  // 8 bytes
    ~Creator();  // 0x00556bf1
};

struct Container_004eef69 : Creator {
    Creator m1;  // offset 8
    ~Container_004eef69();
};

// 0x004eef69 SendCommand_trail
Container_004eef69::~Container_004eef69()
{
}
