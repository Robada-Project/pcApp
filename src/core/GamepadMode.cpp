#include <GamepadMode.h>
#include <robadaLib/Motor.h>
#include <robadaLib/RobadaLib.h>

#include <sstream>


using namespace core;
using namespace robada;

GamepadMode::GamepadMode(float maxSpeed, bool doGamepad)
    : lock(), controller(),  maxSpeed(maxSpeed), running(false)
{
    if(doGamepad) controller = std::make_unique<wxJoystick>(wxJOYSTICK1);
}



void GamepadMode::start()
{
    std::unique_lock l(lock);

    if(controller.get() == nullptr) throw GamepadException("Gamepad support not available in the console. Use the GUI.\n");

    if(running) throw GamepadException("Gamepad mode already on.\n");

    if(wxJoystick::GetNumberJoysticks() == 0)
    {
        throw GamepadException("No Gamepads connected.\n");
    }
    
    // Okay, try to connect a gamepad.
    // Make sure it's good enough for us
    if(controller->GetNumberAxes()<2)
    {
        running = false;
        std::ostringstream error;
        error << "Gamepad "<< controller->GetProductName()<<" does not have enough axes.\n";
        throw GamepadException(error.str());
    }

    // let's get a move on!
    running = true;
    std::thread th(&GamepadMode::onRun, this);
    th.detach();
}

void GamepadMode::onRun()
{
    lock.lock();
    int baseMin = controller->GetXMin();
    int baseMax = controller->GetXMax();

    int shoulderMin = controller->GetYMin();
    int shoulderMax = controller->GetYMax();

    while(running)
    {
        if(!controller->IsOk()) break;

        // poll controller
        float baseSpeed = getOutputLevel(controller->GetPosition(0), baseMin, baseMax);
        float shoulderSpeed = getOutputLevel(controller->GetPosition(1), shoulderMin, shoulderMax);

        // set the motor speeds.
        if(!RobadaLib::getInstance().isRobadaConnected())
        {
            std::cerr<<"Robada disconnected while Gamepad control active!\n"; // less than ideal way of handling this but not sure what else to do?
            break;
        }

        lock.unlock();

        robada::Robada& robada = RobadaLib::getInstance().getRobada();
        robada.getMotor(Motors::BASE).setPwmSpeed(baseSpeed).get();
        robada.getMotor(Motors::SHOULDER).setPwmSpeed(shoulderSpeed).get();


        // take a nap
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        lock.lock();
    }

    running = false;
    lock.unlock();
}

float GamepadMode::getOutputLevel(int input, int min, int max)
{
    return 2*maxSpeed*(input-min) / (float)(max-min) - maxSpeed;
}


void GamepadMode::stop()
{
    std::unique_lock l(lock);

    running = false;
}

bool GamepadMode::isRunning()
{
    std::unique_lock l(lock);
    return running;
}

// get name of controller, if controller mode is activated.
std::string GamepadMode::getGamepadName()
{
    std::unique_lock l(lock);

    if(!running) throw GamepadException("Gamepad isn't being used.\n");

    return controller->GetProductName().ToStdString();
}

