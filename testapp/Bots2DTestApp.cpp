#include "Bots2DTestApp.h"
#include "SceneMenu.h"
#include "DrawTestScene.h"
#include "SpriteAnimationTestScene.h"
#include "PhysicsTestScene.h"
#include "WheelMotorTestScene.h"
#include "PhysicsBotTestScene.h"
#include "SumobotTestScene.h"
#include "LineFollowerTestScene.h"

Bots2DTestApp::Bots2DTestApp() :
    Application("bots2dtest")
{
    m_sceneMenu->registerScene<DrawTestScene>              ("تست رسم");
    m_sceneMenu->registerScene<SpriteAnimationTestScene>   ("تست انیمیشن اسپرایت");
    m_sceneMenu->registerScene<PhysicsTestScene>           ("تست فیزیک");
    m_sceneMenu->registerScene<WheelMotorTestScene>        ("تست موتور چرخ");
    m_sceneMenu->registerScene<PhysicsBotTestScene>        ("تست ربات فیزیکی");
    m_sceneMenu->registerScene<SumobotTestScene>           ("تست سوموبات");
    m_sceneMenu->registerScene<LineFollowerTestScene>      ("تست دنبال‌کنندهٔ خط");
    m_sceneMenu->setCurrentScene("تست سوموبات");
}

Bots2DTestApp::~Bots2DTestApp()
{
}

void Bots2DTestApp::onKeyEvent(const Event::Key &keyEvent)
{
    (void)keyEvent;
}

void Bots2DTestApp::onFixedUpdate()
{
}
```