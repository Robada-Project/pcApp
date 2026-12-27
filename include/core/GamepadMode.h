#pragma once
#include <thread>
#include <mutex>
#include <memory>
#include <wx/joystick.h>


namespace core
{

    class GamepadException : public std::logic_error
    {
    public:
        using std::logic_error::logic_error;
    };

    // GamepadMode represents the functionality/thread that enables gamepad pwm control.
    // Is this a smart abstraction? Probably not.
    class GamepadMode
    {
    private:
        float maxSpeed;
        bool gamepadSupported;

        bool running;
        std::unique_ptr<wxJoystick> controller;
        std::mutex lock; // guards running and to a lesser extent controller.
        std::thread thread;
        
    public:
        GamepadMode(float maxSpeed, bool gamepadSupported);
        // attempts to start a seperate thread to poll the controller and control the robot.
        // Throws an exception for an invalid controller.
        void start();
        void stop();

        bool isRunning();

        // get name of controller, if controller mode is activated.
        std::string getGamepadName();
    private:
        void onRun();
        float getOutputLevel(int input, int min, int max);
        void setRunning(bool isRunning);
    };
}