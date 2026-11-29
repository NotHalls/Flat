#pragma once

#include <memory>

#include "API/VKInstance.h"
#include "API/VKLogicalDevice.h"
#include "API/VKPhysicalDevice.h"

struct VmaAllocator_T;
typedef VmaAllocator_T *VmaAllocator;

namespace Flat
{
class VMA
{
private:
  bool Initialize(const std::unique_ptr<VKInstance> &vkInstance,
                  const std::unique_ptr<VKPhysicalDevice> &phyDevice,
                  const std::unique_ptr<VKLogicalDevice> &logicalDevice);

  VmaAllocator m_VmaAllocator;

public:
  VMA(const std::unique_ptr<VKInstance> &vkInstance,
      const std::unique_ptr<VKPhysicalDevice> &phyDevice,
      const std::unique_ptr<VKLogicalDevice> &logicalDevice);
  ~VMA();

  void Destroy();

  VmaAllocator Get() { return m_VmaAllocator; }
};
} // namespace Flat
