#include <FlatPCH.h>
#include <memory>

#include <SDL/SDL_video.h>

#include "API/VKLogicalDevice.h"
#include "API/VKPhysicalDevice.h"
#include "API/VKQueue.h"
#include "App/Window.h"
#include "Core/FLog.h"
#include "VulkanApp.h"

namespace Flat
{
VulkanApp::VulkanApp(const std::unique_ptr<FWindow> &window)
{
  FAssert(Initialize(window), "Failed To Initialize VulkanApp...");
  FLog("Successfully Initialized Vulkan App");
}

VulkanApp::~VulkanApp() = default;

bool VulkanApp::Initialize(const std::unique_ptr<FWindow> &window)
{
  if(m_Instance = std::make_unique<VKInstance>(); !m_Instance)
  {
    FLogError("Failed To Create VKInstance For Application...");
    return false;
  }

  if(m_Surface = std::make_unique<VKSurface>(window->Get(), m_Instance->Get());
     !m_Surface)
  {
    FLogError("Failed To Create VKSurface For Application...");
    return false;
  }

  if(m_PhysicalDevice = std::make_unique<VKPhysicalDevice>(m_Instance);
     !m_PhysicalDevice)
  {
    FLogError("Failed To Initialize VKPhysicalDevice...");
    return false;
  }

  if(m_Queue = std::make_unique<VKQueue>(m_PhysicalDevice, m_Surface); !m_Queue)
  {
    FLogError("Failed To Create VKQueue...");
    return false;
  }

  if(m_LogicalDevice =
         std::make_unique<VKLogicalDevice>(m_PhysicalDevice, m_Queue);
     !m_LogicalDevice)
  {
    FLogError("Failed To Create VKLogicalDevice...");
    return false;
  }

  if(m_VMA =
         std::make_unique<VMA>(m_Instance, m_PhysicalDevice, m_LogicalDevice);
     !m_VMA)
  {
    FLogError("Failed To Create VMA...");
    return false;
  }

  return true;
}
} // namespace Flat
