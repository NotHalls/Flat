#pragma once

#include <print>

#ifdef F_DEBUG
#define FAssert(x, msg)                                                        \
  {                                                                            \
    if(!(x))                                                                   \
    {                                                                          \
      std::println("[Flat] [ASSERTION]: {}", std::string(msg));                \
      std::abort();                                                            \
    }                                                                          \
  }
#else
#define FAssert(x, msg)                                                        \
  {                                                                            \
    if(!(x))                                                                   \
    {                                                                          \
      std::println("[Flat] [ASSERTION]: {}", std::string(msg));                \
    }                                                                          \
  }
#endif
