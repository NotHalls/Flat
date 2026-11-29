#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "API/VKLogicalDevice.h"
#include "API/VKPhysicalDevice.h"
#include "API/VKSurface.h"
#include "API/VMA.h"

struct VkSwapchainKHR_T;
typedef VkSwapchainKHR_T *VkSwapchainKHR;
struct VkImage_T;
typedef VkImage_T *VkImage;
struct VkImageView_T;
typedef VkImageView_T *VkImageView;
struct VkSemaphore_T;
typedef VkSemaphore_T *VkSemaphore;

struct VmaAllocation_T;
typedef VmaAllocation_T *VmaAllocation;

namespace Flat
{
class Swapchain
{
private:
  uint32_t m_Width;
  uint32_t m_Height;

  VkSwapchainKHR m_Swapchain;
  std::vector<VkImage> m_SwapchainImages;
  std::vector<VkImageView> m_SwapchainImageViews;
  std::vector<VkSemaphore> m_RenderCompleteSemaphore;

  VkImage m_DepthBufferImage = nullptr;
  VkImageView m_DepthBufferImageView = nullptr;
  VmaAllocation m_DepthBufferImageAllocation = nullptr;

private:
  bool CreateSawpchain(const std::unique_ptr<VKPhysicalDevice> &phyDevice,
                       const std::unique_ptr<VKLogicalDevice> &logicalDevice,
                       const std::unique_ptr<VKSurface> &surface,
                       const std::unique_ptr<VMA> &vma);

public:
  Swapchain(uint32_t width, uint32_t height,
            const std::unique_ptr<VKPhysicalDevice> &phyDevice,
            const std::unique_ptr<VKLogicalDevice> &logicalDevice,
            const std::unique_ptr<VKSurface> &surface,
            const std::unique_ptr<VMA> &vma);
  ~Swapchain();

  void DestroySwapchain(const std::unique_ptr<VKPhysicalDevice> &phyDevice,
                        const std::unique_ptr<VKLogicalDevice> &logicalDevice,
                        const std::unique_ptr<VKSurface> &surface,
                        const std::unique_ptr<VMA> &vma);

  // Getters
  VkSwapchainKHR Get() { return m_Swapchain; }
};
} // namespace Flat
