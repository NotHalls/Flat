#include <FlatPCH.h>

#include <volk.h>

#include "Core/FLog.h"
#include "VKPhysicalDevice.h"

namespace Flat
{
VKPhysicalDevice::VKPhysicalDevice(const std::unique_ptr<VKInstance> &instance)
{
  FAssert(Initialize(instance), "Could Not Find Physical Device...");
  FLog("Successfully Discovered A Physical Device!");
}

VKPhysicalDevice::~VKPhysicalDevice() = default;

bool VKPhysicalDevice::Initialize(const std::unique_ptr<VKInstance> &instance)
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

  return true;
}
} // namespace Flat
