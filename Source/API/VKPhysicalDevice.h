#pragma once

#include <memory>

#include <API/VKInstance.h>

struct VkPhysicalDevice_T;
typedef VkPhysicalDevice_T *VkPhysicalDevice;

namespace Flat
{
class VKPhysicalDevice
{
private:
  VkPhysicalDevice m_PhysicalDevice;

private:
  bool Initialize(const std::unique_ptr<VKInstance> &instance);

public:
  VKPhysicalDevice(const std::unique_ptr<VKInstance> &instance);
  ~VKPhysicalDevice();

  // Getters
  VkPhysicalDevice Get() { return m_PhysicalDevice; }
};
} // namespace Flat
