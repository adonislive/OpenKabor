extern "C" char string_Word[];   // 0x0060fc40
extern char g_BadWordFilter;   // 0x0078c0c8
class bad_word_class { public:
 bad_word_class(char* mode); };   // 0x005054e4; definer's declaration (??0bad_word_class@@QAE@PAD@Z)
// 0x0050584c BadWordFilter_DynamicInitializer
// The old label was bad_word_class3, and the file name bad_word_class_bad_word_class3.
extern "C" void __cdecl BadWordFilter_DynamicInitializer() {   // 0x0050584c
    ((bad_word_class*)&g_BadWordFilter)->bad_word_class::bad_word_class(string_Word);   // 0x005054e4; 0x0078c0c8; 0x0060fc40
}
