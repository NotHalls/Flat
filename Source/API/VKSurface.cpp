#include <FlatPCH.h>

#include <volk.h>

#include "SDL3/SDL_error.h"
#include "SDL3/SDL_vulkan.h"
#include "VKSurface.h"

namespace Flat
{
VKSurface::VKSurface(SDL_Window *window, VkInstance instance)
    : m_Window(window), m_Instance(instance)
{
  FAssert(Initialize(), "Failed To Initialize VKSurface");
  FLog("Successfully Created VKSurface!");
}

VKSurface::~VKSurface()
{
  SDL_Vulkan_DestroySurface(m_Instance, m_Surface, nullptr);
}

bool VKSurface::Initialize()
{
  if(!SDL_Vulkan_CreateSurface(m_Window, m_Instance, nullptr, &m_Surface))
  {
    FLogError("Failed To Create SDL_Vulkan Surface. \nCause: " +
              std::string(SDL_GetError()));
    return false;
  }

  return true;
}
} // namespace Flat
