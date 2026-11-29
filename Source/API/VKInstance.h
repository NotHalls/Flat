#pragma once

struct VkInstance_T;
typedef VkInstance_T *VkInstance;

namespace Flat
{
class VKInstance
{
private:
  VkInstance m_Instance;

private:
  bool Initialize();
  bool CheckExtAvailability(std::vector<const char *> requiredExts);
  bool CheckLayerAvailability(std::vector<const char *> requiredLayers);

public:
  VKInstance();
  ~VKInstance();

  void Destroy();

  // Getters
  VkInstance Get() { return m_Instance; }
};
} // namespace Flat
