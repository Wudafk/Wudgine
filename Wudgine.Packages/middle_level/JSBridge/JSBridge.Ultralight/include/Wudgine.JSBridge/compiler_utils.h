// // compiler_utils.h
//
// #if defined(_MSC_VER)
// // For Visual Studio, we use a linker pragma to force the inclusion of a symbol.
// // We'll define the symbol in the .cpp file.
// #define FORCE_LINK_SYMBOL(symbol_name) \
// extern "C" { int symbol_name; } \
// __pragma(comment(linker, "/include:" #symbol_name))
// #else
// // For GCC, Clang, and other compilers, we use the 'used' attribute.
// #define FORCE_LINK_SYMBOL(symbol_name) \
// extern "C" { int symbol_name __attribute__((used)); }
// #endif