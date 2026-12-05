#pragma once

#if defined(__i386__) || defined(__x86_64__) || \
    defined(_M_IX86) || defined(_M_X64)
#  define ARCH_X86

/* Probe SSE2 support */
#  if (defined(__SSE2__) || defined(_M_X64) || \
      (defined(_M_IX86_FP) && _M_IX86_FP >= 2))
#    define SUPPORT_SIMD_128_BITS
#  endif

/* Probe AVX2 support */
#  if (defined(__AVX2__) || defined(_M_AVX2))
#    define SUPPORT_SIMD_256_BITS
#  endif

#else
#  error "Unsupported CPU architecture"
#endif
