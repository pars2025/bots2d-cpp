#include "PhysicsBotTestScene.h"
#include "components/KeyboardController.h"
#include "robots/PhysicsBot.h"
#include "ImGuiMenu.h"
#include <sstream>
#include <iomanip>

namespace {
class PhysicsBotController : public KeyboardController
{
public:
    enum class Drive { Stop, Forward, Backward, Left, Right };
    const float force = 6.0f;

    void setDrive(Drive drive) {
        float leftForce = 0.0f;
        float rightForce = 0.0f;
        switch (drive) {
            case Drive::Stop:
                leftForce = rightForce = 0.0f;
                break;
            case Drive::Forward:
                leftForce = rightForce = force;
                break;
            case Drive::Backward:
                leftForce = rightForce = -force;
                break;
            case Drive::Left:
                leftForce = -force;
                rightForce = force;
                break;
            case Drive::Right:
                leftForce = force;
                rightForce = -force;
                break;
        }

        m_physicsBot->setVoltageFrontLeft(leftForce);
        m_physicsBot->setVoltageBackLeft(leftForce);
        m_physicsBot->setVoltageFrontRight(rightForce);
        m_physicsBot->setVoltageBackRight(rightForce);
    }

    PhysicsBotController(PhysicsBot *physicsBot)
        : m_physicsBot(physicsBot)
    {
        assert(physicsBot != nullptr);
    }

    void onKeyEvent(const Event::Key &keyEvent) override
    {
        if (keyEvent.code == Event::KeyCode::Up) {
            if (keyEvent.action == Event::KeyAction::Press) {
                setDrive(Drive::Forward);
            } else if (keyEvent.action == Event::KeyAction::Release) {
                setDrive(Drive::Stop);
            }
        } else if (keyEvent.code == Event::KeyCode::Down) {
            if (keyEvent.action == Event::KeyAction::Press) {
                setDrive(Drive::Backward);
            } else if (keyEvent.action == Event::KeyAction::Release) {
                setDrive(Drive::Stop);
            }
        } else if (keyEvent.code == Event::KeyCode::Left) {
            if (keyEvent.action == Event::KeyAction::Press) {
                setDrive(Drive::Left);
            } else if (keyEvent.action == Event::KeyAction::Release) {
                setDrive(Drive::Stop);
            }
        } else if (keyEvent.code == Event::KeyCode::Right) {
            if (keyEvent.action == Event::KeyAction::Press) {
                setDrive(Drive::Right);
            } else if (keyEvent.action == Event::KeyAction::Release) {
                setDrive(Drive::Stop);
            }
        }
    }

private:
    PhysicsBot *m_physicsBot = nullptr;
};
}

void PhysicsBotTestScene::createTuningMenu()
{
    m_tuningMenu = std::make_unique<ImGuiMenu>(
        this,
        "منوی تنظیمات",
        250.0f,
        15.0f,
        400.0f,
        300.0f
    );
    auto physicsBot = m_physicsBot.get();

    m_tuningMenu->addLabel("اصطکاک");
    m_tuningMenu->addSlider(
        "ثابت اصطکاک جانبی",
        0.0f,
        1000.0f,
        physicsBot->getSidewayFrictionConstant(),
        [physicsBot](float value){ physicsBot->setSidewayFrictionConstant(value); }
    );
    m_tuningMenu->addSlider(
        "ضریب اصطکاک چرخ",
        0.0f,
        1.0f,
        physicsBot->getFrictionCoefficient(),
        [physicsBot](float value){ physicsBot->setFrictionCoefficient(value); }
    );

    m_tuningMenu->addLabel("جرم");
    m_tuningMenu->addSlider(
        "ربات فیزیکی",
        0.01f,
        10.0f,
        physicsBot->getTotalMass(),
        [physicsBot](float value){ physicsBot->setTotalMass(value); }
    );

    m_tuningMenu->addLabel("");

    std::function<void(std::string)> setSpeedText;
    m_tuningMenu->addLabel("سرعت: ", &setSpeedText);
    physicsBot->setForwardSpeedCallback([setSpeedText](float forwardSpeed){
        if (fabs(forwardSpeed) < 0.001f) {
            forwardSpeed = 0.0f;
        }
        std::stringstream ss;
        ss << std::fixed << std::setprecision(2) << forwardSpeed;
        setSpeedText("سرعت: " + ss.str() + " m/s");
    });

    std::function<void(std::string)> setAccelerationText;
    m_tuningMenu->addLabel("شتاب: ", &setAccelerationText);
    physicsBot->setForwardAccelerationCallback([setAccelerationText](float forwardAcceleration){
        if (fabs(forwardAcceleration) < 0.001f) {
            forwardAcceleration = 0.0f;
        }
        std::stringstream ss;
        ss << std::fixed << std::setprecision(2) << forwardAcceleration;
        setAccelerationText("شتاب: " + ss.str() + " m/s^2");
    });

    std::function<void(std::string)> setTopSpeedText;
    m_tuningMenu->addLabel("بیشینه سرعت ثبت‌شده: ", &setTopSpeedText);
    physicsBot->setTopSpeedCallback([setTopSpeedText](float topSpeed){
        std::stringstream ss;
        ss << std::fixed << std::setprecision(2) << topSpeed;
        setTopSpeedText("بیشینه سرعت ثبت‌شده: " + ss.str() + " m/s");
    });

    std::function<void(std::string)> setAccToTopSpeedText;
    m_tuningMenu->addLabel("شتاب تا بیشینه سرعت: ", &setAccToTopSpeedText);
    physicsBot->setAccelerationToTopSpeedCallback([setAccToTopSpeedText](float accToTopSpeed){
        if (accToTopSpeed > 1000000.0f) {
            accToTopSpeed = 0.0f;
        }
        std::stringstream ss;
        ss << std::fixed << std::setprecision(2) << accToTopSpeed;
        setAccToTopSpeedText("شتاب تا بیشینه سرعت: " + ss.str() + " m/s^2");
    });

    m_tuningMenu->addButton("بازنشانی مقادیر ثبت‌شده", [physicsBot](){
        physicsBot->resetRecordedValues();
    });
}

PhysicsBotTestScene::PhysicsBotTestScene() :
    Scene("صحنه برای آزمایش فیزیک وسایل نقلیه", PhysicsWorld::Gravity::TopView)
{
    m_physicsBot = std::make_unique<PhysicsBot>(
        this,
        glm::vec2{0.1f,0.1f},
        glm::vec2{0,0},
        0.0f
    );
    m_keyboardController = std::make_unique<PhysicsBotController>(m_physicsBot.get());
    m_physicsBot->setController(m_keyboardController.get());
    createTuningMenu();
}

PhysicsBotTestScene::~PhysicsBotTestScene()
{
}
```