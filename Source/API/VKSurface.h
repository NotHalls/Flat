#pragma once

#include "VKInstance.h"

struct VkSurfaceKHR_T;
typedef VkSurfaceKHR_T *VkSurfaceKHR;
struct SDL_Window;

namespace Flat
{
class VKSurface
{
private:
  VkSurfaceKHR m_Surface;
  VkInstance m_Instance;
  SDL_Window *m_Window;

private:
  bool Initialize();

public:
  VKSurface(SDL_Window *window, VkInstance instance);
  ~VKSurface();

  void Destroy();

  // Getters
  VkSurfaceKHR Get() { return m_Surface; }
};
} // namespace Flat
