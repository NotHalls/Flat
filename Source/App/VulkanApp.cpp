#include <FlatPCH.h>
#include <memory>

#include <volk.h>
#include <vulkan/vulkan_core.h>

#include "API/Swapchain.h"
#include "API/VKLogicalDevice.h"
#include "API/VKPhysicalDevice.h"
#include "API/VKQueue.h"
#include "App/Window.h"
#include "Core/FLog.h"
#include "VulkanApp.h"

namespace Flat
{
int VulkanApp::m_SwapchainImageFormat = VK_FORMAT_B8G8R8A8_SRGB;
int VulkanApp::m_DepthBufferImageFormat = VK_FORMAT_D32_SFLOAT;

VulkanApp::VulkanApp(const std::unique_ptr<FWindow> &window)
{
  FAssert(Initialize(window), "Failed To Initialize VulkanApp...");
  FLog("Successfully Initialized Vulkan App");
}

void VulkanApp::Destroy()
{
  if(m_Swapchain)
  {
    m_Swapchain->DestroySwapchain(m_PhysicalDevice, m_LogicalDevice, m_Surface,
                                  m_VMA);
    m_Swapchain.reset();
  }

  if(m_VMA)
  {
    m_VMA->Destroy();
    m_VMA.reset();
  }

  if(m_LogicalDevice)
  {
    m_LogicalDevice->Destroy();
    m_LogicalDevice.reset();
  }

  if(m_Surface)
  {
    m_Surface->Destroy();
    m_Surface.reset();
  }

  if(m_Instance)
  {
    m_Instance->Destroy();
    m_Instance.reset();
  }

  m_PhysicalDevice.reset();
}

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

  if(m_PhysicalDevice =
         std::make_unique<VKPhysicalDevice>(m_Instance, m_Surface);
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

  if(m_Swapchain = std::make_unique<Swapchain>(
         static_cast<uint32_t>(window->GetWidth()),
         static_cast<uint32_t>(window->GetHeight()), m_PhysicalDevice,
         m_LogicalDevice, m_Surface, m_VMA);
     !m_Swapchain)
  {
    FLogError("Failed To Create Swapchain...");
    return false;
  }

  return true;
}
} // namespace Flat
