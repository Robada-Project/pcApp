#include <GamepadMode.h>
#include <robadaLib/Motor.h>
#include <robadaLib/RobadaLib.h>

#include <sstream>


using namespace core;
using namespace robada;

GamepadMode::GamepadMode(float maxSpeed = .1, bool gamepadSupported = true)
    : maxSpeed(maxSpeed), running(false), gamepadSupported(gamepadSupported), controller(),  lock(), thread()
{

}



void GamepadMode::start()
{
    std::unique_lock l(lock);

    if(!gamepadSupported) throw GamepadException("Gamepad support not available.\n");

    if(running) throw GamepadException("Gamepad mode already on.\n");

    if(wxJoystick::GetNumberJoysticks() == 0)
    {
        throw GamepadException("No Gamepads connected.\n");
    }
    
    // try to grab the gamepad (We just grab gamepad 0, for now.)
    controller = std::make_unique<wxJoystick>();

    if(!controller->IsOk())
    {
        std::ostringstream error;
        error << "Gamepad "<< controller->GetProductName()<<" has a problem. Is it connected?\n";
           setRunning(false);
        throw GamepadException(error.str());
    }

    // Okay, try to connect a gamepad.
    // Make sure it's good enough for us
    if(controller->GetNumberAxes()<2)
    {
    
        std::ostringstream error;
        error << "Gamepad "<< controller->GetProductName()<<" does not have enough axes.\n";
        setRunning(false);
        throw GamepadException(error.str());
    }

    // let's get a move on!
    setRunning(true);
    thread = std::thread(&GamepadMode::onRun, this);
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
        robada.getMotor(MotorID::BASE).setPwmSpeed(baseSpeed).get();
        robada.getMotor(MotorID::SHOULDER).setPwmSpeed(shoulderSpeed).get();


        // take a nap
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        lock.lock();
    }

    setRunning(false);
    lock.unlock();
}

float GamepadMode::getOutputLevel(int input, int min, int max)
{
    return 2*maxSpeed*(input-min) / (float)(max-min) - maxSpeed;
}


void GamepadMode::stop()
{
    std::unique_lock l(lock);
    setRunning(false);
    l.unlock(); // We unlock here so that the gamepad thread can aquire the lock and exit.
    
    if(thread.joinable()) thread.join(); // wait for it to actually stop.
}

bool GamepadMode::isRunning()
{
    std::unique_lock l(lock);
    return running;
}

void GamepadMode::setRunning(bool isRunning)
{
    running = isRunning;
    if(!running)
    {
        // not 100% needed but may as well.
        controller.reset();
    }
}


// get name of controller, if controller mode is activated.
std::string GamepadMode::getGamepadName()
{
    std::unique_lock l(lock);

    if(!running) throw GamepadException("Gamepad isn't being used.\n");

    return controller->GetProductName().ToStdString();
}

