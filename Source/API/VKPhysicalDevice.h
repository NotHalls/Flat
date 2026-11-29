#pragma once

#include <memory>

#include "API/VKInstance.h"
#include "API/VKSurface.h"

struct VkPhysicalDevice_T;
typedef VkPhysicalDevice_T *VkPhysicalDevice;

namespace Flat
{
class VKPhysicalDevice
{
private:
  VkPhysicalDevice m_PhysicalDevice;

private:
  bool Initialize(const std::unique_ptr<VKInstance> &instance,
                  const std::unique_ptr<VKSurface> &surface);

public:
  VKPhysicalDevice(const std::unique_ptr<VKInstance> &instance,
                   const std::unique_ptr<VKSurface> &surface);
  ~VKPhysicalDevice();

  // Getters
  VkPhysicalDevice Get() { return m_PhysicalDevice; }
};
} // namespace Flat
