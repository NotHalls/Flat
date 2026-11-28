#include <FlatPCH.h>

#include <vector>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "Core/FAssert.h"
#include "Core/FLog.h"
#include "VKQueue.h"

namespace Flat
{
VKQueue::VKQueue(const std::unique_ptr<VKPhysicalDevice> &phyDevice,
                 const std::unique_ptr<VKSurface> &vkSurface)
{
  FAssert(FindQueueFamily(phyDevice, vkSurface),
          "Failed To Initialize Vulkan Queue Families...");
  FLog("Successfully Initialized Vulkan Queue Families!");
}

VKQueue::~VKQueue() {}

bool VKQueue::FindQueueFamily(
    const std::unique_ptr<VKPhysicalDevice> &phyDevice,
    const std::unique_ptr<VKSurface> &vkSurface)
{
  uint32_t queueFamilyCount = 0;
  vkGetPhysicalDeviceQueueFamilyProperties2(phyDevice->Get(), &queueFamilyCount,
                                            nullptr);
  std::vector<VkQueueFamilyProperties2> queueFamProperties(queueFamilyCount);
  for(auto &i : queueFamProperties)
  {
    i.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;
  }
  vkGetPhysicalDeviceQueueFamilyProperties2(phyDevice->Get(), &queueFamilyCount,
                                            queueFamProperties.data());

  if(queueFamProperties.empty())
  {
    FLogError(
        "vkGetPhysicalDeviceQueueFamilyProperties2 Returned 0 Families...");
    return false;
  }

  for(uint32_t i = 0; i < queueFamProperties.size(); i++)
  {
    VkBool32 queueFamPresentSupport = VK_FALSE;
    vkGetPhysicalDeviceSurfaceSupportKHR(phyDevice->Get(), i, vkSurface->Get(),
                                         &queueFamPresentSupport);

    const auto &queueFamProp = queueFamProperties[i];
    if(queueFamProp.queueFamilyProperties.queueFlags & VK_QUEUE_GRAPHICS_BIT &&
       queueFamPresentSupport)
    {
      m_Queues[QueueFamilyType::Graphics] = QueueInfo{.FamilyIndex = i};
    }
  }

  return true;
}

VkDeviceQueueCreateInfo VKQueue::CreateQueue(
    uint32_t queueFamIndex, const std::vector<float> &queuePriorities)
{
  VkDeviceQueueCreateInfo queueCreateInfo{
      .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
      .queueFamilyIndex = queueFamIndex,
      .queueCount = static_cast<uint32_t>(queuePriorities.size()),
      .pQueuePriorities = queuePriorities.data(),
  };

  return queueCreateInfo;
}
} // namespace Flat
