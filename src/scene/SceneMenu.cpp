#include "SceneMenu.h"
#include "ImGuiOverlay.h"
#include "Camera.h"
#include "Application.h"

SceneMenu::SceneMenu(Scene*& scene) :
    m_currentScene(scene)
{
}

SceneMenu::~SceneMenu()
{
    if (m_currentScene) {
        delete m_currentScene;
    }
}

void SceneMenu::setFps(unsigned int fps)
{
    m_fps = fps;
}

void SceneMenu::setAvgPhysicsSteps(unsigned int avgPhysicsSteps)
{
    m_avgPhysicsSteps = avgPhysicsSteps;
}

void SceneMenu::setWarningMessage(std::string message)
{
    m_warningMessage = message;
}

void SceneMenu::setCurrentScene(std::string sceneName)
{
    for (auto &scene : m_scenes) {
        if (scene.first == sceneName) {
            m_currentScene = scene.second();
            Camera::reset();
        }
    }
}
void SceneMenu::render()
{
    ImGuiOverlay::begin("منوی صحنه", 15.0f, 15.0f, 230.0f, 450.0f);
    for (auto& scene : m_scenes)
    {
        if (ImGuiOverlay::button(scene.first.c_str())) {
            delete m_currentScene;
            m_currentScene = scene.second();
            Camera::reset();
        }
    }
    ImGuiOverlay::text("");
    if (m_currentScene != nullptr) {
        ImGuiOverlay::text("صحنه: " + m_currentScene->getDescription());
    }
    if (!m_warningMessage.empty())
    {
        ImGuiOverlay::text("هشدار: " + m_warningMessage);
    }
    ImGuiOverlay::text("FPS: " + std::to_string(m_fps) + " Hz");
    if (m_avgPhysicsSteps)
    {
        ImGuiOverlay::text("نرخ گام فیزیک: " + std::to_string(m_avgPhysicsSteps) + " Hz");
    } else {
        ImGuiOverlay::text("نرخ گام فیزیک: ");
    }
    ImGuiOverlay::text("");
    ImGuiOverlay::text("حرکت دوربین به بالا     <w>");
    ImGuiOverlay::text("حرکت دوربین به چپ      <a>");
    ImGuiOverlay::text("حرکت دوربین به پایین   <s>");
    ImGuiOverlay::text("حرکت دوربین به راست    <d>");
    ImGuiOverlay::text("زوم دوربین             <Scroll>");
    ImGuiOverlay::text("بازنشانی دوربین        <r>");
    ImGuiOverlay::end();
}
```