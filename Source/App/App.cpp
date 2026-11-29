#include <FlatPCH.h>

#include "API/VKInstance.h"
#include "API/VKSurface.h"
#include "App/VulkanApp.h"
#include "Core/FLog.h"
#include "SDL3/SDL_events.h"

#include "App.h"
#include "App/Window.h"
#include "SDL3/SDL_init.h"

namespace Flat
{
App::App(std::string appName, int windowW, int windowH)
{
  FAssert(Initialize(appName, windowW, windowH),
          "Failed To Initialize Application");
  FLog("Successfully Created An Application With Name " + appName);
}
App::~App() {}

bool App::Initialize(std::string appName, int windowW, int windowH)
{
  if(m_Window = std::make_unique<FWindow>(appName, windowW, windowH); !m_Window)
  {
    FLogError("Failed To Create Window For Application...");
    return false;
  }

  if(m_VulkanApp = std::make_unique<VulkanApp>(m_Window); !m_VulkanApp)
  {
    FLogError("Failed To Initialize Vulkan App...");
    return false;
  }

  return true;
}

void App::Run()
{
  while(m_Running)
  {
    SDL_Event event{0};
    while(SDL_PollEvent(&event))
    {
      switch(event.type)
      {
      case SDL_EVENT_QUIT:
        m_Running = false;
        break;

      case SDL_EVENT_WINDOW_RESIZED:
        m_Window->Resize(event.window.data1, event.window.data2);
        break;
      }
    }
  }
}

void App::Quit()
{
  FLog("Quiting Application...");

  m_VulkanApp->Destroy();

  SDL_Quit();
}
} // namespace Flat
