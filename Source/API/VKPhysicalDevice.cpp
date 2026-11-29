#include <FlatPCH.h>

#include <cstdint>
#include <string>

#include <volk.h>

#include <vk_format_helper.h>

#include "App/VulkanApp.h"
#include "Core/FLog.h"
#include "VKPhysicalDevice.h"

namespace Flat
{
VKPhysicalDevice::VKPhysicalDevice(const std::unique_ptr<VKInstance> &instance,
                                   const std::unique_ptr<VKSurface> &surface)
{
  FAssert(Initialize(instance, surface), "Could Not Find Physical Device...");
  FLog("Successfully Discovered A Physical Device!");
}

VKPhysicalDevice::~VKPhysicalDevice() = default;

bool VKPhysicalDevice::Initialize(const std::unique_ptr<VKInstance> &instance,
                                  const std::unique_ptr<VKSurface> &surface)
{
  if(instance->Get())
    FLog("instance Active");

  uint32_t phyDevicesCount = 0;
  vkEnumeratePhysicalDevices(instance->Get(), &phyDevicesCount, nullptr);
  std::vector<VkPhysicalDevice> physicalDevices(phyDevicesCount);
  vkEnumeratePhysicalDevices(instance->Get(), &phyDevicesCount,
                             physicalDevices.data());

  if(physicalDevices.empty())
  {
    FLogError("vkEnumeratePhysicalDevices Returned 0 Devices");
    return false;
  }

  m_PhysicalDevice = physicalDevices[0];
  for(auto &device : physicalDevices)
  {
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(device, &properties);
    if(properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
    {
      m_PhysicalDevice = device;
      break;
    }
  }

  uint32_t surfaceFormatsCount = 0;
  vkGetPhysicalDeviceSurfaceFormatsKHR(m_PhysicalDevice, surface->Get(),
                                       &surfaceFormatsCount, nullptr);
  std::vector<VkSurfaceFormatKHR> availableSurfaceFormats(surfaceFormatsCount);
  vkGetPhysicalDeviceSurfaceFormatsKHR(m_PhysicalDevice, surface->Get(),
                                       &surfaceFormatsCount,
                                       availableSurfaceFormats.data());

  if(availableSurfaceFormats.empty())
  {
    FLogError("vkgetPhysicalDeviceSurfaceFormatsKHR Returned 0 Formats...");
    return false;
  }

  FLog("Available Formats: ");
  for(const auto &format : availableSurfaceFormats)
    FLog("\t" + std::string(string_VkFormat(format.format)));
  FLog("Requested Format For Swapchain: " +
       std::string(string_VkFormat(
           static_cast<VkFormat>(VulkanApp::GetSpwanchainImageFormat()))));

  bool formatFound = false;
  for(const auto &format : availableSurfaceFormats)
  {
    if(format.format ==
       static_cast<VkFormat>(VulkanApp::GetSpwanchainImageFormat()))
    {
      formatFound = true;
      break;
    }
  }

  if(!formatFound)
  {
    FLogError("Failed To Find Requested Format In Physical Device Formats...");
    return false;
  }

  return true;
}
} // namespace Flat
