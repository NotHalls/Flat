#include <FlatPCH.h>

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <volk.h>
#include <vulkan/vk_platform.h>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

#include "Core/FAssert.h"
#include "SDL3/SDL_vulkan.h"
#include "VKInstance.h"
#include <Globals/GlobalDefines.h>

namespace Flat
{
// Declarations
VKAPI_ATTR VkBool32 VKAPI_CALL VkDebugMessengerCallback(
    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT messageType,
    const VkDebugUtilsMessengerCallbackDataEXT *callbackData, void *userData);

// Mechs
constexpr std::string VulkanMessageTypeToString(
    VkDebugUtilsMessageTypeFlagsEXT messageType)
{
  switch(messageType)
  {
  case VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT:
    return "[General]";
  case VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT:
    return "[Performance]";
  case VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT:
    return "[Validation]";
  default:
    return "[]";
  }

  return "[]";
}

VKInstance::VKInstance()
{
  FAssert(Initialize(), "Failed To Initialize VKInstance");
  FLog("Successfully Created VKInstance!");
}

VKInstance::~VKInstance()
{
  if(m_Instance)
    FAssert(
        false,
        "Cannot Destroy VKInstance. Resources Weren't Destroyed Correctly!");
}

void VKInstance::Destroy()
{
  if(m_Instance)
    vkDestroyInstance(m_Instance, nullptr);
  m_Instance = nullptr;

  volkFinalize();
}

bool VKInstance::Initialize()
{
  if(volkInitialize() != VK_SUCCESS)
  {
    FLogError("Failed To Initialize Volk");
    return false;
  }

  VkApplicationInfo VkAppInfo{
      .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
      .pApplicationName = "Flat",
      .applicationVersion = VK_MAKE_API_VERSION(0, 0, 0, 1),
      .pEngineName = "Flat Engine",
      .engineVersion = VK_MAKE_API_VERSION(0, 0, 0, 1),
      .apiVersion = FLAT_CURRENT_VK_VERSION,
  };

  // VK Extensions
  uint32_t requiredSDLExtensionCount = 0;
  const char *const *sdlExtensions =
      SDL_Vulkan_GetInstanceExtensions(&requiredSDLExtensionCount);
  std::vector<const char *> requiredExtensions{
#ifdef F_DEBUG
      VK_EXT_DEBUG_UTILS_EXTENSION_NAME
#endif
  };
  for(int i = 0; i < requiredSDLExtensionCount; i++)
    requiredExtensions.push_back(sdlExtensions[i]);

  if(!CheckExtAvailability(requiredExtensions))
  {
    FLogError("Failed To Load One Or More Required Extensions");
    return false;
  }

  // VK Layers
  std::vector<const char *> requiredLayers{
#ifdef F_DEBUG
      "VK_LAYER_KHRONOS_validation"
#endif
  };

  if(!CheckLayerAvailability(requiredLayers))
  {
    FLogError("Failed To Load One Or More Required Layers");
    return false;
  }

  // Debug Messenger
  VkDebugUtilsMessengerCreateInfoEXT VkDebugMessengerInfo{
      .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
      .messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
                         VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT |
                         VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                         VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
      .messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                     VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT |
                     VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT,
      .pfnUserCallback = VkDebugMessengerCallback};

  VkInstanceCreateInfo VkInstanceInfo{
      .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
#ifdef F_DEBUG
      .pNext = &VkDebugMessengerInfo,
#else
      .pNext = nullptr,
#endif
      .pApplicationInfo = &VkAppInfo,
      .enabledLayerCount = static_cast<uint32_t>(requiredLayers.size()),
      .ppEnabledLayerNames = requiredLayers.data(),
      .enabledExtensionCount = static_cast<uint32_t>(requiredExtensions.size()),
      .ppEnabledExtensionNames = requiredExtensions.data(),
  };

  if(vkCreateInstance(&VkInstanceInfo, nullptr, &m_Instance) != VK_SUCCESS)
    return false;

  volkLoadInstance(m_Instance);

  return true;
}

bool VKInstance::CheckExtAvailability(std::vector<const char *> requiredExts)
{
  uint32_t instanceExtCount = 0;
  vkEnumerateInstanceExtensionProperties(nullptr, &instanceExtCount, nullptr);
  std::vector<VkExtensionProperties> instanceExtensions(instanceExtCount);
  vkEnumerateInstanceExtensionProperties(nullptr, &instanceExtCount,
                                         instanceExtensions.data());

  if(instanceExtensions.empty())
  {
    FLogError(
        "vkEnumerateInstanceExtensionProperties Returned 0 Extensions...");
    return false;
  }

  FLog("Available Extensions: ");
  for(const auto &ext : instanceExtensions)
    FLog("\t" + std::string(ext.extensionName));
  FLog("Required Extensions");
  for(const char *ext : requiredExts)
    FLog("\t" + std::string(ext));

  std::vector<const char *> missingExts;
  for(const char *req : requiredExts)
  {
    if(!(std::any_of(instanceExtensions.begin(), instanceExtensions.end(),
                     [&](const VkExtensionProperties &ext) {
                       return strcmp(req, ext.extensionName) == 0;
                     })))
    {
      missingExts.push_back(req);
    }
  }

  if(!missingExts.empty())
  {
    FLogError("Failed To Initialize Extensions As These Are Missing: ");
    for(const char *ext : missingExts)
      FLog("\t" + std::string(ext));
    return false;
  }

  return true;
}

bool VKInstance::CheckLayerAvailability(
    std::vector<const char *> requiredLayers)
{
  uint32_t instanceLayerCount = 0;
  vkEnumerateInstanceLayerProperties(&instanceLayerCount, nullptr);
  std::vector<VkLayerProperties> instanceLayers(instanceLayerCount);
  vkEnumerateInstanceLayerProperties(&instanceLayerCount,
                                     instanceLayers.data());

  if(instanceLayers.empty())
  {
    FLogError("vkEnumerateInstanceLayerProperties Returned 0 Layers...");
    return false;
  }

  FLog("Available Instance Layers:");
  for(const auto &layer : instanceLayers)
    FLog("\t" + std::string(layer.layerName));
  FLog("Required Layers:");
  for(const char *layer : requiredLayers)
    FLog("\t" + std::string(layer));

  std::vector<const char *> missingLayers;
  for(const char *req : requiredLayers)
  {
    if(!(std::any_of(instanceLayers.begin(), instanceLayers.end(),
                     [&](const VkLayerProperties &layer) {
                       return strcmp(req, layer.layerName) == 0;
                     })))
    {
      missingLayers.push_back(req);
    }
  }

  if(!missingLayers.empty())
  {
    FLogError("Failed To Initialize Layers As These Are Missing: ");
    for(const char *layer : missingLayers)
      FLog("\t" + std::string(layer));
    return false;
  }

  return true;
}

VKAPI_ATTR VkBool32 VKAPI_CALL VkDebugMessengerCallback(
    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT messageType,
    const VkDebugUtilsMessengerCallbackDataEXT *callbackData, void *userData)
{
  std::string messagePrefix =
      "[Vulkan] " + VulkanMessageTypeToString(messageType);

  switch(messageSeverity)
  {
  case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
    FLog("[Verbose] " + messagePrefix + " " + callbackData->pMessage);
    break;
  case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
    FLog("[Info] " + messagePrefix + " " + callbackData->pMessage);
    break;
  case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
    FLogWarn(messagePrefix + " " + callbackData->pMessage);
    break;
  case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
    FLogError(messagePrefix + " " + callbackData->pMessage);
    break;
  default:
    FLog("[Unknown] " + messagePrefix + " " + callbackData->pMessage);
    break;
  }
  return VK_SUCCESS;
}
} // namespace Flat
