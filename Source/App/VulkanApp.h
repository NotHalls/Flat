#pragma once

#include <cstdint>
#include <memory>

#include "API/Swapchain.h"
#include "API/VKInstance.h"
#include "API/VKLogicalDevice.h"
#include "API/VKPhysicalDevice.h"
#include "API/VKQueue.h"
#include "API/VKSurface.h"
#include "API/VMA.h"
#include "App/Window.h"

namespace Flat
{
class VulkanApp
{
private:
  std::unique_ptr<VKInstance> m_Instance = nullptr;
  std::unique_ptr<VKSurface> m_Surface = nullptr;
  std::unique_ptr<VKPhysicalDevice> m_PhysicalDevice = nullptr;
  std::unique_ptr<VKQueue> m_Queue = nullptr;
  std::unique_ptr<VKLogicalDevice> m_LogicalDevice = nullptr;
  std::unique_ptr<Swapchain> m_Swapchain = nullptr;

  std::unique_ptr<VMA> m_VMA = nullptr;

  static int m_SwapchainImageFormat;
  static int m_DepthBufferImageFormat;

private:
  bool Initialize(const std::unique_ptr<FWindow> &window);

public:
  VulkanApp(const std::unique_ptr<FWindow> &window);
  ~VulkanApp() = default;

  void Destroy();

  // Getters
  // Static
  static int GetSpwanchainImageFormat() { return m_SwapchainImageFormat; }
  static int GetDepthBufferImageFormat() { return m_DepthBufferImageFormat; }
};
} // namespace Flat
