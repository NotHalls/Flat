#pragma once

#include <cstdint>
#include <memory>
#include <unordered_map>

#include "API/VKPhysicalDevice.h"
#include "API/VKSurface.h"

struct VkDeviceQueueCreateInfo;
struct VkQueue_T;
typedef VkQueue_T *VkQueue;

namespace Flat
{
enum class QueueFamilyType
{
  Unknowmn = 0,
  Graphics,
};
struct QueueInfo
{
  uint32_t FamilyIndex = UINT32_MAX;
  VkQueue Queue = nullptr;
};

class VKQueue
{
private:
  std::unordered_map<QueueFamilyType, QueueInfo> m_Queues{};

private:
  bool FindQueueFamily(const std::unique_ptr<VKPhysicalDevice> &phyDevice,
                       const std::unique_ptr<VKSurface> &vkSurface);

public:
  VKQueue(const std::unique_ptr<VKPhysicalDevice> &phyDevice,
          const std::unique_ptr<VKSurface> &vkSurface);
  ~VKQueue();

  VkDeviceQueueCreateInfo CreateQueue(
      uint32_t queueFamIndex, const std::vector<float> &queuePriorities);

  // Getters
  const std::unordered_map<QueueFamilyType, QueueInfo> &GetQueues()
  {
    return m_Queues;
  }
  VkQueue &GetVkQueue(QueueFamilyType type) { return m_Queues.at(type).Queue; }
};
} // namespace Flat
