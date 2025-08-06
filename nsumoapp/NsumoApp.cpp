#include "NsumoApp.h"
#include "SceneMenu.h"
#include "NsumoScene.h"

NsumoApp::NsumoApp() :
    Application("نسومواپ")
{
    m_sceneMenu->registerScene<NsumoScene>("نسومو");
    m_sceneMenu->setCurrentScene("نسومو");
}

NsumoApp::~NsumoApp()
{
}

void NsumoApp::onKeyEvent(const Event::Key &keyEvent)
{
    (void)keyEvent;
}

void NsumoApp::onFixedUpdate()
{
}
