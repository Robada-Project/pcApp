#include <GamepadMode.h>
#include <robadaLib/Motor.h>
#include <robadaLib/RobadaLib.h>

#include <sstream>


using namespace core;
using namespace robada;

GamepadMode::GamepadMode(float maxSpeed)
    : lock(), controller(), maxSpeed(maxSpeed) 
{
    if(wxJoystick::GetNumberJoysticks() == 0)
    {
        throw GamepadException("No Gamepads connected.\n");
    }
    
    // Okay, try to connect a gamepad.
    controller = std::make_unique<wxJoystick>();
    std::cout<<"Made the joystick crazy!!!!\n";
}



void GamepadMode::start()
{
    std::unique_lock l(lock);

    //if(controller.get()!=nullptr) throw GamepadException("Gamepad mode already on.\n");

    // Make sure it's good enough for us
    if(controller->GetNumberAxes()>=1)
    {
        controller.reset(); // reset the controller so the class remains in a good state.
        std::ostringstream error;
        error << "Gamepad "<< controller->GetProductName()<<" does not have enough axes.\n";
        throw GamepadException(error.str());
    }


    // let's get a move on!
    std::thread th(&GamepadMode::onRun, this);
    th.detach();
}

void GamepadMode::onRun()
{
    lock.lock();
    int baseMin = controller->GetXMin();
    int baseMax = controller->GetXMax();

    while(controller.get()!=nullptr)
    {
        if(!controller->IsOk()) break;

        // poll controller
        float baseSpeed = getOutputLevel(controller->GetPosition(0), baseMin, baseMax);

        // set the motor speeds.
        if(!RobadaLib::getInstance().isRobadaConnected())
        {
            std::cerr<<"Robada disconnected while Gamepad control active!\n"; // less than ideal way of handling this but not sure what else to do?
            break;
        }

        lock.unlock();

        robada::Robada& robada = RobadaLib::getInstance().getRobada();
        robada.getMotor(Motors::BASE).setPwmSpeed(baseSpeed).get();

        // take a nap
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        lock.lock();
    }

    controller.reset();
    lock.unlock();
}

float GamepadMode::getOutputLevel(int input, int min, int max)
{
    return 2*maxSpeed*(input-min) / (float)(max-min) - maxSpeed;
}


void GamepadMode::stop()
{
    std::unique_lock l(lock);

    controller.reset();
}

bool GamepadMode::isRunning()
{
    std::unique_lock l(lock);
    return controller.get() != nullptr;
}

// get name of controller, if controller mode is activated.
std::string GamepadMode::getGamepadName()
{
    std::unique_lock l(lock);

    if(controller.get()==nullptr) throw GamepadException("Gamepad isn't being used.\n");

    return controller->GetProductName().ToStdString();
}

