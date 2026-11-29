#pragma once

#include <memory>

#include "API/VKPhysicalDevice.h"
#include "API/VKQueue.h"

struct VkDevice_T;
typedef VkDevice_T *VkDevice;

namespace Flat
{
class VKLogicalDevice
{
private:
  bool CreateDevice(const std::unique_ptr<VKPhysicalDevice> &phyDevice,
                    const std::unique_ptr<VKQueue> &vkQueue);

  VkDevice m_Device;

public:
  VKLogicalDevice(const std::unique_ptr<VKPhysicalDevice> &phyDevice,
                  const std::unique_ptr<VKQueue> &vkQueue);
  ~VKLogicalDevice();

  void Destroy();

  VkDevice Get() { return m_Device; }
};
} // namespace Flat
