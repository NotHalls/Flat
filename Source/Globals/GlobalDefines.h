#pragma once

#define FLAT_MAKE_VERSION(variant, major, minor, patch)                        \
  ((((uint32_t)(variant)) << 29U) | (((uint32_t)(major)) << 22U) |             \
   (((uint32_t)(minor)) << 12U) | ((uint32_t)(patch)))

#define FLAT_CURRENT_VK_VERSION FLAT_MAKE_VERSION(0, 1, 4, 0)
