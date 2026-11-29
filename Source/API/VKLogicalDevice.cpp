#include <FlatPCH.h>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "API/VKQueue.h"
#include "Core/FAssert.h"
#include "Core/FLog.h"
#include "VKLogicalDevice.h"

namespace Flat
{
VKLogicalDevice::VKLogicalDevice(
    const std::unique_ptr<VKPhysicalDevice> &phyDevice,
    const std::unique_ptr<VKQueue> &vkQueue)
{
  FAssert(CreateDevice(phyDevice, vkQueue), "Failed To Create VkDevice");
  FLog("Successfully Created VkDevice")
}

VKLogicalDevice::~VKLogicalDevice()
{
  if(m_Device)
    FAssert(
        false,
        "Cannot Destroy VKLogicalDevice. Resources Weren't Cleared Correctly!");
}

void VKLogicalDevice::Destroy()
{
  if(!m_Device)
    return;
  vkDestroyDevice(m_Device, nullptr);
  m_Device = nullptr;
}

bool VKLogicalDevice::CreateDevice(
    const std::unique_ptr<VKPhysicalDevice> &phyDevice,
    const std::unique_ptr<VKQueue> &vkQueue)
{
  VkPhysicalDeviceVulkan14Features supportedFeatures14{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES,
      .pNext = nullptr,
  };
  VkPhysicalDeviceVulkan13Features supportedFeatures13{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
      .pNext = &supportedFeatures14,
  };
  VkPhysicalDeviceVulkan12Features supportedFeatures12{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
      .pNext = &supportedFeatures13,
  };
  VkPhysicalDeviceFeatures2 supportedFeatures{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
      .pNext = &supportedFeatures12,
  };
  vkGetPhysicalDeviceFeatures2(phyDevice->Get(), &supportedFeatures);

  // Check for support
  if(!supportedFeatures13.dynamicRendering ||
     !supportedFeatures13.synchronization2 ||
     !supportedFeatures12.timelineSemaphore)
  {
    FLogError("Physical Device Doesn't Supported Required Features...");
    return false;
  }

  VkPhysicalDeviceVulkan14Features features14{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES,
      .pNext = nullptr,
  };
  VkPhysicalDeviceVulkan13Features features13{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
      .pNext = &features14,
      .dynamicRendering = VK_TRUE,
      .synchronization2 = VK_TRUE,
  };
  VkPhysicalDeviceVulkan12Features features12{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
      .pNext = &features13,
      .timelineSemaphore = VK_TRUE,
  };
  VkPhysicalDeviceFeatures2 features{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
      .pNext = &features12,
  };

  std::vector<float> queuePriorities{1.0f};
  VkDeviceQueueCreateInfo deviceQueueCreateInfo = vkQueue->CreateQueue(
      vkQueue->GetQueues().at(QueueFamilyType::Graphics).FamilyIndex,
      queuePriorities);

  const std::vector<const char *> deviceExtensions{
      VK_KHR_SWAPCHAIN_EXTENSION_NAME,
  };

  VkDeviceCreateInfo deviceCreateInfo{
      .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
      .pNext = &features,
      .queueCreateInfoCount =
          static_cast<uint32_t>(vkQueue->GetQueues().size()),
      .pQueueCreateInfos = &deviceQueueCreateInfo,
      .enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size()),
      .ppEnabledExtensionNames = deviceExtensions.data(),
      .pEnabledFeatures = nullptr,
  };

  if(vkCreateDevice(phyDevice->Get(), &deviceCreateInfo, nullptr, &m_Device) !=
     VK_SUCCESS)
  {
    FLogError("Failed To Create VkDevice...");
    return false;
  }

  VkQueue graphicsQueue = nullptr;
  vkGetDeviceQueue(
      m_Device, vkQueue->GetQueues().at(QueueFamilyType::Graphics).FamilyIndex,
      0, &graphicsQueue);

  if(!graphicsQueue)
  {
    FLog("Failed To Get A Graphics Queue");
    return false;
  }
  vkQueue->GetVkQueue(QueueFamilyType::Graphics) = graphicsQueue;

  return true;
}
} // namespace Flat
