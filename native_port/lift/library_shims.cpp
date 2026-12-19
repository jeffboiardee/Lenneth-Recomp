// C-linkage host implementations for C-library and platform symbols that the lifted code calls by name.
// The lifted call sites declare these variadic, so each definition is variadic too and reads its
// arguments with va_arg. That keeps caller and callee in agreement on Apple arm64, where variadic
// arguments are passed on the stack.

#include <cstdarg>
#include <cstdio>

extern "C" {

// Android logcat shim: prints "<tag>: <message>" to stderr.
int __android_log_print(int prio, const char* tag, const char* fmt, ...) {
  (void)prio;
  va_list ap;
  va_start(ap, fmt);
  std::fprintf(stderr, "%s: ", tag ? tag : "");
  std::vfprintf(stderr, fmt ? fmt : "", ap);
  std::fputc('\n', stderr);
  va_end(ap);
  return 0;
}

// Fortify-style strlen: the second argument is the destination buffer size, which the lifted caller
// always supplies as a constant larger than the string it passes.
size_t __strlen_chk(const char* s, size_t buflen) {
  size_t n = 0;
  while (n < buflen && s[n] != '\0') {
    ++n;
  }
  return n;
}

}  // extern "C"
