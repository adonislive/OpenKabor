// GrammarRulesClass.h -- shared class header.
// Its folder holds the class's constructor 0x0054be67, destructor 0x0054bebb, Parse 0x0054bedd, Resolve 0x0054bf5c and rules,
// and the GrammarRules chain 0x0054be3d-0x0054be5d that builds its one object g_GrammarRules 0x007f9c58.
// Members: names from the labels, types from the definers (Mac's and PPC's where they built the same).
#ifndef GRAMMARRULESCLASS_H
#define GRAMMARRULESCLASS_H

class GrammarRulesClass {   // vtable 0x005e8dc8 (the global instance 0x007f9c58: initializer 0x0054be47, atexit thunk 0x0054be5d)
public:
    GrammarRulesClass();                                                      // 0x0054be67 (ten 0x400-byte buffers at +0x04)
    virtual ~GrammarRulesClass();                                             // 0x0054bebb (scalar deleting dtor 0x0054be9f; vtable slot 0)
    char* Parse(char*);                                                       // 0x0054bedd (PPC; ours was GR_bo::BufferOverrun)
    char* Resolve(int, int, char*, char*);                                    // 0x0054bf5c
    void RuleEn1(char*, char*);                                               // 0x0054c04c
    void RuleEn2(char*, char*);                                               // 0x0054c0dd
    void RuleEn3(char*, char*, char*, char*);                                 // 0x0054c16e
    void RuleEn4(char*, const char*, const char*, const char*);               // 0x0054c1fc
    void RuleKo1(char*, char*, char*, char*);                                 // 0x0054c278
    void RuleFr1(char*, char*, char*, char*);                                 // 0x0054c37f
    void RuleDe1(char*, char*);                                               // 0x0054c4ac
    char* buffers[10];                                                        // +0x04 ten 0x400-byte buffers: the constructor 0x0054be67 allocates them, Parse 0x0054bedd fills them, the destructor 0x0054bebb frees them
};

#endif // GRAMMARRULESCLASS_H
