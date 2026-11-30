#pragma once

#if defined(__i386__) || defined(__x86_64__) || \
    defined(_M_IX86) || defined(_M_X64)
#  define ARCH_X86

#  if (defined(__SSE2__) || defined(_M_X64) || \
      (defined(_M_IX86_FP) && _M_IX86_FP >= 2))
#    define SUPPORT_SSE2
#  endif // SUPPORT_SSE2

#  if (defined(__AVX2__) || defined(_M_AVX2))
#    define SUPPORT_AVX2
#  endif // SUPPORT_AVX2

#else // Arch probing
#  error "Unsupported CPU architecture"
#endif // Arch probing
