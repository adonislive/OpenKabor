extern char g_BadNameFilter;   // 0x0078bd20
class bad_word_class { public:
 bad_word_class(char* mode); };   // 0x005054e4; definer's declaration (??0bad_word_class@@QAE@PAD@Z)
// 0x00505837 BadNameFilter_DynamicInitializer
// The old label was bad_word_class2, and the file name bad_word_class_bad_word_class2.
extern "C" void __cdecl BadNameFilter_DynamicInitializer() {   // 0x00505837
    ((bad_word_class*)&g_BadNameFilter)->bad_word_class::bad_word_class("name");   // 0x005054e4; 0x0078bd20; 0x0060fc38
}
